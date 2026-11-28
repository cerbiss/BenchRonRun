@echo off
setlocal
cd /d "%~dp0"

powershell -NoProfile -Command "if (-not ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) { exit 1 }"
if errorlevel 1 (
  echo [ERROR] Run this as Administrator.
  pause
  exit /b 1
)

tasklist /FI "IMAGENAME eq ROB RUN.exe" 2>nul | find /I "ROB RUN.exe" >nul
if errorlevel 1 (
  echo [ERROR] ROB RUN is not running.
  pause
  exit /b 1
)

reg query "HKLM\SYSTEM\NaCoreFilter" /v Key >nul 2>nul
if errorlevel 1 (
  echo [ERROR] Driver not loaded. Run load_driver.bat with the game closed first.
  pause
  exit /b 1
)

echo [*] injecting internal dll
builds\bench-injector.exe internal\build\Release\RobRunInternal.dll <nul
echo     injector exit: %errorlevel%

endlocal
