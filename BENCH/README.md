# BENCH — ROB RUN internal

Shared-memory driver + injector + internal DLL built around the supplied LazyUI.

## Layout

```
driver\        sc.h, sc_drv.c, sc_client.*, build_driver.bat, driver.sys
injector\      bench-injector source (sharedmem backend, no orelia driver/DLL)
internal\      RobRunInternal.dll — C/C++ internal module, DX11 Present hook + LazyUI
builds\        bench-injector.exe (output)
scan_report.md deep check of all three supplied archives
```

Removed from the project: orelia-ioctl driver, orelia-mapper, orelia-internal DLL,
and every prebuilt orelia binary from the supplied archive.

## Build

`build_all.bat` — MSVC v145, SDK 10.0.26100.0, x64. All three units compile clean.

## Run

1. Put `kdmapper.exe` next to `driver.sys`.
   `kdmapper.exe driver.sys`
   The driver creates `HKLM\SYSTEM\NaCoreFilter` with `Key` and `Shm`, then a
   worker thread services the shared section.
2. Start OBS with a Game Capture source on ROB RUN and leave the preview live.
   The injector's execution trigger is the saved Present pointer inside
   `graphics-hook64.dll` — same method as the supplied injector.
3. `builds\bench-injector.exe "C:\...\RobRunInternal.dll"`
   Optional: `BENCH_TARGET=SomeGame.exe`, `BENCH_PRESENT_RVA=<hex RVA>`.
4. In game: INSERT toggles the menu.

## Notes

- Driver gained `NA_CMD_FREE` (ZwFreeVirtualMemory) so the injector can clean up
  every allocation it makes for the manual map and the shellcode.
- Injector's `driver.hxx` is a thin wrapper over `sc_client.cpp`: read, write,
  base, PEB, alloc, free, PEB/LDR module walk. No device, no IOCTL.
- Internal DLL hooks the saved Present pointer, binds ImGui to the game's
  swapchain/window, and calls `figma_generated::render()` every frame.
- `src\features.cpp` copies the generated UI toggles into `bench::feature_state`.
  That struct is the only surface the later feature pass needs.
- Unsigned kernel driver: load in a VM or a throwaway machine first.
- If the Present slot scan misses: set `BENCH_PRESENT_RVA` to the hex RVA of
  graphics-hook64.dll's RealPresent slot.
