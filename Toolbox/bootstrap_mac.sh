#!/bin/sh
#  Toolbox 环境引导（macOS，无需预装 Python 之外的工具）
#  macOS 自带 python3（系统版）、curl、tar，本脚本用它们下载并解压
#  python-build-standalone，再用新 Python 跑 bootstrap.py 装依赖与 chromium。
#
#  用法（在仓库根目录）：
#      ./Toolbox/bootstrap_mac.sh
#      ./Toolbox/bootstrap_mac.sh --no-browser
HERE="$(cd "$(dirname "$0")" && pwd)"
ENV_ROOT="$HERE/env"
PBS_TAG="20261215"
PBS_VER="3.12.16"
PBS_BASE="${PBS_MIRROR:-https://github.com/astral-sh/python-build-standalone/releases/download/$PBS_TAG}"

ARCH="$(uname -m)"
if [ "$ARCH" = "arm64" ]; then
  PLAT="mac-arm64"; TARGET="aarch64-apple-darwin"
else
  PLAT="mac-x64"; TARGET="x86_64-apple-darwin"
fi

echo "============================================================"
echo "  Toolbox 引导（macOS）  $(date '+%Y-%m-%d %H:%M')"
echo "  目标: $ENV_ROOT/$PLAT"
echo "============================================================"

PY_DIR="$ENV_ROOT/$PLAT/python"
if [ "$PLAT" = "mac-arm64" ] || [ "$PLAT" = "mac-x64" ]; then
  PY_EXE="$PY_DIR/bin/python3"
fi

if [ -x "$PY_EXE" ]; then
  echo "[跳过] 内置 Python 已存在：$PY_EXE"
else
  name="cpython-$PBS_VER+$PBS_TAG-$TARGET-install_only_stripped.tar.gz"
  url="$PBS_BASE/$name"
  tmp="$(mktemp -t toolbox-pbs).tar.gz"
  echo "[1/2] 下载 $name"
  echo "      $url"
  curl -L --fail -o "$tmp" "$url" || { echo "下载失败"; exit 1; }
  echo "      下载完成 $(du -h "$tmp" | cut -f1)"

  mkdir -p "$ENV_ROOT/$PLAT"
  echo "[2/2] 解压到 $ENV_ROOT/$PLAT"
  tar -xzf "$tmp" -C "$ENV_ROOT/$PLAT"
  rm -f "$tmp"
  xattr -dr com.apple.quarantine "$PY_DIR" 2>/dev/null

  if [ ! -x "$PY_EXE" ]; then echo "解压后找不到 $PY_EXE"; exit 1; fi
  "$PY_EXE" -V
  echo "      内置 Python 就绪"
fi

echo ""
echo "===== 用内置 Python 装依赖 + chromium ====="
exec "$PY_EXE" "$HERE/bootstrap.py" "$@"
