# -*- coding: utf-8 -*-
"""割绳子 · 课件与素材站（本地一键启动）。

Python 3.8+ / 仅标准库（Windows 7 + Chrome、macOS 均可）。
用法：
    python server.py                     # 自动找端口并打开浏览器
    python server.py 8899                # 指定端口
    python server.py 8899 0.0.0.0        # 绑定所有网卡，供机房局域网访问
站点根目录 = 本项目 CutTheRope/，课件（/course/）、素材（/assets/）、
游戏工程（/build/high/）按原始路径直接访问。
启动时会扫描素材生成 data/manifest.json 与 data/frames.json。
"""
import http.server
import json
import os
import re
import socket
import socketserver
import struct
import subprocess
import sys
import threading
import time
import urllib.parse
import urllib.request
import webbrowser

DEV_MODE = False
_TW_CACHE = {}
_TW_UA = ("Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) "
          "AppleWebKit/537.36 (KHTML, like Gecko) Chrome/161.0.0.0 Safari/537.36")
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)                      # CutTheRope/
DATA = os.path.join(HERE, "data")
ENTRY = "/assets_site/index.html"
DEFAULT_PORT = 8790
SKIP = ("_manifest.json",)

# (id, 标题, 说明, [(相对路径, 类型)])
SECTIONS = [
    ("char", "角色与机关", "Om Nom、糖果、绳结、泡泡、星星等游戏内对象（含逐帧图集）",
     [("assets/images/raw_png", "img")]),
    ("built", "高清实装图", "build/high 里实际打进 sb3 的高清图与图集",
     [("build/high/images", "img")]),
    ("ui", "界面 UI", "按钮、面板、弹窗、进度条等界面元素",
     [("assets/images/ui", "img")]),
    ("bg", "背景图", "各章节背景与封面（jpeg/png）",
     [("assets/images/backgrounds", "img")]),
    ("draw", "绘画与涂鸦", "玩家绘画、贴纸、画布素材",
     [("assets/images/drawings", "img")]),
    ("icon", "图标与启动图", "App 图标、启动画面",
     [("assets/images/icons", "img"), ("assets/images/splash", "img")]),
    ("level", "关卡数据", "原版第一章 25 关的 XML 转 JSON（坐标/绳索/星星/泡泡）",
     [("assets/levels/json/p00", "json")]),
    ("audio", "音乐与音效", "背景音乐与切绳、吃糖、泡泡等音效",
     [("assets/audio/music", "audio"), ("assets/audio/sfx", "audio")]),
    ("font", "字体", "原版包内字体（GoodDog 标题体、Segoe Print 教程体）",
     [("assets/fonts", "font")]),
    ("pack", "游戏工程", "可直接导入 TurboWarp：10 关整包 + 逐关单文件 sb3 + 课程包",
     [("build/high", "sb3"), ("build/high/levels", "sb3"), ("build/high/course", "sb3")]),
]

# 各类型只收对应后缀，避免把目录里的杂项算进素材
EXT = {
    "img": (".png", ".jpg", ".jpeg", ".gif", ".webp"),
    "json": (".json",),
    "audio": (".wav", ".mp3", ".ogg"),
    "font": (".ttf", ".otf", ".woff", ".woff2"),
    "sb3": (".sb3",),
}


def image_size(path):
    """不依赖 PIL：读 PNG IHDR / JPEG SOF 取宽高。"""
    try:
        with open(path, "rb") as f:
            head = f.read(26)
            if head[:8] == b"\x89PNG\r\n\x1a\n":
                w, h = struct.unpack(">II", head[16:24])
                return w, h
            if head[:2] == b"\xff\xd8":
                f.seek(2)
                while True:
                    b = f.read(1)
                    while b and b != b"\xff":
                        b = f.read(1)
                    while b == b"\xff":
                        b = f.read(1)
                    if not b:
                        break
                    m = b[0]
                    if m in (0xC0, 0xC1, 0xC2, 0xC3, 0xC5, 0xC6, 0xC7,
                             0xC9, 0xCA, 0xCB, 0xCD, 0xCE, 0xCF):
                        f.read(3)
                        h, w = struct.unpack(">HH", f.read(4))
                        return w, h
                    if m in (0xD8, 0xD9) or 0xD0 <= m <= 0xD7:
                        continue
                    seg = struct.unpack(">H", f.read(2))[0]
                    f.seek(seg - 2, 1)
    except Exception:
        pass
    return 0, 0


