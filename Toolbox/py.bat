@echo off
chcp 65001 >nul
setlocal
rem ============================================================
rem  Toolbox 公共入口：用内置 Python 3.12 跑仓库里的任何脚本
rem  用法（在仓库根目录）：
rem      Toolbox\py.bat CutTheRope\tools\build_high.py
rem      Toolbox\py.bat -c "import numpy, PIL; print('ok')"
rem      Toolbox\py.bat -m pip list
rem ============================================================
set "TB=%~dp0"
set "ARCH=win64"
if /I "%PROCESSOR_ARCHITECTURE%"=="x86" if not defined PROCESSOR_ARCHITEW6432 set "ARCH=win32"
set "PY=%TB%env\%ARCH%\python\python.exe"

if not exist "%PY%" (
  echo   [!] 找不到内置环境：%PY%
  if /I "%ARCH%"=="win32" echo       Toolbox 只带 64 位运行时（Python 3.12 已不支持 32 位系统 / Win7）。
  echo       请确认 Toolbox\env\%ARCH% 目录完整（不要单独挪动 env）。
  echo       新克隆的仓库先跑一次：py -3 Toolbox\bootstrap.py
  exit /b 1
)

set "PYTHONIOENCODING=utf-8"
if not exist "%TB%env\browsers" mkdir "%TB%env\browsers"
set "PLAYWRIGHT_BROWSERS_PATH=%TB%env\browsers"
"%PY%" %*
