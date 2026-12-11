@echo off
setlocal
set "QT_BIN=E:\Qt\6.12.1\mingw_64\bin"
set "MINGW_BIN=E:\Qt\Tools\mingw1510_64\bin"
set "PATH=%QT_BIN%;%MINGW_BIN%;%PATH%"
start "BioSec-LAN" "%~dp0build-mingw\BioSec-LAN.exe"
endlocal
