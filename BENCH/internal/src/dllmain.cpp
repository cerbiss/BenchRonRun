#include <Windows.h>
#include "present_hook.h"
#include "../../driver/sc_client.h"

namespace {
    HANDLE g_worker = nullptr;

    DWORD WINAPI worker(LPVOID) {
        /* OBS installs its graphics hook asynchronously. Wait for the
         * Present slot, then take the overlay hook. */
        for (;;) {
            if (GetModuleHandleW(L"graphics-hook64.dll")) {
                if (bench::present_hook::install())
                    break;
            }
            Sleep(250);
        }

        /* The cheat itself is internal. The shared driver stays available for
         * later feature passes that need a kernel read/write primitive. */
        (void)NaInit();

        for (;;)
            Sleep(1000);
        return 0;
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(module);
        g_worker = CreateThread(nullptr, 0, worker, nullptr, 0, nullptr);
        if (g_worker)
            CloseHandle(g_worker);
        break;
    case DLL_PROCESS_DETACH:
        bench::present_hook::shutdown();
        NaClose();
        break;
    default:
        break;
    }
    return TRUE;
}
