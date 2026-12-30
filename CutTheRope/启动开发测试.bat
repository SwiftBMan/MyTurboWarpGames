@echo off
chcp 65001 >nul
setlocal
title CTR Dev Test Server
cd /d "%~dp0assets_site"

set "ARCH=win32"
if /I "%PROCESSOR_ARCHITECTURE%"=="AMD64" set "ARCH=win64"
if /I "%PROCESSOR_ARCHITEW6432%"=="AMD64" set "ARCH=win64"

set "PYEXE=%~dp0..\Toolbox\env\%ARCH%\python\python.exe"
if exist "%PYEXE%" goto run_bundled

set "PYEXE=%~dp0..\SiteRuntime\%ARCH%\python.exe"
if exist "%PYEXE%" goto run_bundled

py -3 server.py --dev %*
goto finish

:run_bundled
set PYTHONIOENCODING=utf-8
"%PYEXE%" server.py --dev %*

:finish
if errorlevel 1 (
  echo.
  echo Dev server failed. Copy the error message above.
  pause
)
endlocal
