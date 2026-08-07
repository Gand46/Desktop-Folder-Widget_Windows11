@echo off
call "%~dp0scripts\build_x64.bat" %*
exit /b %errorlevel%
