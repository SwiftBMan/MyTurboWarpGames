#!/bin/sh
# ============================================================
#  Toolbox 公共入口：用内置 Python 3.12 跑仓库里的任何脚本
#  用法（在仓库根目录）：
#      ./Toolbox/py.command CutTheRope/tools/build_high.py
#      ./Toolbox/py.command -c "import numpy, PIL; print('ok')"
#      ./Toolbox/py.command -m pip list
# ============================================================
HERE="$(cd "$(dirname "$0")" && pwd)"
ARCH="$(uname -m)"
if [ "$ARCH" = "arm64" ]; then RT="mac-arm64"; else RT="mac-x64"; fi
PY="$HERE/env/$RT/python/bin/python3"

if [ ! -x "$PY" ]; then
  echo "  [!] 找不到内置环境：$PY"
  echo "      请确认 Toolbox/env/$RT 目录完整（不要单独挪动 env）。"
  echo "      新克隆的仓库先跑一次：python3 Toolbox/bootstrap.py"
  exit 1
fi

xattr -dr com.apple.quarantine "$HERE/env/$RT" 2>/dev/null
export PYTHONIOENCODING=utf-8
mkdir -p "$HERE/env/browsers"
export PLAYWRIGHT_BROWSERS_PATH="$HERE/env/browsers"
exec "$PY" "$@"
