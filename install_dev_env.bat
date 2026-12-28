@echo off
chcp 65001 >nul
setlocal EnableExtensions EnableDelayedExpansion
rem ============================================================
rem  开发环境一键安装（Windows 10/11 64 位）
rem  开发者第一次拿到仓库，在仓库根目录双击或运行本脚本即可。
rem
rem  做两件事（都幂等，装过会自动跳过）：
rem    1) Toolbox 内置 Python 3.12 环境（含 numpy/Pillow/playwright/chromium）
rem    2) 逆向工具集 zip（走 Git LFS 拉取，解压产物不入库）
rem
rem  用法（cmd / 双击均可）：
rem      install_dev_env.bat
rem      install_dev_env.bat --skip-lfs     只装 Toolbox，不拉工具
rem      install_dev_env.bat --skip-toolbox 只拉工具，不碰 Toolbox
rem ============================================================
cd /d "%~dp0"
set "ROOT=%CD%"
set "SKIP_TOOLBOX=0"
set "SKIP_LFS=0"

:parse
if "%~1"=="" goto parsed
if /i "%~1"=="--skip-lfs" set "SKIP_LFS=1"
if /i "%~1"=="--skip-toolbox" set "SKIP_TOOLBOX=1"
shift
goto parse
:parsed

echo ============================================================
echo   开发环境一键安装  [%DATE% %TIME%]
echo   仓库根目录: %ROOT%
echo ============================================================
echo.

rem ---------- 1) Toolbox 环境 ----------
if "%SKIP_TOOLBOX%"=="1" (
  echo [跳过] Toolbox 环境（--skip-toolbox）
  goto lfs_step
)
set "TB_PY=%ROOT%\Toolbox\env\win64\python\python.exe"
if exist "%TB_PY%" (
  echo [OK] Toolbox 内置 Python 已存在，跳过重建：
  echo      %TB_PY%
  "%TB_PY%" "%ROOT%\Toolbox\env_check.py"
  goto lfs_step
)

echo [1/2] 首次安装 Toolbox 环境，用系统 Python 跑 bootstrap.py ...
where py >nul 2>nul
if errorlevel 1 (
  echo      [!] 没找到系统 Python 脚本启动器 py。
  echo      [!] 请先装 Python 3.8+（https://www.python.org/downloads/），
  echo      [!] 安装时勾选 "Add python.exe to PATH"，再重跑本脚本。
  echo      [!] 只需系统 Python 当引导，之后一律用 Toolbox 内置解释器。
  goto fail
)
py -3 "%ROOT%\Toolbox\bootstrap.py"
if errorlevel 1 (
  echo      [!] Toolbox bootstrap 失败，看上面日志定位。
  goto fail
)
echo.

:lfs_step
rem ---------- 2) 逆向工具集（git-lfs） ----------
if "%SKIP_LFS%"=="1" (
  echo [跳过] 逆向工具集（--skip-lfs）
  goto done
)
where git >nul 2>nul
if errorlevel 1 (
  echo [2/2] [!] 没找到 git。请先装 Git for Windows（https://git-scm.com/download/win）再重跑。
  goto fail
)
git lfs version >nul 2>nul
if errorlevel 1 (
  echo [2/2] [!] 没装 git-lfs。请到 https://git-lfs.com 安装，或运行 "git lfs install" 后重跑。
  goto fail
)
git lfs install >nul 2>nul
echo [2/2] 拉取逆向工具集 zip（LFS，首次约 1.5GB，之后很快）...
git lfs pull
if errorlevel 1 (
  echo      [!] git lfs pull 失败。若卡在网络，配代理后重试：
  echo      git -c http.proxy=http://127.0.0.1:7897 -c https.proxy=http://127.0.0.1:7897 lfs pull
  goto fail
)
echo      已拉取。需要时按需解压，例如：
echo      Expand-Archive ReverseEngineeringTools\AssetRipper-2.1.0-mac-arm64.zip -DestinationPath ReverseEngineeringTools\
echo.

:done
echo ============================================================
echo   全部就绪。常用命令：
echo     Toolbox\py.bat CutTheRope\tools\build_high.py
echo     Toolbox\py.bat Toolbox\env_check.py
echo ============================================================
exit /b 0

:fail
echo.
echo ============================================================
echo   安装未完成，请按上面提示处理后重跑本脚本。
echo ============================================================
exit /b 1
