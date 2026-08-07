@echo off
setlocal EnableExtensions DisableDelayedExpansion
cd /d "%~dp0.."

set "NO_PAUSE=0"
set "OPTIONAL=0"

:PARSE_ARGS
if "%~1"=="" goto :ARGS_DONE
if /I "%~1"=="--ci" set "NO_PAUSE=1"
if /I "%~1"=="--no-pause" set "NO_PAUSE=1"
if /I "%~1"=="--optional" set "OPTIONAL=1"
shift
goto :PARSE_ARGS

:ARGS_DONE
where clang.exe >nul 2>nul
if errorlevel 1 (
    if "%OPTIONAL%"=="1" (
        echo ADVERTENCIA: clang.exe no esta disponible; se omite el analisis estatico.
        exit /b 0
    )
    echo ERROR: clang.exe no esta disponible.
    goto :FAIL
)

if not exist "build\analysis" mkdir "build\analysis"

echo Analizando DesktopFolderWidget.c con Clang...
clang.exe --target=x86_64-pc-windows-msvc ^
    -fshort-wchar -ffreestanding -fno-builtin -fno-stack-protector ^
    -Wall -Wextra -Werror -DUNICODE -D_UNICODE -I"src" --analyze ^
    -Xanalyzer -analyzer-output=text ^
    "src\DesktopFolderWidget.c" ^
    2>"build\analysis\clang-analysis.txt"
if errorlevel 1 goto :FAIL

echo ANALISIS CORRECTO. Informe: build\analysis\clang-analysis.txt
if "%NO_PAUSE%"=="0" pause
exit /b 0

:FAIL
echo El analisis no termino correctamente.
if "%NO_PAUSE%"=="0" pause
exit /b 1
