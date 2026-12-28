# -*- coding: utf-8 -*-
"""把「课程 + 素材 + 内置 Python 运行时」合并打成一个可分发站点 zip。

产物 = 解压即用的完整站点目录（站点名 CutTheRope-Site/），里面：
  - assets_site/   站点本体（server.py、启动脚本、index.html）+ runtime/（Win7/mac 免安装 Python）
  - course/        全部课件 HTML + 海报 + 安装脚本
  - build/high|medium|low  最终 sb3
server.py 按 CutTheRope/ 原始相对路径直接访问 /course/ /build/high/，故整目录打包。

用法（仓库根目录）：
    Toolbox\\py.bat CutTheRope\\tools\\pack_course_release.py
    Toolbox\\py.bat CutTheRope\\tools\\pack_course_release.py --version 1.1

产物：CutTheRope/dist/CutTheRope-Site-<version>.zip   （dist/ 已在 .gitignore，不入库）
"""
import argparse
import os
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # CutTheRope/
DIST = os.path.join(ROOT, "dist")
SITE = "CutTheRope-Site"

# 需要整目录打进去的部分（相对 CutTheRope/）
DIRS = [
    "assets_site",   # 含 runtime/（win64/win32/mac-arm64/mac-x64 免安装 Python）
    "course",
    "build/high",
    "build/medium",
    "build/low",
]

# 排除的中间产物/大目录（不进站点包）
EXCLUDE_DIR_NAMES = {"__pycache__", "shots", "images"}
EXCLUDE_DIR_PARTS = {"assets_site/runtime/mac-x64"}  # 体积考虑可裁剪，这里默认保留


def add_dir(z, src_rel, zip_prefix):
    src = os.path.join(ROOT, src_rel.replace("/", os.sep))
    n = 0
    for base, dirs, files in os.walk(src):
        # 原地裁剪排除目录
        dirs[:] = [d for d in dirs if d not in EXCLUDE_DIR_NAMES]
        for f in files:
            full = os.path.join(base, f)
            rel_in_dir = os.path.relpath(full, src).replace(os.sep, "/")
            arc = f"{zip_prefix}/{src_rel}/{rel_in_dir}"
            z.write(full, arc)
            n += 1
    return n


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", default="1.0")
    args = ap.parse_args()

    os.makedirs(DIST, exist_ok=True)
    out = os.path.join(DIST, f"CutTheRope-Site-{args.version}.zip")

    total = 0
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED, compresslevel=6) as z:
        for d in DIRS:
            src = os.path.join(ROOT, d.replace("/", os.sep))
            if not os.path.isdir(src):
                print(f"[!] 缺目录，跳过: {d}")
                continue
            n = add_dir(z, d, SITE)
            total += n
            print(f"  + {d}  ({n} 个文件)")

    size_mb = os.path.getsize(out) / 1024 / 1024
    print(f"\n[OK] 站点包完成: {out}")
    print(f"     共 {total} 个文件，{size_mb:.1f} MB")
    print(f"     解压后进入 {SITE}/assets_site/，双击「一键启动-Windows.bat」或「一键启动-macOS.command」")


if __name__ == "__main__":
    main()
