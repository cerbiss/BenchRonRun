@echo off
setlocal
cd /d "%~dp0"

set "MSB=C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\amd64\MSBuild.exe"
if not exist "%MSB%" (
  for %%P in (
    "C:\Program Files\Microsoft Visual Studio\2022\Community"
    "C:\Program Files\Microsoft Visual Studio\2022\BuildTools"
  ) do if not defined MSB if exist "%%~P\MSBuild\Current\Bin\amd64\MSBuild.exe" set "MSB=%%~P\MSBuild\Current\Bin\amd64\MSBuild.exe"
)

echo ===== shared driver =====
call "%~dp0driver\build_driver.bat"
echo DRIVER_EXIT=%ERRORLEVEL%

echo ===== injector =====
"%MSB%" injector\bench-injector.vcxproj /t:Build /p:Configuration=Release /p:Platform=x64 /m /v:m
echo INJECTOR_EXIT=%ERRORLEVEL%

echo ===== internal dll =====
"%MSB%" internal\bench-internal.vcxproj /t:Build /p:Configuration=Release /p:Platform=x64 /m /v:m
echo INTERNAL_EXIT=%ERRORLEVEL%

endlocal
