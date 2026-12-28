# -*- coding: utf-8 -*-
"""把「课程 + 素材 + 内置 Python 运行时」合并打成可分发站点包（zip 和/或 rar）。

产物 = 解压即用的完整站点目录（站点名 CutTheRope-Site/），里面：
  - assets_site/   站点本体（server.py、启动脚本、index.html）
  - course/        全部课件 HTML + 海报 + 安装脚本
  - build/high|medium|low  最终 sb3
  - SiteRuntime/   全局共享免安装 Python（按平台拆 win64+win32 或 mac-x64）

用法（仓库根目录）：
    Toolbox\\py.bat CutTheRope\\tools\\pack_course_release.py                 # 默认：zip 全包
    Toolbox\\py.bat CutTheRope\\tools\\pack_course_release.py --format zip --platform win
    Toolbox\\py.bat CutTheRope\\tools\\pack_course_release.py --format rar --platform mac
    Toolbox\\py.bat CutTheRope\\tools\\pack_course_release.py --format all --platform all
    Toolbox\\py.bat CutTheRope\\tools\\pack_course_release.py --version 1.1

产物：CutTheRope/dist/CutTheRope-Site[-<platform>]-<version>.<ext>
  （dist/ 已在 .gitignore，不入库；rar 由系统内 Rar.exe 打，缺了会提示）
"""
import argparse
import os
import shutil
import subprocess
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # CutTheRope/
REPO = os.path.dirname(ROOT)                                       # 仓库根
DIST = os.path.join(ROOT, "dist")
SITE = "CutTheRope-Site"

# 站点包内的目录布局（解压后）：
#   CutTheRope-Site/
#     assets_site/  course/  build/   （来自 CutTheRope/）
#     SiteRuntime/                     （来自仓库根，按平台挑子目录）
# 启动脚本在 assets_site/ 内，引用 ../SiteRuntime/
DIRS = [
    "assets_site",   # 站点本体（server.py、启动脚本、index.html）
    "course",
    "build/high",
    "build/medium",
    "build/low",
]

# 各平台要包含的 SiteRuntime 子目录（全局 SiteRuntime 下）
PLATFORM_RUNTIME = {
    "win": ("win64", "win32"),
    "mac": ("mac-x64",),
}

# 排除的中间产物/大目录（不进站点包）
EXCLUDE_DIR_NAMES = {"__pycache__", "shots", "images", "data", "runtime"}

# Rar.exe 候选路径（系统自带工具，不进 git；缺了提示官网下载）
RAR_CANDIDATES = [
    os.path.join(REPO, "Toolbox", "bin", "winrar", "Rar.exe"),
    r"C:\Program Files\WinRAR\Rar.exe",
    r"C:\Program Files (x86)\WinRAR\Rar.exe",
]


def find_rar():
    for p in RAR_CANDIDATES:
        if os.path.isfile(p):
            return p
    return shutil.which("rar")


def copy_tree_filtered(src, dst):
    """拷贝目录，跳过 EXCLUDE_DIR_NAMES，返回文件数。"""
    n = 0
    for base, dirs, files in os.walk(src):
        dirs[:] = [d for d in dirs if d not in EXCLUDE_DIR_NAMES]
        rel = os.path.relpath(base, src)
        target_dir = os.path.join(dst, rel) if rel != "." else dst
        os.makedirs(target_dir, exist_ok=True)
        for f in files:
            shutil.copy2(os.path.join(base, f), os.path.join(target_dir, f))
            n += 1
    return n


def build_stage(platform, stage_root):
    """在 stage_root 下组装 <platform>/CutTheRope-Site/，返回(站点目录, 文件数)。"""
    site = os.path.join(stage_root, platform, SITE)
    if os.path.exists(site):
        shutil.rmtree(site)
    os.makedirs(site, exist_ok=True)
    total = 0

    for d in DIRS:
        src = os.path.join(ROOT, d.replace("/", os.sep))
        if not os.path.isdir(src):
            print(f"  [!] 缺目录，跳过: {d}")
            continue
        n = copy_tree_filtered(src, os.path.join(site, d))
        total += n
        print(f"  + {d}  ({n} 个文件)")

    # SiteRuntime：按平台挑子目录
    rt_dst = os.path.join(site, "SiteRuntime")
    os.makedirs(rt_dst, exist_ok=True)
    for sub in PLATFORM_RUNTIME[platform]:
        src = os.path.join(REPO, "SiteRuntime", sub)
        if not os.path.isdir(src):
            print(f"  [!] 缺 runtime，跳过: SiteRuntime/{sub}")
            continue
        n = copy_tree_filtered(src, os.path.join(rt_dst, sub))
        total += n
        print(f"  + SiteRuntime/{sub}  ({n} 个文件)")
    return site, total