def wav_info(path):
    """返回 (时长秒, 采样率, 声道)；读 WAV 头，不需要解码。"""
    try:
        with open(path, "rb") as f:
            head = f.read(12)
            if head[:4] != b"RIFF":
                return 0.0, 0, 0
            rate = ch = bits = 0
            data_len = 0
            while True:
                cid = f.read(4)
                if len(cid) < 4:
                    break
                size = struct.unpack("<I", f.read(4))[0]
                if cid == b"fmt ":
                    fmt = f.read(size)
                    ch = struct.unpack("<H", fmt[2:4])[0]
                    rate = struct.unpack("<I", fmt[4:8])[0]
                    bits = struct.unpack("<H", fmt[14:16])[0]
                elif cid == b"data":
                    data_len = size
                    f.seek(size, 1)
                else:
                    f.seek(size + (size % 2), 1)
            if rate and ch and bits:
                return round(data_len / float(rate * ch * bits / 8.0), 2), rate, ch
    except Exception:
        pass
    return 0.0, 0, 0


def load_frames_index():
    """原版图集帧表：图片相对路径 -> 帧列表。"""
    p = os.path.join(ROOT, "reverse", "atlas_frames.json")
    idx = {}
    if not os.path.exists(p):
        return idx
    try:
        data = json.load(open(p, encoding="utf-8"))
    except Exception:
        return idx
    for e in data.get("entries", []):
        asset = (e.get("asset") or "").replace("\\", "/")
        frames = e.get("frames") or []
        if asset and frames:
            idx[asset] = {
                "w": e.get("preCutWidth"),
                "h": e.get("preCutHeight"),
                "frames": [[f["x"], f["y"], f["w"], f["h"], f.get("ox", 0), f.get("oy", 0)]
                           for f in frames],
            }
    return idx


def human(n):
    if n >= 1024 * 1024:
        return "%.1f MB" % (n / 1048576.0)
    if n >= 1024:
        return "%d KB" % int(round(n / 1024.0))
    return "%d B" % n


def natkey(s):
    """自然排序：pack_9 排在 pack_10 前面。"""
    return [int(t) if t.isdigit() else t.lower() for t in re.split(r"(\d+)", s)]


def build_manifest():
    frames_idx = load_frames_index()
    groups = []
    total = 0
    total_size = 0
    for gid, title, desc, dirs in SECTIONS:
        items = []
        for rel, kind in dirs:
            d = os.path.join(ROOT, *rel.split("/"))
            if not os.path.isdir(d):
                continue
            for fn in sorted(os.listdir(d), key=natkey):
                if fn.startswith(".") or fn in SKIP:
                    continue
                if not fn.lower().endswith(EXT.get(kind, ())):
                    continue
                full = os.path.join(d, fn)
                if not os.path.isfile(full):
                    continue
                path = rel + "/" + fn
                size = os.path.getsize(full)
                it = {
                    "name": os.path.splitext(fn)[0],
                    "file": fn,
                    "path": path,
                    "size": size,
                    "sizeText": human(size),
                    "kind": kind,
                }
                if kind == "img":
                    w, h = image_size(full)
                    it["w"], it["h"] = w, h
                    fr = frames_idx.get(path)
                    if fr:
                        it["frames"] = len(fr["frames"])
                        if fr.get("w") and fr.get("h"):
                            it["precut"] = [fr["w"], fr["h"]]
                elif kind == "audio":
                    dur, rate, ch = wav_info(full)
                    it["dur"], it["rate"], it["ch"] = dur, rate, ch
                items.append(it)
                total += 1
                total_size += size
        if items:
            groups.append({"id": gid, "title": title, "desc": desc, "items": items})
    return {
        "generated": time.strftime("%Y-%m-%d %H:%M"),
        "root": ROOT,
        "count": total,
        "sizeText": human(total_size),
        "groups": groups,
    }


def build_frames():
    return load_frames_index()


