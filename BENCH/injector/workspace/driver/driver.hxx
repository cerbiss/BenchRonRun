#pragma once
#include "../../../driver/sc_client.h"
#include <ntstatus.h>
#include <tlhelp32.h>
#include <unordered_map>
#include <string>
#include <vector>
#include <map>
#include <cwchar>
#include <cstring>

/*
 * Shared-memory transport only.
 *
 * No device handle, no IOCTL, no orelia kernel image. Every primitive below
 * lands in the NaCoreFilter section through sc_client.cpp: the worker thread
 * in the shared driver performs the attach/read/write/alloc/free in kernel
 * mode and publishes the result through seq/seq_out.
 */
namespace driver {
    struct unicode_string_t {
        std::uint16_t length{};
        std::uint16_t maximum_length{};
        std::uint32_t padding{};
        std::uint64_t buffer{};
    };

    struct ldr_entry_t {
        std::uint64_t load_flink{};
        std::uint64_t load_blink{};
        std::uint64_t memory_flink{};
        std::uint64_t memory_blink{};
        std::uint64_t init_flink{};
        std::uint64_t init_blink{};
        std::uint64_t dll_base{};
        std::uint64_t entry_point{};
        std::uint32_t size_of_image{};
        std::uint32_t padding{};
        unicode_string_t full_name{};
        unicode_string_t base_name{};
    };

    class c_driver {
    public:
        bool setup() {
            logging::print(encrypt("Opening NaCoreFilter shared section"));
            /* DriverEntry only queues a work item; the section and registry
             * values appear asynchronously on the system worker. */
            for (int attempt = 0; attempt < 80; ++attempt) {
                if (NaInit()) {
                    m_last_error = STATUS_SUCCESS;
                    logging::print(encrypt("Shared section open, key=0x%08X"), NaGetKey());
                    return true;
                }
                Sleep(125);
            }
            m_last_error = STATUS_UNSUCCESSFUL;
            logging::print(encrypt("NaInit timed out - is the shared driver loaded?"));
            return false;
        }

        /* Waits for the target name instead of failing on a cold launch. */
        bool attach(const wchar_t* target_name) {
            logging::print(encrypt("Searching for process %ls"), target_name);
            for (;;) {
                m_process_id = get_process_id(target_name);
                if (m_process_id)
                    break;
                Sleep(250);
            }

            m_base_address = NaGetBase(m_process_id);
            m_peb = NaGetPeb(m_process_id);
            if (!m_base_address || !m_peb) {
                m_last_error = STATUS_UNSUCCESSFUL;
                logging::print(encrypt("PEB/base read failed for PID %u"), m_process_id);
                return false;
            }

            m_last_error = STATUS_SUCCESS;
            logging::print(encrypt("PID %u, base 0x%llX, PEB 0x%llX"),
                           m_process_id, (unsigned long long)m_base_address,
                           (unsigned long long)m_peb);
            return true;
        }

        bool read_memory(std::uintptr_t address, void* buffer, std::size_t size) {
            auto* bytes = static_cast<std::uint8_t*>(buffer);
            while (size) {
                const std::size_t page_left = 0x1000 - (address & 0xFFF);
                const std::size_t chunk = size < page_left ? size : page_left;
                if (!NaRead(m_process_id, address, static_cast<UINT32>(chunk), bytes)) {
                    m_last_error = STATUS_UNSUCCESSFUL;
                    return false;
                }
                address += chunk;
                bytes += chunk;
                size -= chunk;
            }
            return true;
        }

        bool write_memory(std::uintptr_t address, void* buffer, std::size_t size) {
            auto* bytes = static_cast<std::uint8_t*>(buffer);
            while (size) {
                const std::size_t page_left = 0x1000 - (address & 0xFFF);
                const std::size_t chunk = size < page_left ? size : page_left;
                if (!NaWrite(m_process_id, address, static_cast<UINT32>(chunk), bytes)) {
                    m_last_error = STATUS_UNSUCCESSFUL;
                    return false;
                }
                address += chunk;
                bytes += chunk;
                size -= chunk;
            }
            return true;
        }

        template <typename ret_t = std::uintptr_t, typename addr_t>
        ret_t read(addr_t address) {
            ret_t value{};
            if (!read_memory(static_cast<std::uintptr_t>(address), &value, sizeof(value)))
                return ret_t{};
            return value;
        }

        template <typename data_t, typename addr_t>
        bool write(addr_t address, data_t value) {
            return write_memory(static_cast<std::uintptr_t>(address), &value, sizeof(value));
        }

        std::uintptr_t allocate_virtual(std::size_t size) {
            std::uint64_t out = 0;
            if (!NaAlloc(m_process_id, size, PAGE_EXECUTE_READWRITE, &out) || !out) {
                m_last_error = STATUS_UNSUCCESSFUL;
                return 0;
            }
            m_allocations[out] = size;
            return static_cast<std::uintptr_t>(out);
        }