def pack_zip(site_dir, out_path):
    """把 site_dir 打成 zip（顶层保留 CutTheRope-Site/）。"""
    with zipfile.ZipFile(out_path, "w", zipfile.ZIP_DEFLATED, compresslevel=6) as z:
        for base, dirs, files in os.walk(site_dir):
            dirs[:] = [d for d in dirs if d not in EXCLUDE_DIR_NAMES]
            for f in files:
                full = os.path.join(base, f)
                # arc 从 CutTheRope-Site/ 起
                rel = os.path.relpath(full, os.path.dirname(site_dir)).replace(os.sep, "/")
                z.write(full, rel)


def pack_rar(rar_exe, site_dir, out_path):
    """调 Rar.exe 打包（cd 到父目录，以站点名为源；保留 CutTheRope-Site 顶层）。"""
    parent = os.path.dirname(site_dir)
    # 注意：不加 -ep1，保证 rar 内路径与 zip 一致（CutTheRope-Site/...）
    cmd = [rar_exe, "a", "-r", "-o+", out_path, SITE]
    r = subprocess.run(cmd, cwd=parent, capture_output=True, text=True)
    # Rar.exe 退出码：0=成功，>0 为警告/错误
    if r.returncode != 0 and r.returncode > 1:
        print(r.stdout)
        print(r.stderr, file=sys.stderr)
        raise RuntimeError(f"Rar.exe 失败，退出码 {r.returncode}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", default="1.0")
    ap.add_argument("--format", choices=["zip", "rar", "all"], default="zip",
                    help="打包格式（默认 zip）")
    ap.add_argument("--platform", choices=["win", "mac", "all"], default="all",
                    help="按平台拆分（默认 all：win+mac 各一个包）")
    args = ap.parse_args()

    os.makedirs(DIST, exist_ok=True)

    platforms = ["win", "mac"] if args.platform == "all" else [args.platform]
    formats = ["zip", "rar"] if args.format == "all" else [args.format]

    # rar 需要 Rar.exe，提前检查一次
    rar_exe = find_rar()
    if "rar" in formats and not rar_exe:
        print("[!] 找不到 Rar.exe。打 rar 需要 WinRAR 命令行版：")
        print("    官网 https://www.rarlab.com/download.htm 下 winrar-x64-<ver>sc.exe")
        print("    用 7z 解出 Rar.exe 放到 Toolbox/bin/winrar/ 后重试。")
        sys.exit(2)

    # 临时组装目录（系统 TEMP，不进仓库）
    import tempfile
    stage_root = tempfile.mkdtemp(prefix="packsite_")
    try:
        for plat in platforms:
            print(f"\n===== 组装 {plat} 版 =====")
            site, total = build_stage(plat, stage_root)
            size_mb = sum(os.path.getsize(os.path.join(b, f))
                          for b, _, fs in os.walk(site) for f in fs) / 1024 / 1024
            print(f"  组装完成: {total} 文件，{size_mb:.1f} MB")

            for fmt in formats:
                # 命名：单平台带平台后缀；单平台时 zip 不带后缀（兼容旧习惯）
                if len(platforms) == 1 and fmt == "zip":
                    name = f"{SITE}-{args.version}.{fmt}"
                else:
                    name = f"{SITE}-{plat}-{args.version}.{fmt}"
                out_path = os.path.join(DIST, name)
                print(f"  -> 打包 {fmt.upper()}: {name}")
                if fmt == "zip":
                    pack_zip(site, out_path)
                else:
                    pack_rar(rar_exe, site, out_path)
                sz = os.path.getsize(out_path) / 1024 / 1024
                print(f"     [OK] {out_path}  ({sz:.1f} MB)")
    finally:
        shutil.rmtree(stage_root, ignore_errors=True)

    print(f"\n产物目录: {DIST}")
    print("解压后进入 CutTheRope-Site/assets_site/，双击对应平台启动脚本。")


if __name__ == "__main__":
    main()
