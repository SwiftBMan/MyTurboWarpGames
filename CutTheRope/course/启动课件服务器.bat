@echo off
chcp 65001 >nul
title CutTheRope Course Server (Python 3.8.10)
cd /d "%~dp0"
set PORT=8000

set "PYCMD="
py -3.8 -c "import sys" >nul 2>&1
if %errorlevel%==0 set "PYCMD=py -3.8"

if not defined PYCMD if exist "%LOCALAPPDATA%\Programs\Python\Python38\python.exe" set "PYCMD=%LOCALAPPDATA%\Programs\Python\Python38\python.exe"
if not defined PYCMD if exist "C:\Python38\python.exe" set "PYCMD=C:\Python38\python.exe"

if not defined PYCMD (
  python -c "import sys" >nul 2>&1
  if %errorlevel%==0 set "PYCMD=python"
)

if not defined PYCMD (
  echo.
  echo [ERROR] Python was not found.
  echo Please install Python 3.8.10 from:
  echo https://www.python.org/downloads/release/python-3810/
  echo Remember to tick "Add Python 3.8 to PATH".
  echo.
  pause
  exit /b 1
)

echo ============================================================
echo  CutTheRope Course - Local Server
echo  Python command : %PYCMD%
echo  Course folder  : %CD%
echo  Course URL     : http://127.0.0.1:%PORT%/
echo  Keep the new server window open during class.
echo  Close the server window or press Ctrl+C to stop.
echo ============================================================
echo.

start "CTR Course Server - do not close" cmd /k "%PYCMD% -m http.server %PORT% --bind 127.0.0.1"

timeout /t 2 /nobreak >nul
start "" "http://127.0.0.1:%PORT%/"

exit /b 0