        bool free_virtual(std::uintptr_t address) {
            if (!address)
                return false;
            auto it = m_allocations.find(address);
            if (it == m_allocations.end())
                return false;
            const bool ok = NaFree(m_process_id, address, it->second);
            if (ok)
                m_allocations.erase(it);
            return ok;
        }

        /* The shared driver works on already-committed regions; the injector
         * only uses this pair for its log line. */
        std::pair<std::uintptr_t, std::size_t> translate_linear(std::uintptr_t address) {
            return { address, 0x1000 };
        }

        std::uint32_t get_process_id(const wchar_t* name) const {
            HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
            if (snapshot == INVALID_HANDLE_VALUE)
                return 0;
            PROCESSENTRY32W entry{};
            entry.dwSize = sizeof(entry);
            std::uint32_t result = 0;
            if (Process32FirstW(snapshot, &entry)) {
                do {
                    if (!_wcsicmp(entry.szExeFile, name)) {
                        result = entry.th32ProcessID;
                        break;
                    }
                } while (Process32NextW(snapshot, &entry));
            }
            CloseHandle(snapshot);
            return result;
        }

        std::uintptr_t get_base_address() const { return m_base_address; }

        std::uintptr_t get_process_module(const wchar_t* name) const {
            for (const auto& [base, module_name] : get_process_modules())
                if (!_wcsicmp(module_name.c_str(), name))
                    return static_cast<std::uintptr_t>(base);
            return 0;
        }

        std::map<std::uintptr_t, std::wstring> get_process_modules() const {
            std::map<std::uintptr_t, std::wstring> modules;
            if (!m_peb)
                return modules;

            std::uint64_t ldr = 0;
            if (!NaRead(m_process_id, m_peb + 0x18, sizeof(ldr), &ldr) || !ldr)
                return modules;

            std::uint64_t head = 0;
            if (!NaRead(m_process_id, ldr + 0x10, sizeof(head), &head) || !head)
                return modules;

            std::uint64_t current = head;
            for (int guard = 0; guard < 512 && current; ++guard) {
                ldr_entry_t entry{};
                if (!NaRead(m_process_id, current, sizeof(entry), &entry))
                    break;

                if (entry.base_name.length && entry.base_name.length < 512 &&
                    entry.base_name.buffer && entry.dll_base) {
                    std::vector<wchar_t> raw(entry.base_name.length / 2 + 1, 0);
                    if (NaRead(m_process_id, entry.base_name.buffer,
                               entry.base_name.length, raw.data())) {
                        modules[static_cast<std::uintptr_t>(entry.dll_base)] = raw.data();
                    }
                }

                current = entry.load_flink;
                if (current == head)
                    break;
            }
            return modules;
        }

        std::uintptr_t get_module_export(std::uintptr_t module_base, const char* name) const {
            if (!module_base || !name)
                return 0;
            IMAGE_DOS_HEADER dos{};
            if (!NaRead(m_process_id, module_base, sizeof(dos), &dos) ||
                dos.e_magic != IMAGE_DOS_SIGNATURE)
                return 0;
            IMAGE_NT_HEADERS64 nt{};
            if (!NaRead(m_process_id, module_base + dos.e_lfanew, sizeof(nt), &nt) ||
                nt.Signature != IMAGE_NT_SIGNATURE)
                return 0;
            const auto& dir = nt.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
            if (!dir.VirtualAddress || !dir.Size)
                return 0;
            IMAGE_EXPORT_DIRECTORY exports{};
            if (!NaRead(m_process_id, module_base + dir.VirtualAddress, sizeof(exports), &exports))
                return 0;
            for (DWORD i = 0; i < exports.NumberOfNames; ++i) {
                DWORD name_rva = 0;
                if (!NaRead(m_process_id, module_base + exports.AddressOfNames + i * 4,
                            sizeof(name_rva), &name_rva))
                    continue;
                char candidate[256]{};
                if (!NaRead(m_process_id, module_base + name_rva, sizeof(candidate) - 1, candidate))
                    continue;
                if (strcmp(candidate, name))
                    continue;
                WORD ordinal = 0;
                if (!NaRead(m_process_id, module_base + exports.AddressOfNameOrdinals + i * 2,
                            sizeof(ordinal), &ordinal))
                    return 0;
                DWORD function_rva = 0;
                if (!NaRead(m_process_id, module_base + exports.AddressOfFunctions + ordinal * 4,
                            sizeof(function_rva), &function_rva))
                    return 0;
                return module_base + function_rva;
            }
            return 0;
        }

        void unload() {
            NaClose();
            m_allocations.clear();
        }

    public:
        std::uint32_t m_process_id{};
        std::uintptr_t m_base_address{};
        void* m_process_peb{};
        NTSTATUS m_last_error{ STATUS_SUCCESS };

    private:
        std::uint64_t m_peb{};
        std::unordered_map<std::uintptr_t, std::size_t> m_allocations;
    };
}
