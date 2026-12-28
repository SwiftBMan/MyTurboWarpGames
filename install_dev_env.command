#!/bin/sh
# ============================================================
#  开发环境一键安装（macOS，Apple Silicon 与 Intel 通用）
#  开发者第一次拿到仓库，在仓库根目录双击或运行本脚本即可。
#
#  做两件事（都幂等，装过会自动跳过）：
#    1) Toolbox 内置 Python 3.12 环境（含 numpy/Pillow/playwright/chromium）
#    2) 逆向工具集 zip（走 Git LFS 拉取，解压产物不入库）
#
#  用法（终端 / 双击均可）：
#      ./install_dev_env.command
#      ./install_dev_env.command --skip-lfs      只装 Toolbox
#      ./install_dev_env.command --skip-toolbox  只拉工具
# ============================================================
HERE="$(cd "$(dirname "$0")" && pwd)"
cd "$HERE"

SKIP_TOOLBOX=0
SKIP_LFS=0
for a in "$@"; do
  case "$a" in
    --skip-lfs) SKIP_LFS=1 ;;
    --skip-toolbox) SKIP_TOOLBOX=1 ;;
  esac
done

detect_rt() {
  if [ "$(uname -m)" = "arm64" ]; then echo "mac-arm64"; else echo "mac-x64"; fi
}
RT="$(detect_rt)"

echo "============================================================"
echo "  开发环境一键安装  $(date '+%Y-%m-%d %H:%M')"
echo "  仓库根目录: $HERE"
echo "  检测到平台: $RT"
echo "============================================================"
echo

# ---------- 1) Toolbox 环境 ----------
if [ "$SKIP_TOOLBOX" = "1" ]; then
  echo "[跳过] Toolbox 环境（--skip-toolbox）"
else
  TB_PY="$HERE/Toolbox/env/$RT/python/bin/python3"
  if [ -x "$TB_PY" ]; then
    echo "[OK] Toolbox 内置 Python 已存在，跳过重建："
    echo "     $TB_PY"
    "$TB_PY" "$HERE/Toolbox/env_check.py"
  else
    echo "[1/2] 首次安装 Toolbox 环境，用系统 python3 跑 bootstrap.py ..."
    if ! command -v python3 >/dev/null 2>&1; then
      echo "     [!] 没找到系统 python3。请先装 Python 3.8+："
      echo "     [!]   brew install python  或  https://www.python.org/downloads/"
      echo "     [!] 只需要系统 Python 当引导，之后一律用 Toolbox 内置解释器。"
      exit 1
    fi
    python3 "$HERE/Toolbox/bootstrap.py"
    if [ $? -ne 0 ]; then
      echo "     [!] Toolbox bootstrap 失败，看上面日志定位。"
      exit 1
    fi
  fi
fi
echo

# ---------- 2) 逆向工具集（git-lfs） ----------
if [ "$SKIP_LFS" = "1" ]; then
  echo "[跳过] 逆向工具集（--skip-lfs）"
else
  if ! command -v git >/dev/null 2>&1; then
    echo "[2/2] [!] 没找到 git。请先装 Xcode 命令行工具：xcode-select --install"
    exit 1
  fi
  if ! git lfs version >/dev/null 2>&1; then
    echo "[2/2] [!] 没装 git-lfs。请装：brew install git-lfs  然后  git lfs install"
    exit 1
  fi
  git lfs install >/dev/null 2>&1
  echo "[2/2] 拉取逆向工具集 zip（LFS，首次约 1.5GB，之后很快）..."
  if ! git lfs pull; then
    echo "     [!] git lfs pull 失败。若卡在网络，配置代理后重试："
    echo "     git -c http.proxy=http://127.0.0.1:7897 -c https.proxy=http://127.0.0.1:7897 lfs pull"
    exit 1
  fi
  echo "     已拉取。需要时按需解压："
  echo "     unzip ReverseEngineeringTools/AssetRipper-2.1.0-mac-arm64.zip -d ReverseEngineeringTools/"
fi
echo

echo "============================================================"
echo "  全部就绪。常用命令："
echo "    ./Toolbox/py.command CutTheRope/tools/build_high.py"
echo "    ./Toolbox/py.command Toolbox/env_check.py"
echo "============================================================"
