Deep check of the three supplied archives — 28 Nov 2026.

Archives
- Sharedmem Driver_[unknowncheats.me]_.zip   SHA256 8f9c... (8465 bytes)
- 9zxnk31.rar                                (1,958,332 bytes)
- inj_[unknowncheats.me]_.zip                 (1,392,708 bytes)

Method
- Full recursive extraction into _inspect (three separate trees).
- SHA256 + Shannon entropy on every file.
- PE parse of every executable: section entropy, imports, exports,
  security directory, timestamp, subsystem, entry point.
- Byte regex sweep for URLs, IPs, domains, download+exec, persistence,
  injection, crypto, credential/stealer/keylogger strings.
- Manual source audit of the driver, injector and UI trees.

Verdict: no malware, no exfiltration, no persistence, no downloader.

Details
- Only URLs found: github.com/TheCruZ/kdmapper (driver README),
  asmjit.com / github.com/asmjit (bundled JIT library),
  http://msdl.microsoft.com/download/symbols (debug symbol path in the
  prebuilt injector/mapper). No C2, no raw IP, no unknown domain.
- No winsock/wininet/winhttp imports in any binary.
- No run-key/task/service persistence in any shipped binary.
- orelia-mapper.exe has RegSetValueEx for its driver service entry and
  AdjustTokenPrivileges — expected for a vulnerable-driver mapper. It is
  removed from the build entirely.
- orelia-ioctl.sys has an "fothk" executable section and only ntoskrnl
  imports — a hook driver. Removed from the build entirely.
- orelia-internal\dllmain.cpp had a hardcoded C:\paste.dll manual-map
  loader. That DLL is removed from the build entirely.
- Everything is unsigned, recent (Sep-Nov 2026), normal MSVC layout.
  No packer, no high-entropy overlay, no certificate table.

Shipped binaries re-audited after the rebuild
- driver.sys            SHA256 2698b7a2bb95e80e...
- builds\bench-injector.exe  SHA256 f26f6582a800c50...
- internal\build\Release\RobRunInternal.dll  SHA256 edea55392f9c0ea8...
No network imports in any of the three.
