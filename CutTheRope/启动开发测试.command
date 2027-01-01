#!/bin/sh
# 割绳子站点：开发测试服务器启动（macOS）
cd "$(dirname "$0")/assets_site" || exit 1

case "$(uname -m)" in
  arm64) ARCH="mac-arm64" ;;
  *) ARCH="mac-x64" ;;
esac

# 优先使用 Toolbox 内置开发环境，其次全局 SiteRuntime，最后系统 Python 3
# 脚本位于 CutTheRope/，cd 到 assets_site 后仓库根目录在上两级
BUNDLED="../../Toolbox/env/$ARCH/python/bin/python3"
if [ ! -x "$BUNDLED" ]; then
  BUNDLED="../../SiteRuntime/mac-x64/python/bin/python3.12"
fi

if [ -x "$BUNDLED" ]; then
  echo "  使用内置 Python 启动 - $ARCH"
  PYTHONIOENCODING=utf-8 "$BUNDLED" server.py --dev "$@"
else
  echo "  没有找到内置 Python，尝试系统 Python 3 ..."
  PY=""
  for c in python3.12 python3.11 python3.10 python3.9 python3.8 python3; do
    if command -v "$c" >/dev/null 2>&1; then
      PY="$c"
      break
    fi
  done
  if [ -z "$PY" ]; then
    echo ""
    echo "  [!] 没有可用的 Python 3。请先运行 ./install_dev_env.command 或 brew install python"
    echo ""
    printf "  按回车退出…"
    read -r _
    exit 1
  fi
  echo "  使用 $PY 启动…"
  "$PY" server.py --dev "$@"
fi

rc=$?
if [ $rc -ne 0 ]; then
  echo ""
  echo "  [!] 开发测试服务器启动失败，请把上面的报错信息复制出来。"
  echo ""
  printf "  按回车退出…"
  read -r _
  exit $rc
fi
