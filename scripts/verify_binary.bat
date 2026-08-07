@echo off
setlocal EnableExtensions EnableDelayedExpansion
cd /d "%~dp0.."

set "NO_PAUSE=0"
if /I "%~1"=="--ci" set "NO_PAUSE=1"
if /I "%~1"=="--no-pause" set "NO_PAUSE=1"

set "EXE=build\DesktopFolderWidget.exe"
if not exist "%EXE%" (
    echo ERROR: no existe %EXE%. Compila primero.
    goto :FAIL
)
if not exist "build\verification" mkdir "build\verification"

where dumpbin.exe >nul 2>nul
if errorlevel 1 goto :TRY_LLVM

dumpbin.exe /nologo /headers "%EXE%" >"build\verification\headers.txt"
dumpbin.exe /nologo /dependents "%EXE%" >"build\verification\dependents.txt"
if errorlevel 1 goto :FAIL

goto :CHECK_REPORTS

:TRY_LLVM
where llvm-objdump.exe >nul 2>nul
if errorlevel 1 (
    echo ADVERTENCIA: no se encontro dumpbin.exe ni llvm-objdump.exe.
    echo Se calculara el SHA-256, pero no se inspeccionaran encabezados.
    goto :HASH_ONLY
)
llvm-objdump.exe -p "%EXE%" >"build\verification\headers-and-imports.txt"
if errorlevel 1 goto :FAIL
copy /y "build\verification\headers-and-imports.txt" "build\verification\headers.txt" >nul
copy /y "build\verification\headers-and-imports.txt" "build\verification\dependents.txt" >nul

:CHECK_REPORTS
findstr /I /C:"mscoree.dll" /C:"vcruntime" /C:"msvcp" /C:"ucrtbase.dll" "build\verification\dependents.txt" >nul
if not errorlevel 1 (
    echo ERROR: se encontro una dependencia de CLR o CRT no permitida.
    type "build\verification\dependents.txt"
    goto :FAIL
)

for %%D in (KERNEL32.dll USER32.dll GDI32.dll SHELL32.dll OLE32.dll ADVAPI32.dll) do (
    findstr /I /C:"%%D" "build\verification\dependents.txt" >nul
    if errorlevel 1 (
        echo ERROR: no se encontro la dependencia esperada %%D.
        goto :FAIL
    )
)

:HASH_ONLY
call :HASH_FILE "%EXE%" EXE_HASH
>"build\verification\SHA256.txt" echo !EXE_HASH!  DesktopFolderWidget.exe

echo VALIDACION COMPLETADA.
echo SHA-256: !EXE_HASH!
echo Informes: build\verification
if "%NO_PAUSE%"=="0" pause
exit /b 0

:HASH_FILE
setlocal EnableDelayedExpansion
set "LOCAL_HASH="
for /f "skip=1 delims=" %%H in ('certutil -hashfile "%~1" SHA256') do if not defined LOCAL_HASH set "LOCAL_HASH=%%H"
set "LOCAL_HASH=!LOCAL_HASH: =!"
endlocal & set "%~2=%LOCAL_HASH%"
exit /b 0

:FAIL
if "%NO_PAUSE%"=="0" pause
exit /b 1
