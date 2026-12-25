# -*- coding: utf-8 -*-
"""Toolbox 环境重建：新电脑 / 新克隆后，一条命令装齐内置 Python 与依赖。

env/ 里是 1.5GB 的二进制（三份解释器 + chromium），不进 Git；
这个脚本负责按固定版本把它重建出来，保证 Win11 / macOS 两台机器环境一致。

用**系统** Python 跑（此时 Toolbox 环境还不存在，任意 3.8+ 即可）：
    Windows:  py -3 Toolbox\\bootstrap.py
    macOS:    python3 Toolbox/bootstrap.py

做的事：
1. 按平台下载 python-build-standalone 3.12.16，解压到 env/<平台>/python（校验 sha256）
2. 用新解释器按 Toolbox/requirements.txt 装固定版本依赖
3. playwright install chromium（默认走国内镜像，可用环境变量覆盖）
4. 跑 env_check.py 自检

可选参数：
    --dest DIR      环境装到别处（默认 Toolbox/env，主要用于验证脚本本身）
    --no-browser    跳过 chromium 下载（只用 numpy/Pillow 时够用）
    --force         目标已存在也重装

可用环境变量覆盖下载源：
    PBS_MIRROR                python-build-standalone 的 release 目录
    PIP_INDEX_URL             pip 源（默认清华镜像）
    PLAYWRIGHT_DOWNLOAD_HOST  playwright 浏览器镜像（默认 npmmirror）
"""
import argparse
import hashlib
import os
import platform
import shutil
import subprocess
import sys
import tarfile
import tempfile
import urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
PBS_TAG = "20261215"
PBS_VER = "3.12.16"
PBS_BASE = os.environ.get(
    "PBS_MIRROR",
    "https://github.com/astral-sh/python-build-standalone/releases/download/" + PBS_TAG)
INDEX_URL = os.environ.get("PIP_INDEX_URL", "https://pypi.tuna.tsinghua.edu.cn/simple")
PW_HOST = os.environ.get("PLAYWRIGHT_DOWNLOAD_HOST",
                         "https://cdn.npmmirror.com/binaries/playwright")
# 平台目录名 -> python-build-standalone 的 target 三元组
TARGETS = {
    "mac-arm64": "aarch64-apple-darwin",
    "mac-x64": "x86_64-apple-darwin",
    "win64": "x86_64-pc-windows-msvc",
}


def say(msg):
    print(msg)
    sys.stdout.flush()


def detect_platform():
    if sys.platform == "darwin":
        return "mac-arm64" if platform.machine().lower() in ("arm64", "aarch64") else "mac-x64"
    if sys.platform == "win32":
        if platform.machine().lower() in ("x86", "i386", "i686"):
            sys.exit("  [!] 32 位 Windows 不支持：Python 3.12 与 playwright 都没有 win32 包。")
        return "win64"
    sys.exit("  [!] 只支持 Windows 10/11 64 位 与 macOS。")


def pyexe(env_root, plat):
    if plat.startswith("win"):
        return os.path.join(env_root, plat, "python", "python.exe")
    return os.path.join(env_root, plat, "python", "bin", "python3")


def fetch(url, dst):
    """下载并打印进度；文件小时也只是一行进度条。"""
    req = urllib.request.Request(url, headers={"User-Agent": "toolbox-bootstrap"})
    with urllib.request.urlopen(req, timeout=60) as r, open(dst, "wb") as f:
        total = int(r.headers.get("Content-Length") or 0)
        got = 0
        mark = 0
        while True:
            buf = r.read(256 * 1024)
            if not buf:
                break
            f.write(buf)
            got += len(buf)
            if total:
                pct = int(got * 100 / total)
                if pct >= mark + 10:
                    mark = pct - pct % 10
                    say("      %3d%%  %.1f/%.1f MB" % (mark, got / 1048576.0, total / 1048576.0))
    return dst


