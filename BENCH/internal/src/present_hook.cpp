#include "present_hook.h"
#include "features.h"

#include "../ui/generated/generated_ui.hpp"
#include "../ui/lazy.h"
#include <imgui.h>
#include <imgui_impl_dx11.h>
#include <imgui_impl_win32.h>

#include <d3d11.h>
#include <dxgi.h>
#include <atomic>
#include <cstring>
#include <cstdlib>
#include <cwchar>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND window, UINT message, WPARAM w_param, LPARAM l_param);

namespace bench {
    namespace present_hook {
        using present_fn = HRESULT (*)(IDXGISwapChain*, UINT, UINT);

        static std::atomic<bool> g_busy{ false };
        static std::atomic<bool> g_installed{ false };
        static std::atomic<bool> g_menu{ true };
        static bool g_insert_down = false;

        static present_fn g_original = nullptr;
        static std::uintptr_t g_slot = 0;
        static HWND g_window = nullptr;
        static WNDPROC g_original_wndproc = nullptr;

        static ID3D11Device* g_device = nullptr;
        static ID3D11DeviceContext* g_context = nullptr;
        static IDXGISwapChain* g_swap = nullptr;
        static bool g_imgui_ready = false;

        static bool in_module(std::uintptr_t address, const wchar_t* module) {
            HMODULE base = GetModuleHandleW(module);
            if (!base)
                return false;
            auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
            auto* nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(
                reinterpret_cast<std::uint8_t*>(base) + dos->e_lfanew);
            const auto start = reinterpret_cast<std::uintptr_t>(base);
            return address >= start && address < start + nt->OptionalHeader.SizeOfImage;
        }

        /* Find a saved graphics-hook Present pointer by shape: a 64-bit value
         * in a writable, non-executable section that points into dxgi/d3d11
         * and is read from code through a RIP-relative reference. */
        static bool slot_referenced(std::uintptr_t base, std::uintptr_t slot) {
            auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
            auto* nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(
                reinterpret_cast<std::uint8_t*>(base) + dos->e_lfanew);
            auto* sections = IMAGE_FIRST_SECTION(nt);

            for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
                const auto& section = sections[i];
                if (!(section.Characteristics & IMAGE_SCN_MEM_EXECUTE))
                    continue;
                const std::uint32_t size = section.Misc.VirtualSize
                    ? section.Misc.VirtualSize : section.SizeOfRawData;
                const auto* code = reinterpret_cast<const std::uint8_t*>(base + section.VirtualAddress);
                const std::uint32_t limit = size < 0x200000 ? size : 0x200000;

                for (std::uint32_t offset = 0; offset + 8 <= limit; ++offset) {
                    std::int32_t displacement = 0;
                    std::uintptr_t target = 0;
                    const std::uint8_t* p = code + offset;

                    if ((p[0] == 0x48 || p[0] == 0x4C) &&
                        (p[1] == 0x8B || p[1] == 0x8D) && (p[2] & 0xC7) == 0x05) {
                        std::memcpy(&displacement, p + 3, sizeof(displacement));
                        target = reinterpret_cast<std::uintptr_t>(p) + 7 + displacement;
                    } else if (p[0] == 0xFF && (p[1] == 0x15 || p[1] == 0x25)) {
                        std::memcpy(&displacement, p + 2, sizeof(displacement));
                        target = reinterpret_cast<std::uintptr_t>(p) + 6 + displacement;
                    }

                    if (target == slot)
                        return true;
                }
            }
            return false;
        }

