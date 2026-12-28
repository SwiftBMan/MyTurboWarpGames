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
REPO = os.path.dirname(ROOT)                                          # 仓库根
DIST = os.path.join(ROOT, "dist")
SITE = "CutTheRope-Site"

# 站点包内的目录布局（解压后）：
#   CutTheRope-Site/
#     assets_site/  course/  build/   （来自 CutTheRope/）
#     SiteRuntime/                     （来自仓库根，全局共用）
# 启动脚本在 assets_site/ 内，引用 ../SiteRuntime/
DIRS = [
    "assets_site",   # 站点本体（server.py、启动脚本、index.html）
    "course",
    "build/high",
    "build/medium",
    "build/low",
]
# 来自仓库根的目录（全局共用运行时）
ROOT_DIRS = [
    ("SiteRuntime", "SiteRuntime"),
]

# 排除的中间产物/大目录（不进站点包）
EXCLUDE_DIR_NAMES = {"__pycache__", "shots", "images"}


def add_dir(z, src, arc_prefix):
    """把 src 目录下所有文件打进 zip，arc_prefix 为 zip 内顶层目录名。"""
    n = 0
    for base, dirs, files in os.walk(src):
        dirs[:] = [d for d in dirs if d not in EXCLUDE_DIR_NAMES]
        for f in files:
            full = os.path.join(base, f)
            rel_in_dir = os.path.relpath(full, src).replace(os.sep, "/")
            arc = f"{arc_prefix}/{rel_in_dir}"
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
            # zip 内：CutTheRope-Site/assets_site、CutTheRope-Site/course ...
            n = add_dir(z, src, f"{SITE}/{d}")
            total += n
            print(f"  + {d}  ({n} 个文件)")
        for root_rel, arc_name in ROOT_DIRS:
            src = os.path.join(REPO, root_rel.replace("/", os.sep))
            if not os.path.isdir(src):
                print(f"[!] 缺全局目录，跳过: {root_rel}")
                continue
            # zip 内：CutTheRope-Site/SiteRuntime/...
            n = add_dir(z, src, f"{SITE}/{arc_name}")
            total += n
            print(f"  + {root_rel}（全局）  ({n} 个文件)")

    size_mb = os.path.getsize(out) / 1024 / 1024
    print(f"\n[OK] 站点包完成: {out}")
    print(f"     共 {total} 个文件，{size_mb:.1f} MB")
    print(f"     解压后进入 {SITE}/assets_site/，双击「一键启动-Windows.bat」或「一键启动-macOS.command」")


if __name__ == "__main__":
    main()
