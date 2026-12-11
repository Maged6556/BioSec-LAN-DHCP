@echo off
setlocal
set "APP=%~dp0BioSec-LAN-Portable.exe"

if not exist "%APP%" (
  echo BioSec-LAN-Portable.exe was not found beside this launcher.
  echo Download it from the repository's Releases page.
  pause
  exit /b 1
)

start "BioSec-LAN" "%APP%"
endlocal
