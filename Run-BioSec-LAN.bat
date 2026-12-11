@echo off
setlocal
set "APP=%~dp0BioSec-LAN.exe"

if not exist "%APP%" (
  echo BioSec-LAN.exe was not found beside this launcher.
  echo Download the ready-to-run Windows package from the repository's Actions tab,
  echo extract the entire package into one folder, then run this file again.
  pause
  exit /b 1
)

start "BioSec-LAN" "%APP%"
endlocal
