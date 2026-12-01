@echo off
setlocal EnableExtensions DisableDelayedExpansion
cd /d "%~dp0.."

set "NO_PAUSE=0"
set "FORCE_TOOLCHAIN="

:PARSE_ARGS
if "%~1"=="" goto :ARGS_DONE
if /I "%~1"=="--ci" set "NO_PAUSE=1"
if /I "%~1"=="--no-pause" set "NO_PAUSE=1"
if /I "%~1"=="--llvm" set "FORCE_TOOLCHAIN=LLVM"
if /I "%~1"=="--msvc" set "FORCE_TOOLCHAIN=MSVC"
shift
goto :PARSE_ARGS

:ARGS_DONE
if not exist "build" mkdir "build"

set "OUT=build\DesktopFolderWidget.exe"

echo.
echo ============================================================
echo   Desktop Folder Widget v0.10.0 - compilacion nativa x64
echo ============================================================
echo.

if /I "%FORCE_TOOLCHAIN%"=="LLVM" goto :CHECK_LLVM
if /I "%FORCE_TOOLCHAIN%"=="MSVC" goto :CHECK_MSVC

where clang.exe >nul 2>nul
if errorlevel 1 goto :TRY_AUTO_MSVC
where lld-link.exe >nul 2>nul
if not errorlevel 1 goto :BUILD_LLVM

:TRY_AUTO_MSVC
where cl.exe >nul 2>nul
if errorlevel 1 goto :NO_TOOLCHAIN
where link.exe >nul 2>nul
if errorlevel 1 goto :NO_TOOLCHAIN
where lib.exe >nul 2>nul
if not errorlevel 1 goto :BUILD_MSVC

:NO_TOOLCHAIN

echo ERROR: no se encontro un compilador compatible.
echo.
echo Opcion 1: LLVM para Windows con clang.exe y lld-link.exe en PATH.
echo Opcion 2: x64 Native Tools Command Prompt de Visual Studio o Build Tools.
goto :FAIL

:CHECK_LLVM
where clang.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: no se encontro clang.exe.
    goto :FAIL
)
where lld-link.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: se encontro clang.exe, pero no lld-link.exe.
    goto :FAIL
)
goto :BUILD_LLVM

:CHECK_MSVC
where cl.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: no se encontro cl.exe. Abre x64 Native Tools Command Prompt.
    goto :FAIL
)
where link.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: no se encontro link.exe.
    goto :FAIL
)
where lib.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: no se encontro lib.exe.
    goto :FAIL
)
goto :BUILD_MSVC

:BUILD_LLVM
echo [1/3] Generando bibliotecas de importacion con LLD...
for %%L in (kernel32 user32 gdi32 shell32 ole32 advapi32) do (
    lld-link.exe /lib /machine:x64 /def:"src\imports\%%L.def" /out:"build\%%L.lib"
    if errorlevel 1 goto :FAIL
)

echo [2/3] Compilando codigo C nativo con Clang...
clang.exe --target=x86_64-pc-windows-msvc ^
    -fshort-wchar -ffreestanding -fno-builtin -fno-stack-protector ^
    -fno-ident -funwind-tables -O1 -Wall -Wextra -Werror ^
    -DUNICODE -D_UNICODE -I"src" -c "src\DesktopFolderWidget.c" ^
    -o "build\DesktopFolderWidget.obj"
if errorlevel 1 goto :FAIL

echo [3/3] Enlazando ejecutable sin CRT con LLD...
lld-link.exe "build\DesktopFolderWidget.obj" ^
    "build\kernel32.lib" "build\user32.lib" "build\gdi32.lib" ^
    "build\shell32.lib" "build\ole32.lib" "build\advapi32.lib" ^
    /subsystem:windows /entry:wWinMainCRTStartup /nodefaultlib ^
    /out:"%OUT%" /opt:ref /opt:icf /manifest:embed ^
    /manifestinput:"src\app.manifest" /manifestuac:no /machine:x64
if errorlevel 1 goto :FAIL
goto :SUCCESS

:BUILD_MSVC
echo [1/3] Generando bibliotecas de importacion con LIB...
for %%L in (kernel32 user32 gdi32 shell32 ole32 advapi32) do (
    lib.exe /nologo /machine:x64 /def:"src\imports\%%L.def" /out:"build\%%L.lib"
    if errorlevel 1 goto :FAIL
)

echo [2/3] Compilando codigo C nativo con MSVC...
cl.exe /nologo /c /TC /std:c11 /O1 /GS- /Zl /W4 /WX /utf-8 ^
    /DUNICODE /D_UNICODE /I"src" ^
    /Fo"build\DesktopFolderWidget.obj" "src\DesktopFolderWidget.c"
if errorlevel 1 goto :FAIL

echo [3/3] Enlazando ejecutable sin CRT con LINK...
link.exe /nologo "build\DesktopFolderWidget.obj" ^
    "build\kernel32.lib" "build\user32.lib" "build\gdi32.lib" ^
    "build\shell32.lib" "build\ole32.lib" "build\advapi32.lib" ^
    /subsystem:windows /entry:wWinMainCRTStartup /nodefaultlib ^
    /out:"%OUT%" /opt:ref /opt:icf /manifest:embed ^
    /manifestinput:"src\app.manifest" /manifestuac:no /machine:x64
if errorlevel 1 goto :FAIL

goto :SUCCESS

:SUCCESS
echo.
for %%F in ("%OUT%") do echo COMPILACION CORRECTA: %%~fF  ^(%%~zF bytes^)
echo.
if "%NO_PAUSE%"=="0" pause
exit /b 0

:FAIL
echo.
echo La compilacion no termino correctamente.
echo Revisa el primer mensaje de error mostrado arriba.
echo.
if "%NO_PAUSE%"=="0" pause
exit /b 1
