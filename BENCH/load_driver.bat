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
if not errorlevel 1 (
  echo [ERROR] ROB RUN is running. Close it before loading the driver - EAC blocks the mapper.
  pause
  exit /b 1
)

echo [*] loading shared driver
tools\kdmapper.exe driver.sys <nul
echo     mapper exit: %errorlevel%

endlocal
