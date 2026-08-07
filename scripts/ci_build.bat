@echo off
setlocal EnableExtensions DisableDelayedExpansion
cd /d "%~dp0.."

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo ERROR: no se encontro vswhere.exe en el runner.
    exit /b 1
)

set "VSROOT="
for /f "usebackq tokens=*" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%I"
if not defined VSROOT (
    echo ERROR: no se encontro Visual Studio con herramientas C++ x64.
    exit /b 1
)

call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1

call scripts\build_x64.bat --msvc --ci
if errorlevel 1 exit /b 1

call scripts\analyze.bat --optional --ci
if errorlevel 1 exit /b 1

call scripts\verify_binary.bat --ci
if errorlevel 1 exit /b 1

call scripts\package_release.bat --ci
if errorlevel 1 exit /b 1

exit /b 0
