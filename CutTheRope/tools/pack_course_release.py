# -*- coding: utf-8 -*-
"""把课程资源打包成分发包 zip（输出到 CutTheRope/dist/，不入库）。

打包内容（与 git 跟踪的课程文件一致）：
  - course/ 全部课件 HTML + lesson.css + 海报 PNG + 安装脚本
  - build/high/ + build/medium/ + build/low/ 的最终 sb3

用法（在仓库根目录）：
    Toolbox\\py.bat CutTheRope\\tools\\pack_course_release.py
    Toolbox\\py.bat CutTheRope\\tools\\pack_course_release.py --version 1.1

产物：CutTheRope/dist/CutTheRope-course-<version>.zip
dist/ 已在 .gitignore 中，zip 产物不会提交，可随时重跑本脚本重新打包。
"""
import argparse
import os
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DIST = os.path.join(ROOT, "dist")

# (源相对路径, zip 内相对路径)
COURSE_FILES = [
    "course/index.html",
    "course/high_1_2.html",
    "course/l1.html", "course/l2.html", "course/l3.html",
    "course/l4.html", "course/l5.html", "course/l6.html",
    "course/l7.html", "course/l8.html", "course/l9.html",
    "course/l10.html", "course/l11.html", "course/l12.html",
    "course/download.html",
    "course/ad_poster.html",
    "course/lesson.css",
    "course/割绳子游戏创作课_招生海报.png",
    "course/启动课件服务器.bat",
]

SB3_GLOBS = [
    ("build/high/ctr_high.sb3", "sb3/ctr_high.sb3"),
    ("build/medium/ctr_medium.sb3", "sb3/ctr_medium.sb3"),
    ("build/low/ctr_low.sb3", "sb3/ctr_low.sb3"),
]
# course 与 levels 下的分课 sb3（按文件名前缀批量收）
SB3_DIRS = [
    ("build/high/course", "sb3/course"),
    ("build/high/levels", "sb3/levels"),
]


def collect_sb3():
    items = list(SB3_GLOBS)
    for src_dir, dst_prefix in SB3_DIRS:
        full = os.path.join(ROOT, src_dir)
        if not os.path.isdir(full):
            continue
        for n in sorted(os.listdir(full)):
            if n.endswith(".sb3"):
                items.append((os.path.join(src_dir, n), os.path.join(dst_prefix, n)))
    return items


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", default="1.0")
    args = ap.parse_args()

    os.makedirs(DIST, exist_ok=True)
    out = os.path.join(DIST, f"CutTheRope-course-{args.version}.zip")

    added, missing = 0, []
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED, compresslevel=6) as z:
        for rel in COURSE_FILES:
            src = os.path.join(ROOT, rel)
            if os.path.isfile(src):
                z.write(src, os.path.join("course", os.path.basename(rel)))
                added += 1
            else:
                missing.append(rel)
        for src_rel, dst_rel in collect_sb3():
            src = os.path.join(ROOT, src_rel)
            if os.path.isfile(src):
                z.write(src, dst_rel)
                added += 1
            else:
                missing.append(src_rel)

    size_mb = os.path.getsize(out) / 1024 / 1024
    print(f"[OK] 打包完成: {out}")
    print(f"     纳入 {added} 个文件，共 {size_mb:.1f} MB")
    if missing:
        print(f"[!] {len(missing)} 个源文件缺失（已跳过）：")
        for m in missing:
            print("     -", m)


if __name__ == "__main__":
    main()
