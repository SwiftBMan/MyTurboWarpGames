import http.server, socketserver, os, sys, functools

from mvpaths import BUILD
ROOT = sys.argv[1] if len(sys.argv) > 1 else str(BUILD)
PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 8766


class Handler(http.server.SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Headers", "*")
        self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def log_message(self, fmt, *args):
        sys.stdout.write("%s - %s\n" % (self.address_string(), fmt % args))
        sys.stdout.flush()


Handler.extensions_map.update({".sb3": "application/octet-stream", ".js": "text/javascript"})
httpd = socketserver.ThreadingTCPServer(("127.0.0.1", PORT), functools.partial(Handler, directory=ROOT))
httpd.allow_reuse_address = True
print("serving", os.path.abspath(ROOT), "on", PORT)
httpd.serve_forever()
