@echo off
setlocal
set "APP=%~dp0BioSec-LAN.exe"

if not exist "%APP%" (
  set "APP=%~dp0dist\windows\BioSec-LAN.exe"
)

if not exist "%APP%" (
  set "APP=%~dp0build-mingw\BioSec-LAN.exe"
)

if not exist "%APP%" (
  echo BioSec-LAN.exe was not found beside this launcher.
  echo Download the repository ZIP or the Windows release and extract it completely.
  pause
  exit /b 1
)

start "BioSec-LAN" "%APP%"
endlocal