def sha256_of(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def check_sha(name, path):
    """按 release 里的 SHA256SUMS 校验；镜像没有这个文件时只提示不拦。"""
    try:
        with urllib.request.urlopen("%s/SHA256SUMS" % PBS_BASE.rstrip("/"), timeout=60) as r:
            text = r.read().decode("utf-8", "replace")
    except Exception as e:
        say("      (跳过校验：取不到 SHA256SUMS —— %s)" % str(e)[:60])
        return
    want = ""
    for line in text.splitlines():
        parts = line.split()
        if len(parts) >= 2 and parts[1].lstrip("*") == name:
            want = parts[0].strip().lower()
            break
    if not want:
        say("      (跳过校验：SHA256SUMS 里没有 %s)" % name)
        return
    got = sha256_of(path)
    if got != want:
        sys.exit("  [!] sha256 不匹配，下载可能被截断/篡改：\n      期望 %s\n      实际 %s" % (want, got))
    say("      sha256 校验通过")


def install_python(env_root, plat):
    target = TARGETS[plat]
    name = "cpython-%s+%s-%s-install_only_stripped.tar.gz" % (PBS_VER, PBS_TAG, target)
    url = "%s/%s" % (PBS_BASE.rstrip("/"), name)
    say("  [1/4] 下载 Python %s（%s）" % (PBS_VER, name))
    tmp = tempfile.mkdtemp(prefix="toolbox-pbs-")
    tar = os.path.join(tmp, name)
    try:
        fetch(url, tar)
        check_sha(name, tar)
        dst = os.path.join(env_root, plat)
        say("  [1/4] 解压到 %s" % dst)
        if not os.path.isdir(dst):
            os.makedirs(dst)
        with tarfile.open(tar) as tf:
            if hasattr(tarfile, "data_filter"):
                tf.extractall(dst, filter="data")
            else:
                tf.extractall(dst)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    exe = pyexe(env_root, plat)
    if not os.path.exists(exe):
        sys.exit("  [!] 解压后找不到解释器：%s" % exe)
    out = subprocess.check_output([exe, "-V"], stderr=subprocess.STDOUT)
    say("      解释器就绪：%s" % out.decode("utf-8", "replace").strip())


def install_deps(exe, plat):
    req = os.path.join(HERE, "requirements.txt")
    if not os.path.isfile(req):
        sys.exit("  [!] 缺少 %s" % req)
    say("  [2/4] 安装依赖（%s）" % INDEX_URL)
    cmd = [exe, "-m", "pip", "install", "-q", "--disable-pip-version-check",
           "-r", req, "-i", INDEX_URL]
    subprocess.check_call(cmd)
    out = subprocess.check_output(
        [exe, "-c", "import numpy,PIL,playwright,importlib.metadata as m;"
                    "print(m.version('numpy'), m.version('pillow'), m.version('playwright'))"],
        stderr=subprocess.STDOUT)
    say("      numpy / pillow / playwright = %s" % out.decode().strip())


def install_browser(exe, env_root):
    browsers = os.path.join(env_root, "browsers")
    if not os.path.isdir(browsers):
        os.makedirs(browsers)
    env = dict(os.environ)
    env["PLAYWRIGHT_BROWSERS_PATH"] = browsers
    env["PLAYWRIGHT_DOWNLOAD_HOST"] = PW_HOST
    say("  [3/4] 下载 chromium（%s）" % PW_HOST)
    subprocess.check_call([exe, "-m", "playwright", "install", "chromium"], env=env)
    say("      浏览器就绪：%s" % browsers)


def main():
    ap = argparse.ArgumentParser(add_help=True)
    ap.add_argument("--dest", default=os.path.join(HERE, "env"))
    ap.add_argument("--no-browser", action="store_true")
    ap.add_argument("--force", action="store_true")
    args = ap.parse_args()

    plat = detect_platform()
    env_root = os.path.abspath(args.dest)
    exe = pyexe(env_root, plat)
    say("=" * 60)
    say("  Toolbox 环境重建")
    say("  目标：%s（%s）" % (env_root, plat))
    say("=" * 60)

    if os.path.exists(exe) and not args.force:
        say("  [1/4] 已存在解释器，跳过下载：%s" % exe)
        say("        （要重装加 --force）")
    else:
        install_python(env_root, plat)

    install_deps(exe, plat)
    if args.no_browser:
        say("  [3/4] 跳过 chromium（--no-browser）")
    else:
        install_browser(exe, env_root)

    say("  [4/4] 自检")
    subprocess.call([exe, os.path.join(HERE, "env_check.py")])
    say("")
    say("  完成。之后用 Toolbox/py.bat（Windows）或 ./Toolbox/py.command（macOS）跑脚本。")
    return 0


if __name__ == "__main__":
    sys.exit(main())
