@echo off
setlocal
cd /d "%~dp0"

powershell -NoProfile -Command "if (-not ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) { exit 1 }"
if errorlevel 1 (
  echo [ERROR] Run this as Administrator.
  pause
  exit /b 1
)

echo [*] phase 1 - shared driver, game must be closed

tasklist /FI "IMAGENAME eq ROB RUN.exe" 2>nul | find /I "ROB RUN.exe" >nul
if not errorlevel 1 (
  echo [ERROR] Close ROB RUN first - EAC blocks the mapper.
  pause
  exit /b 1
)

reg query "HKLM\SYSTEM\NaCoreFilter" /v Key >nul 2>nul
if errorlevel 1 (
  tools\kdmapper.exe driver.sys <nul
  echo     mapper exit: %errorlevel%
) else (
  echo     driver already loaded, skipping mapper
)

echo [*] phase 2 - waiting for ROB RUN, start the game now
:wait_game
tasklist /FI "IMAGENAME eq ROB RUN.exe" 2>nul | find /I "ROB RUN.exe" >nul
if errorlevel 1 (
  timeout /t 2 /nobreak >nul
  goto :wait_game
)

echo [*] game detected, waiting for OBS
:wait_obs
tasklist /FI "IMAGENAME eq obs64.exe" 2>nul | find /I "obs64.exe" >nul
if errorlevel 1 (
  timeout /t 2 /nobreak >nul
  goto :wait_obs
)

echo [*] injecting internal dll
builds\bench-injector.exe internal\build\Release\RobRunInternal.dll <nul
echo     injector exit: %errorlevel%

endlocal
