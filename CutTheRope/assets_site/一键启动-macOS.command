#!/bin/sh
# 割绳子素材站：双击启动（macOS），优先使用包里自带的 Python 3.8
cd "$(dirname "$0")" || exit 1
HERE="$(pwd)"

ARCH="$(uname -m)"
if [ "$ARCH" = "arm64" ]; then RT="mac-arm64"; else RT="mac-x64"; fi
# 直接调实体可执行 python3.12（避免依赖 tar 解压丢失的 python3 软链）
BUNDLED="$HERE/runtime/$RT/python/bin/python3.12"

if [ -x "$BUNDLED" ]; then
  xattr -dr com.apple.quarantine "$HERE/runtime/$RT" 2>/dev/null
  echo "  使用内置 Python 3.12 启动 - $RT"
  exec "$BUNDLED" server.py "$@"
fi

echo "  包里没有 $ARCH 架构的内置环境，尝试系统 Python ..."
PY=""
for c in python3.8 python3.9 python3.10 python3.11 python3.12 python3; do
  if command -v "$c" >/dev/null 2>&1; then
    if "$c" -c 'import sys;sys.exit(0 if sys.version_info>=(3,8) else 1)' >/dev/null 2>&1; then
      PY="$c"; break
    fi
  fi
done

if [ -z "$PY" ]; then
  echo ""
  echo "  [!] 没有可用的 Python 3.8+。"
  echo "      把 runtime/mac-$ARCH 放回包里，或执行：brew install python@3.8"
  echo ""
  printf "  按回车退出…"
  read -r _
  exit 1
fi

echo "  使用 $PY 启动…"
exec "$PY" server.py "$@"
