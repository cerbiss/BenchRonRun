@echo off
setlocal
cd /d "%~dp0"

if not exist "kdmapper.exe" (
  echo [ERROR] put kdmapper.exe in this folder
  exit /b 1
)
if not exist "driver.sys" (
  echo [ERROR] build the driver first: build_all.bat
  exit /b 1
)
if not exist "internal\build\Release\RobRunInternal.dll" (
  echo [ERROR] build the internal dll first: build_all.bat
  exit /b 1
)

echo ===== loading shared driver =====
kdmapper.exe driver.sys

echo ===== injecting internal =====
if not exist "builds\bench-injector.exe" (
  echo [ERROR] build the injector first: build_all.bat
  exit /b 1
)
builds\bench-injector.exe "internal\build\Release\RobRunInternal.dll"

endlocal
