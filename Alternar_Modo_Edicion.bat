@echo off
setlocal
cd /d "%~dp0"
if exist "DesktopFolderWidget.exe" (
    start "" "DesktopFolderWidget.exe" --edit
    exit /b 0
)
if exist "build\DesktopFolderWidget.exe" (
    start "" "build\DesktopFolderWidget.exe" --edit
    exit /b 0
)
echo ERROR: no se encontro DesktopFolderWidget.exe.
echo Compila el proyecto o ejecuta este BAT desde la carpeta portable.
pause
exit /b 1