class Handler(http.server.SimpleHTTPRequestHandler):
    def __init__(self, *a, **kw):
        http.server.SimpleHTTPRequestHandler.__init__(self, *a, directory=ROOT, **kw)

    def end_headers(self):
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Cache-Control", "no-store")
        # 工程/安装包一律作为附件下载，避免浏览器把它当成页面「打开」
        path = urllib.parse.urlparse(self.path).path.lower()
        if path.endswith((".sb3", ".exe", ".rar", ".zip", ".7z")):
            name = os.path.basename(path)
            ascii_name = name.encode("ascii", "ignore").decode("ascii") or "download"
            self.send_header("Content-Disposition",
                             "attachment; filename=\"%s\"; filename*=UTF-8''%s"
                             % (ascii_name, urllib.parse.quote(name)))
        http.server.SimpleHTTPRequestHandler.end_headers(self)

    def _json(self, obj, status=200):
        body = json.dumps(obj, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def _proxy_tw(self, path_with_query, cache):
        """把 TurboWarp 网页版静态资源代理到本机，避免 Chrome 本地网络权限拦截。"""
        if cache and path_with_query in _TW_CACHE:
            body, ctype = _TW_CACHE[path_with_query]
        else:
            url = "https://turbowarp.org" + path_with_query
            req = urllib.request.Request(url, headers={"User-Agent": _TW_UA, "Accept": "*/*"})
            try:
                with urllib.request.urlopen(req, timeout=20) as r:
                    body = r.read()
                    ctype = r.headers.get("Content-Type", "application/octet-stream")
            except Exception as e:
                self._json({"ok": False, "error": "无法从 turbowarp.org 拉取 %s：%s" % (path_with_query, e)}, 502)
                return
            if cache:
                _TW_CACHE[path_with_query] = (body, ctype)
        self.send_response(200)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def _dev_open(self):
        """开发测试台专用：只允许本机请求，用 TurboWarp Desktop 打开 build/high 下的 sb3。"""
        who = self.client_address[0] if self.client_address else ""
        if who not in ("127.0.0.1", "::1", "::ffff:127.0.0.1"):
            return self._json({"ok": False, "error": "只允许本机调用"}, 403)
        q = urllib.parse.parse_qs(urllib.parse.urlparse(self.path).query)
        rel = (q.get("path") or [""])[0].replace("\\", "/").lstrip("/")
        build_dir = os.path.abspath(os.path.join(ROOT, "build"))
        target = os.path.abspath(os.path.join(ROOT, rel))
        if (not rel.lower().endswith(".sb3")
                or os.path.commonpath([build_dir, target]) != build_dir
                or not os.path.isfile(target)):
            return self._json({"ok": False, "error": "工程文件不存在：%s" % rel}, 404)
        err = launch_turbowarp(target)
        if err:
            return self._json({"ok": False, "error": err}, 500)
        return self._json({"ok": True, "path": rel})

    def do_GET(self):
        raw = urllib.parse.urlparse(self.path).path
        if raw == "/__open":
            return self._dev_open()
        if DEV_MODE and raw == "/__tw/embed":
            return self._proxy_tw(self.path[len("/__tw"):], cache=False)
        if DEV_MODE and (raw.startswith("/js/pentapod/") or raw.startswith("/static/assets/")):
            return self._proxy_tw(self.path, cache=True)
        if raw in ("/", "/index.html"):
            self.send_response(302)
            self.send_header("Location", ENTRY)
            self.end_headers()
            return
        # 目录请求指向站内首页，避免暴露目录列表
        target = self.translate_path(self.path)
        if os.path.isdir(target) and not raw.endswith("/"):
            self.send_response(302)
            self.send_header("Location", ENTRY)
            self.end_headers()
            return
        http.server.SimpleHTTPRequestHandler.do_GET(self)

    def log_message(self, fmt, *args):
        sys.stdout.write("  %s\n" % (fmt % args))
        sys.stdout.flush()


Handler.extensions_map.update({".sb3": "application/octet-stream",
                               ".exe": "application/octet-stream"})


class Server(socketserver.ThreadingTCPServer):
    allow_reuse_address = True
    daemon_threads = True


def lan_ip():
    """本机在局域网里的地址（学生机要访问的那个 IP）。"""
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        try:
            s.connect(("8.8.8.8", 80))          # 只用来挑出口网卡，不真的发包
            return s.getsockname()[0]
        finally:
            s.close()
    except Exception:
        pass
    try:
        return socket.gethostbyname(socket.gethostname())
    except Exception:
        return "127.0.0.1"


def free_port(start, host="127.0.0.1"):
    for port in range(start, start + 40):
        s = socket.socket()
        s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        try:
            s.bind((host, port))
            return port
        except OSError:
            continue
        finally:
            s.close()
    return start


def find_chrome():
    """Windows 下找 Chrome 的安装路径（老师的默认浏览器可能是 IE11，不能靠系统默认）。"""
    if sys.platform != "win32":
        return None
    for env in ("PROGRAMFILES", "PROGRAMFILES(X86)", "LOCALAPPDATA"):
        base = os.environ.get(env)
        if not base:
            continue
        p = os.path.join(base, "Google", "Chrome", "Application", "chrome.exe")
        if os.path.isfile(p):
            return p
    return None


def launch_turbowarp(target):
    """用本机 TurboWarp Desktop 打开 sb3；成功返回空字符串，失败返回原因。"""
    if sys.platform == "darwin":
        tries = (
            ["open", "-b", "org.turbowarp.desktop", target],
            ["open", "-a", "TurboWarp", target],
            ["open", target],
        )
        for args in tries:
            try:
                r = subprocess.run(args, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            except Exception:
                continue
            if r.returncode == 0:
                return ""
        return "没找到 TurboWarp Desktop，请先安装 TurboWarp 1.17.1（站点 download 页可下载）"
    if sys.platform.startswith("win"):
        try:
            os.startfile(target)          # 交给系统用默认关联的 TurboWarp 打开
            return ""
        except Exception as e:
            return "无法打开 TurboWarp Desktop：%s（请确认已安装并关联 .sb3）" % e
    for args in (["xdg-open", target],):
        try:
            r = subprocess.run(args, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        except Exception:
            continue
        if r.returncode == 0:
            return ""
    return "没找到可用的 TurboWarp Desktop"


def open_browser(url):
    """优先用 Chrome 打开；找不到 Chrome 时退回系统默认浏览器。"""
    chrome = find_chrome()
    if chrome:
        try:
            kw = {}
            if sys.platform == "win32":
                kw["creationflags"] = 0x00000008      # DETACHED_PROCESS：关掉黑窗口也不带走浏览器
            subprocess.Popen([chrome, url], **kw)
            return "chrome"
        except Exception:
            pass
    try:
        webbrowser.open(url)
        return "default"
    except Exception:
        return "none"


def main():
    global DEV_MODE
    t0 = time.time()
    if not os.path.isdir(DATA):
        os.makedirs(DATA)
    man = build_manifest()
    frames = build_frames()
    with open(os.path.join(DATA, "manifest.json"), "w", encoding="utf-8") as f:
        json.dump(man, f, ensure_ascii=False, separators=(",", ":"))
    with open(os.path.join(DATA, "frames.json"), "w", encoding="utf-8") as f:
        json.dump(frames, f, ensure_ascii=False, separators=(",", ":"))

    args = sys.argv[1:]
    dev_mode = "--dev" in args
    DEV_MODE = dev_mode
    no_browser = "--no-browser" in args
    positional = [a for a in args if not a.startswith("--")]
    port = DEFAULT_PORT
    if positional and positional[0].isdigit():
        port = int(positional[0])
    host = positional[1] if len(positional) > 1 else "0.0.0.0"
    entry = "/assets_site/dev.html" if dev_mode else ENTRY
    port = free_port(port, host)
    url = "http://127.0.0.1:%d%s" % (port, entry)
    print("=" * 58)
    print("  割绳子 · %s 正在启动…" % ("开发测试台（免打包）" if dev_mode else "课件与素材站"))
    print("  素材：%d 个 / %s" % (man["count"], man["sizeText"]))
    print("  本机打开：%s" % url)
    if dev_mode:
        print("  开发台直接读取 build/high；选择工程会用本机 TurboWarp 桌面版打开。")
    else:
        print("  课程 / 素材 / 游戏 三个标签页都在这个地址里。")
    print("=" * 58)
    if host != "127.0.0.1":
        ip = lan_ip()
        print("")
        print("  ★ 学生访问的地址（建议抄在黑板上）：")
        print("")
        print("        http://%s:%d" % (ip, port))
        print("")
        print("    （学生机和这台电脑要在同一个局域网；打不开见下方排查）")
        print("")
    else:
        print("  只绑定了本机：学生机访问不到。要让机房都能用，")
        print("  改成：python server.py %d 0.0.0.0" % port)
        print("")
    print("  浏览器没自动打开的话，手动复制上面的地址。Ctrl+C 停止。")
    print("=" * 58)
    print("  扫描耗时 %.2fs" % (time.time() - t0))

    def _open():
        time.sleep(0.8)
        how = open_browser(url)
        if how == "default" and sys.platform == "win32":
            print("  [!] 没找到 Chrome，已用系统默认浏览器打开。")
        elif how == "none":
            print("  [!] 浏览器没能自动打开，请手动复制上面的地址。")

    if not no_browser:
        threading.Thread(target=_open).start()
    srv = Server((host, port), Handler)
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        print("\n已停止。")
    finally:
        srv.server_close()


if __name__ == "__main__":
    main()
