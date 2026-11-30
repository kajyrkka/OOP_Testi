@echo off
rem Kurssirepon kayttoonotto (Windows). Aja kerran kloonauksen jalkeen:
rem     .\setup-windows.cmd      (tai tuplaklikkaa tiedostoa)
rem The actual work is done by tools\setup-windows.ps1.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\setup-windows.ps1"
set "RESULT=%ERRORLEVEL%"
if not defined OOP_NO_PAUSE pause
exit /b %RESULT%