        static std::uintptr_t find_present_slot() {
            HMODULE hook = GetModuleHandleW(L"graphics-hook64.dll");
            if (!hook)
                return 0;
            const auto base = reinterpret_cast<std::uintptr_t>(hook);

            wchar_t override_rva[32]{};
            if (GetEnvironmentVariableW(L"BENCH_PRESENT_RVA", override_rva, 32) > 0) {
                wchar_t* end = nullptr;
                const unsigned long long rva = wcstoull(override_rva, &end, 16);
                if (rva > 0x1000 && rva < 0x10000000) {
                    const auto slot = base + rva;
                    const auto value = *reinterpret_cast<std::uintptr_t*>(slot);
                    if (in_module(value, L"dxgi.dll") || in_module(value, L"d3d11.dll"))
                        return slot;
                }
            }

            auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(hook);
            auto* nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(
                reinterpret_cast<std::uint8_t*>(hook) + dos->e_lfanew);
            auto* sections = IMAGE_FIRST_SECTION(nt);

            for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
                const auto& section = sections[i];
                if (!(section.Characteristics & IMAGE_SCN_MEM_WRITE) ||
                    (section.Characteristics & IMAGE_SCN_MEM_EXECUTE))
                    continue;

                const auto* data = reinterpret_cast<const std::uint8_t*>(
                    base + section.VirtualAddress);
                const std::uint32_t size = section.Misc.VirtualSize
                    ? section.Misc.VirtualSize : section.SizeOfRawData;
                const std::uint32_t limit = size < 0x100000 ? size : 0x100000;

                for (std::uint32_t offset = 0; offset + 8 <= limit; offset += 8) {
                    std::uintptr_t value = 0;
                    std::memcpy(&value, data + offset, sizeof(value));
                    if (value < 0x10000 || value > 0x00007FFFFFFFFFFF)
                        continue;
                    if (!in_module(value, L"dxgi.dll") && !in_module(value, L"d3d11.dll"))
                        continue;
                    const auto slot = reinterpret_cast<std::uintptr_t>(data) + offset;
                    if (!slot_referenced(base, slot))
                        continue;
                    return slot;
                }
            }
            return 0;
        }

        static LRESULT CALLBACK hooked_wndproc(HWND window, UINT message,
                                               WPARAM wparam, LPARAM lparam) {
            if (ImGui_ImplWin32_WndProcHandler(window, message, wparam, lparam))
                return 1;
            return CallWindowProcW(g_original_wndproc, window, message, wparam, lparam);
        }

        static bool initialize_graphics(IDXGISwapChain* swap) {
            if (g_imgui_ready && g_swap == swap)
                return true;

            DXGI_SWAP_CHAIN_DESC description{};
            if (FAILED(swap->GetDesc(&description)) || !description.OutputWindow)
                return false;

            ID3D11Device* device = nullptr;
            if (FAILED(swap->GetDevice(__uuidof(ID3D11Device),
                                       reinterpret_cast<void**>(&device))) || !device)
                return false;

            ID3D11DeviceContext* context = nullptr;
            device->GetImmediateContext(&context);
            if (!context) {
                device->Release();
                return false;
            }

            if (!g_imgui_ready) {
                ImGui::CreateContext();
                ImGuiIO& io = ImGui::GetIO();
                io.IniFilename = nullptr;
                io.LogFilename = nullptr;
                if (!ImGui_ImplWin32_Init(description.OutputWindow)) {
                    context->Release();
                    device->Release();
                    return false;
                }
                if (!ImGui_ImplDX11_Init(device, context)) {
                    ImGui_ImplWin32_Shutdown();
                    context->Release();
                    device->Release();
                    return false;
                }
                (void)figma_generated::setup_generated_fonts();

                g_window = description.OutputWindow;
                g_original_wndproc = reinterpret_cast<WNDPROC>(
                    SetWindowLongPtrW(g_window, GWLP_WNDPROC,
                                      reinterpret_cast<LONG_PTR>(&hooked_wndproc)));
                g_imgui_ready = true;
            }

            if (g_device)
                g_device->Release();
            if (g_context)
                g_context->Release();

            g_device = device;
            g_context = context;
            g_swap = swap;
            lazyui::app = { g_window, g_device, g_context, g_swap };
            return true;
        }

        static HRESULT WINAPI hooked_present(IDXGISwapChain* swap, UINT sync, UINT flags) {
            if (!swap || !g_original)
                return g_original ? g_original(swap, sync, flags) : E_FAIL;

            if (g_busy.exchange(true))
                return g_original(swap, sync, flags);

            const bool insert = (GetAsyncKeyState(VK_INSERT) & 0x8000) != 0;
            if (insert && !g_insert_down)
                g_menu = !g_menu;
            g_insert_down = insert;

            if (initialize_graphics(swap) && g_menu.load()) {
                ImGui_ImplDX11_NewFrame();
                ImGui_ImplWin32_NewFrame();
                ImGui::NewFrame();
                figma_generated::render();
                bench::sync_from_ui();
                ImGui::Render();
                ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
            }

            g_busy = false;
            return g_original(swap, sync, flags);
        }

        bool install() {
            if (g_installed)
                return true;

            g_slot = find_present_slot();
            if (!g_slot) {
                return false;
            }

            g_original = reinterpret_cast<present_fn>(*reinterpret_cast<std::uintptr_t*>(g_slot));
            if (!g_original)
                return false;

            DWORD old_protection = 0;
            if (!VirtualProtect(reinterpret_cast<void*>(g_slot), sizeof(std::uintptr_t),
                                PAGE_READWRITE, &old_protection))
                return false;

            *reinterpret_cast<std::uintptr_t*>(g_slot) =
                reinterpret_cast<std::uintptr_t>(&hooked_present);

            DWORD ignored = 0;
            VirtualProtect(reinterpret_cast<void*>(g_slot), sizeof(std::uintptr_t),
                           old_protection, &ignored);

            g_installed = true;
            return true;
        }

        void shutdown() {
            if (g_slot && g_original) {
                DWORD ignored = 0;
                VirtualProtect(reinterpret_cast<void*>(g_slot), sizeof(std::uintptr_t),
                               PAGE_READWRITE, &ignored);
                *reinterpret_cast<std::uintptr_t*>(g_slot) =
                    reinterpret_cast<std::uintptr_t>(g_original);
            }
            g_installed = false;

            if (g_window && g_original_wndproc)
                SetWindowLongPtrW(g_window, GWLP_WNDPROC,
                                  reinterpret_cast<LONG_PTR>(g_original_wndproc));

            if (g_imgui_ready) {
                ImGui_ImplDX11_Shutdown();
                ImGui_ImplWin32_Shutdown();
                ImGui::DestroyContext();
                g_imgui_ready = false;
            }
            if (g_context) { g_context->Release(); g_context = nullptr; }
            if (g_device) { g_device->Release(); g_device = nullptr; }
            g_swap = nullptr;
        }
    }
}
