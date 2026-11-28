@echo off
setlocal
cd /d "%~dp0"

powershell -NoProfile -Command "if (-not ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) { exit 1 }"
if errorlevel 1 (
  echo [ERROR] Run this as Administrator.
  pause
  exit /b 1
)

echo [*] loading shared driver
tools\kdmapper.exe driver.sys <nul
echo     mapper exit: %errorlevel%

echo [*] injecting internal dll
builds\bench-injector.exe internal\build\Release\RobRunInternal.dll <nul
echo     injector exit: %errorlevel%

endlocal
