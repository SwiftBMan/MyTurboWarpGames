# -*- coding: utf-8 -*-
"""本地静态服务：默认把 CutTheRope/build 挂在 127.0.0.1:8766（带 CORS），供 TurboWarp 加载 sb3 / 扩展。"""
import functools
import http.server
import os
import socketserver
import sys

ROOT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
    os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build")
PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 8770


class Handler(http.server.SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Headers", "*")
        self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def log_message(self, fmt, *args):
        sys.stdout.write("%s - %s\n" % (self.address_string(), fmt % args))
        sys.stdout.flush()


Handler.extensions_map.update({".sb3": "application/octet-stream",
                               ".js": "text/javascript"})
socketserver.ThreadingTCPServer.allow_reuse_address = True
httpd = socketserver.ThreadingTCPServer(("127.0.0.1", PORT),
                                        functools.partial(Handler, directory=ROOT))
print("serving", os.path.abspath(ROOT), "on", PORT, flush=True)
httpd.serve_forever()
