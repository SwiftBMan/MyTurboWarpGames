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
import tarfile
import tempfile
import urllib.request
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # CutTheRope/
REPO = os.path.dirname(ROOT)                                       # 仓库根
DIST = os.path.join(ROOT, "dist")
SITE = "CutTheRope-Site"
# 自动下载的 Rar.exe 放这里（本地缓存，不进 git）
RAR_HOME = os.path.join(REPO, "Toolbox", "bin", "winrar")

# RARLAB 官方下载地址（命令行版）
RAR_VERSION = "730"
RAR_URL = {
    "win": f"https://www.rarlab.com/rar/winrar-x64-{RAR_VERSION}sc.exe",
    "mac_arm": f"https://www.rarlab.com/rar/rarmacos-arm64-{RAR_VERSION}.tar.gz",
    "mac_x64": f"https://www.rarlab.com/rar/rarmacos-x64-{RAR_VERSION}.tar.gz",
}

# 站点包内的目录布局（解压后）：
#   CutTheRope-Site/
#     assets_site/  course/  build/   （来自 CutTheRope/）
#     SiteRuntime/                     （来自仓库根，按平台挑子目录）
# 启动脚本在 assets_site/ 内，引用 ../SiteRuntime/
DIRS = [
    "assets_site",   # 站点本体（server.py、启动脚本、index.html）
    "course",
    "assets",        # 原版素材（images/audio/levels/fonts）——server.py SECTIONS 要扫描
    "build/high",
    "build/medium",
    "build/low",
    "build/ext",       # cr2d 扩展源码（积木手册 blocks.html 提供 ../build/ext/cr2d.js 链接）
    "TurboWarp",     # 随包的 TurboWarp 桌面版安装包（download.html 链接 ../TurboWarp/）
]

# 各平台要包含的 SiteRuntime 子目录（全局 SiteRuntime 下）
PLATFORM_RUNTIME = {
    "win": ("win64", "win32"),
    "mac": ("mac-x64",),
}

# 排除的中间产物/大目录（不进站点包）
# 注意：images 是站点素材（build/high/images、assets/images），绝不能排除！
EXCLUDE_DIR_NAMES = {"__pycache__", "shots", "data", "runtime"}

# Rar 候选路径（本机已有安装）
RAR_CANDIDATES = [
    os.path.join(RAR_HOME, "Rar.exe"),          # win
    os.path.join(RAR_HOME, "rar"),              # mac
    r"C:\Program Files\WinRAR\Rar.exe",
    r"C:\Program Files (x86)\WinRAR\Rar.exe",
]


def _dl(url, dst):
    print(f"  下载: {url}")
    urllib.request.urlretrieve(url, dst)


def ensure_rar():
    """找到 Rar 命令；没有就按当前 OS 自动下载官方命令行版到 RAR_HOME。
    返回可执行路径。"""
    for p in RAR_CANDIDATES:
        if os.path.isfile(p) and os.access(p, os.X_OK if sys.platform != "win32" else os.F_OK):
            return p
    found = shutil.which("rar") or shutil.which("Rar")
    if found:
        return found

    os.makedirs(RAR_HOME, exist_ok=True)
    print("[*] 本机没有 rar 工具，按当前系统自动下载官方命令行版...")
    if sys.platform == "win32":
        # WinRAR 安装包是自解压 exe，用 7z 解出 Rar.exe
        tmp = os.path.join(tempfile.gettempdir(), "winrar_setup.exe")
        _dl(RAR_URL["win"], tmp)
        sevenz = shutil.which("7z") or r"C:\Program Files\7-Zip\7z.exe"
        if not os.path.isfile(sevenz):
            print("[!] 需要 7z 来解 WinRAR 安装包，但没找到。请装 7-Zip 或手动放 Rar.exe。")
            sys.exit(2)
        subprocess.run([sevenz, "e", tmp, f"-o{RAR_HOME}", "-y"], check=True,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        rar_path = os.path.join(RAR_HOME, "Rar.exe")
    else:
        # macOS：arm 用 arm 包，其余按 x64
        mach = os.uname().machine
        key = "mac_arm" if mach in ("arm64", "aarch64") else "mac_x64"
        tmp = os.path.join(tempfile.gettempdir(), f"rar_{key}.tar.gz")
        _dl(RAR_URL[key], tmp)
        with tarfile.open(tmp, "r:gz") as t:
            t.extractall(RAR_HOME)  # 解出 RAR_HOME/rar/{rar,unrar,default.sfx,...}
        # 包内结构：rar/rar（可执行）
        rar_path = os.path.join(RAR_HOME, "rar", "rar")
        if not os.path.isfile(rar_path):
            for base, _, files in os.walk(RAR_HOME):
                cand = os.path.join(base, "rar")
                if "rar" in files and os.access(cand, os.X_OK):
                    rar_path = cand
                    break

    if not os.path.isfile(rar_path):
        print(f"[!] 自动下载失败，没找到 rar 可执行: {rar_path}")
        sys.exit(2)
    print(f"[+] rar 工具就绪: {rar_path}")
    return rar_path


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

    # 按平台只保留对应的傻瓜启动脚本（win 留 .bat，mac 留 .command）
    asite = os.path.join(site, "assets_site")
    if platform == "win":
        drop = "一键启动-macOS.command"
        keep = "一键启动-Windows.bat"
    else:
        drop = "一键启动-Windows.bat"
        keep = "一键启动-macOS.command"
    drop_path = os.path.join(asite, drop)
    if os.path.isfile(drop_path):
        os.remove(drop_path)
        total -= 1
        print(f"  - 按平台移除 {drop}（本包只留 {keep}）")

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
    r = subprocess.run(cmd, cwd=parent, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    # Rar.exe 退出码：0=成功，>1 为错误（1=警告/有文件被锁但包已生成）
    if r.returncode > 1:
        try:
            print(r.stdout.decode("gbk", "replace"))
        except Exception:
            pass
        raise RuntimeError(f"Rar 失败，退出码 {r.returncode}")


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

    # rar 需要 Rar 工具；没有就按当前系统自动下载（win 下 WinRAR，mac 下官方 tar.gz）
    rar_exe = None
    if "rar" in formats:
        rar_exe = ensure_rar()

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
