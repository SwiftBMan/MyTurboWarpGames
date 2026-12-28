#  Toolbox 环境引导（Windows 10/11，无需预装 Python）
#  只用系统自带 PowerShell + tar 完成"下载 + 解压内置 Python"，
#  然后立刻用这个新 Python 跑 bootstrap.py 装依赖和 chromium。
#
#  用法（在仓库根目录，PowerShell）：
#      Toolbox\bootstrap_win.ps1
#      Toolbox\bootstrap_win.ps1 -NoBrowser
#  环境变量可覆盖下载源：
#      PBS_MIRROR   python-build-standalone release 目录
param(
  [switch]$NoBrowser
)

$ErrorActionPreference = 'Stop'
$HERE = Split-Path -Parent $MyInvocation.MyCommand.Path
$ENV_ROOT = Join-Path $HERE 'env'
$PLAT = 'win64'
$TARGET = 'x86_64-pc-windows-msvc'
$PBS_TAG = '20261215'
$PBS_VER = '3.12.16'
$PBS_BASE = $env:PBS_MIRROR
if (-not $PBS_BASE) { $PBS_BASE = "https://github.com/astral-sh/python-build-standalone/releases/download/$PBS_TAG" }

Write-Host "============================================================"
Write-Host "  Toolbox 引导（Windows）  $(Get-Date -Format 'yyyy-MM-dd HH:mm')"
Write-Host "  目标: $ENV_ROOT\$PLAT"
Write-Host "============================================================"

$pyDir = Join-Path $ENV_ROOT "$PLAT\python"
$pyExe = Join-Path $pyDir 'python.exe'

if (Test-Path $pyExe) {
  Write-Host "[跳过] 内置 Python 已存在：$pyExe"
} else {
  $name = "cpython-$PBS_VER+$PBS_TAG-$TARGET-install_only_stripped.tar.gz"
  $url = "$PBS_BASE/$name"
  $tmp = Join-Path $env:TEMP "toolbox-pbs-$PID.tar.gz"
  Write-Host "[1/2] 下载 $name"
  Write-Host "      $url"
  Invoke-WebRequest -Uri $url -OutFile $tmp -UseBasicParsing -TimeoutSec 300
  Write-Host ("      下载完成 {0:N1} MB" -f ((Get-Item $tmp).Length/1MB))

  New-Item -ItemType Directory -Force -Path (Join-Path $ENV_ROOT $PLAT) | Out-Null
  Write-Host "[2/2] 解压到 $ENV_ROOT\$PLAT"
  tar -xzf $tmp -C (Join-Path $ENV_ROOT $PLAT)
  Remove-Item $tmp -Force

  if (-not (Test-Path $pyExe)) { Write-Error "解压后找不到 $pyExe"; exit 1 }
  & $pyExe -V
  Write-Host "      内置 Python 就绪"
}

Write-Host ""
Write-Host "===== 用内置 Python 装依赖 + chromium ====="
$bsArgs = @(Join-Path $HERE 'bootstrap.py')
if ($NoBrowser) { $bsArgs += '--no-browser' }
& $pyExe @bsArgs
exit $LASTEXITCODE
