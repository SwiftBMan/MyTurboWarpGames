# -*- coding: utf-8 -*-
"""Toolbox 环境自检：确认内置解释器、依赖、各项目脚本都能用。

用内置解释器运行：
    Toolbox\\py.bat Toolbox\\env_check.py
    ./Toolbox/py.command Toolbox/env_check.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
WANT = (3, 12)
OK = "  [OK]  "
BAD = "  [!!]  "


def line(tag, msg):
    print(tag + msg)


def main():
    print("=" * 60)
    print("  Toolbox 环境自检")
    print("=" * 60)
    line(OK, "Python %s" % sys.version.split()[0])
    line(OK, "解释器 %s" % sys.executable)
    line(OK, "prefix  %s" % sys.prefix)
    if "Toolbox" not in sys.prefix:
        line(BAD, "当前用的不是内置环境！请通过 Toolbox/py.bat 或 py.command 启动")
    if sys.version_info[:2] != WANT:
        line(BAD, "版本不是 %d.%d（env 可能没换全，脚本兼容性未验证）" % WANT)

    print("-" * 60)
    from importlib import metadata
    for mod, dist in (("numpy", "numpy"), ("PIL", "pillow"), ("playwright", "playwright")):
        try:
            __import__(mod)
            line(OK, "%-10s %s" % (mod, metadata.version(dist)))
        except Exception as e:
            line(BAD, "%-10s 缺失：%s" % (mod, str(e)[:80]))

    print("-" * 60)
    projects = [
        ("CutTheRope", os.path.join(REPO, "CutTheRope", "tools"),
         ["ctr_assets", "scratch_builder", "build_high"]),
        ("Monument Valley", os.path.join(REPO, "Monument Valley", "tools"),
         ["mvgeo", "mvpaths"]),
    ]
    for name, tdir, mods in projects:
        if not os.path.isdir(tdir):
            line(BAD, "%s 工具目录不存在：%s" % (name, tdir))
            continue
        sys.path.insert(0, tdir)
        for m in mods:
            try:
                __import__(m)
                line(OK, "%s / %s 可导入" % (name, m))
            except Exception as e:
                line(BAD, "%s / %s 导入失败：%s" % (name, m, str(e)[:90]))
        sys.path.remove(tdir)
        n = len([f for f in os.listdir(tdir) if f.endswith(".py")])
        line(OK, "%s 脚本 %d 个" % (name, n))

    print("-" * 60)
    try:
        from playwright.sync_api import sync_playwright
        with sync_playwright() as p:
            path = p.chromium.executable_path
        if os.path.exists(path):
            line(OK, "playwright 浏览器已就绪")
        else:
            line(BAD, "playwright 浏览器未下载（联网后执行：Toolbox/py.bat -m playwright install chromium）")
    except Exception as e:
        line(BAD, "playwright 不可用：%s" % str(e)[:90])
    print("=" * 60)


if __name__ == "__main__":
    main()
