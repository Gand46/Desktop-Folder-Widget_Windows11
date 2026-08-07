@echo off
setlocal EnableExtensions EnableDelayedExpansion
cd /d "%~dp0.."

set "NO_PAUSE=0"
if /I "%~1"=="--ci" set "NO_PAUSE=1"
if /I "%~1"=="--no-pause" set "NO_PAUSE=1"

set /p PROJECT_VERSION=<VERSION
set "EXE=build\DesktopFolderWidget.exe"
set "PACKAGE_NAME=Desktop-Folder-Widget-v%PROJECT_VERSION%-Windows11-x64"
set "STAGE=dist\%PACKAGE_NAME%"
set "ZIP=dist\%PACKAGE_NAME%.zip"
set "EXE_RELEASE=dist\DesktopFolderWidget-v%PROJECT_VERSION%-Windows11-x64.exe"

if not exist "%EXE%" (
    echo ERROR: no existe %EXE%. Compila primero.
    goto :FAIL
)

if exist "dist" rmdir /s /q "dist"
mkdir "%STAGE%\Accesos\Juegos" || goto :FAIL
mkdir "%STAGE%\Accesos\Emuladores" || goto :FAIL
mkdir "%STAGE%\Sonidos" || goto :FAIL

copy /y "%EXE%" "%STAGE%\DesktopFolderWidget.exe" >nul || goto :FAIL
copy /y "packaging\config.ini" "%STAGE%\config.ini" >nul || goto :FAIL
copy /y "packaging\LEEME.html" "%STAGE%\LEEME.html" >nul || goto :FAIL
copy /y "README.md" "%STAGE%\README.md" >nul || goto :FAIL
copy /y "CHANGELOG.md" "%STAGE%\CHANGELOG.md" >nul || goto :FAIL
copy /y "LICENSE" "%STAGE%\LICENSE.txt" >nul || goto :FAIL
copy /y "RELEASE_NOTES.md" "%STAGE%\RELEASE_NOTES.md" >nul || goto :FAIL
copy /y "packaging\CONFIGURACION_TACTIL.txt" "%STAGE%\CONFIGURACION_TACTIL.txt" >nul || goto :FAIL
copy /y "packaging\MODO_EDICION_Y_SONIDO.txt" "%STAGE%\MODO_EDICION_Y_SONIDO.txt" >nul || goto :FAIL
copy /y "packaging\ACCESO_DIRECTO_MODO_EDICION.txt" "%STAGE%\ACCESO_DIRECTO_MODO_EDICION.txt" >nul || goto :FAIL
copy /y "packaging\Alternar_Modo_Edicion.bat" "%STAGE%\Alternar_Modo_Edicion.bat" >nul || goto :FAIL
copy /y "docs\VALIDACION_TECNICA_ORIGINAL.txt" "%STAGE%\VALIDACION_TECNICA.txt" >nul || goto :FAIL
copy /y "packaging\Sonidos\Abrir.wav" "%STAGE%\Sonidos\Abrir.wav" >nul || goto :FAIL
copy /y "packaging\Sonidos\LEEME.txt" "%STAGE%\Sonidos\LEEME.txt" >nul || goto :FAIL
copy /y "packaging\Accesos\Juegos\COLOCA_AQUI_LOS_ACCESOS_DIRECTOS.txt" "%STAGE%\Accesos\Juegos\COLOCA_AQUI_LOS_ACCESOS_DIRECTOS.txt" >nul || goto :FAIL
copy /y "packaging\Accesos\Emuladores\COLOCA_AQUI_LOS_ACCESOS_DIRECTOS.txt" "%STAGE%\Accesos\Emuladores\COLOCA_AQUI_LOS_ACCESOS_DIRECTOS.txt" >nul || goto :FAIL

call :HASH_FILE "%STAGE%\DesktopFolderWidget.exe" EXE_HASH
>"%STAGE%\SHA256SUMS.txt" echo !EXE_HASH!  DesktopFolderWidget.exe

copy /y "%EXE%" "%EXE_RELEASE%" >nul || goto :FAIL

where tar.exe >nul 2>nul
if not errorlevel 1 (
    pushd "dist"
    tar.exe -a -c -f "%PACKAGE_NAME%.zip" "%PACKAGE_NAME%"
    set "ZIP_ERROR=!errorlevel!"
    popd
    if not "!ZIP_ERROR!"=="0" goto :FAIL
    goto :ZIP_DONE
)

where 7z.exe >nul 2>nul
if not errorlevel 1 (
    pushd "dist"
    7z.exe a -tzip "%PACKAGE_NAME%.zip" "%PACKAGE_NAME%" >nul
    set "ZIP_ERROR=!errorlevel!"
    popd
    if not "!ZIP_ERROR!"=="0" goto :FAIL
    goto :ZIP_DONE
)

echo ERROR: no se encontro tar.exe ni 7z.exe para crear el ZIP.
goto :FAIL

:ZIP_DONE
call :HASH_FILE "%ZIP%" ZIP_HASH
call :HASH_FILE "%EXE_RELEASE%" EXE_RELEASE_HASH
>"dist\SHA256SUMS.txt" (
    echo !ZIP_HASH!  %PACKAGE_NAME%.zip
    echo !EXE_RELEASE_HASH!  DesktopFolderWidget-v%PROJECT_VERSION%-Windows11-x64.exe
)

echo.
echo PAQUETE CREADO:
echo   %ZIP%
echo   %EXE_RELEASE%
echo   dist\SHA256SUMS.txt
echo.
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
echo.
echo El empaquetado no termino correctamente.
if "%NO_PAUSE%"=="0" pause
exit /b 1
