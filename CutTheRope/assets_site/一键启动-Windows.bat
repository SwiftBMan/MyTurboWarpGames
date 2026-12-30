@echo off
chcp 65001 >nul
title 割绳子素材站
cd /d "%~dp0"

rem ---- 优先用全局内置的免安装 Python（Win7: 3.8.10 embeddable）----
set "ARCH=win32"
if /I "%PROCESSOR_ARCHITECTURE%"=="AMD64" set "ARCH=win64"
if /I "%PROCESSOR_ARCHITEW6432%"=="AMD64" set "ARCH=win64"
set "BUNDLED=%~dp0..\SiteRuntime\%ARCH%\python.exe"

if exist "%BUNDLED%" (
  echo   使用分发包内置 Python 启动（%ARCH%）…
  set PYTHONIOENCODING=utf-8
  "%BUNDLED%" server.py %*
  goto :end
)

rem ---- 源码开发目录：优先使用仓库 Toolbox 的 Python ----
set "DEV_TOOLBOX=%~dp0..\..\Toolbox\env\%ARCH%\python\python.exe"
if exist "%DEV_TOOLBOX%" (
  echo   使用开发仓库 Toolbox Python 启动（%ARCH%）…
  set PYTHONIOENCODING=utf-8
  "%DEV_TOOLBOX%" server.py %*
  goto :end
)

rem ---- 源码开发目录也可使用仓库根的共享 SiteRuntime ----
set "DEV_SITE=%~dp0..\..\SiteRuntime\%ARCH%\python.exe"
if exist "%DEV_SITE%" (
  echo   使用仓库共享 SiteRuntime Python 启动（%ARCH%）…
  set PYTHONIOENCODING=utf-8
  "%DEV_SITE%" server.py %*
  goto :end
)

rem ---- 没有内置环境时，退回系统已装的 Python ----
set "PY="
for %%P in (py python python3) do (
  if not defined PY %%P -c "import sys;sys.exit(0 if sys.version_info>=(3,8) else 1)" >nul 2>nul && set "PY=%%P"
)
if not defined PY (
  echo.
  echo   [!] 没找到内置 Python，也没找到系统 Python 3.8+。
  echo       正常情况下 runtime\win64\python.exe 应该在包里，
  echo       如果缺失，请把整个 assets_site 文件夹一起拷贝。
  echo.
  pause
  exit /b 1
)
echo   使用系统 %PY% 启动…
set PYTHONIOENCODING=utf-8
%PY% server.py %*

:end
if errorlevel 1 (
  echo.
  echo   启动失败，请把上面的报错截图发给我。
  pause
)
