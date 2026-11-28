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

## Run — two phases

EAC blocks the mapper while ROB RUN is running, so the driver loads first.

1. Close ROB RUN. As Administrator, run `load_driver.bat` (or `tools\kdmapper.exe driver.sys`).
   The driver creates `HKLM\SYSTEM\NaCoreFilter` with `Key` and `Shm`, then a
   system worker services the shared section.
2. Start OBS with a Game Capture source on ROB RUN and leave the preview live.
   The injector's execution trigger is the saved Present pointer inside
   `graphics-hook64.dll`.
3. Start ROB RUN, then run `inject.bat` as Administrator.
   `run_pc.bat` does all of this in one shot: loads the driver with the game
   closed, waits for ROB RUN and OBS to appear, then injects automatically.
4. In game: INSERT toggles the menu.

Optional: `BENCH_TARGET=SomeGame.exe`, `BENCH_PRESENT_RVA=<hex RVA>`.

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
