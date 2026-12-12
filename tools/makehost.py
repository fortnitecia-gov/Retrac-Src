import pathlib
content = r'''#!/usr/bin/env python3
"""Simple local HTTP host for WebKitty (PS4 exploit host).

Serves this folder over HTTP so a PS4 can open it from the browser.
Usage:
  python host.py            # http://<your-ip>:8080/
  python host.py 80         # custom port
"""

import mimetypes
import os
import socket
import sys
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer

ROOT = os.path.dirname(os.path.abspath(__file__))
DEFAULT_PORT = 8080

# PS4/appcache + common payload types.
MIME_TYPES = {
    ".manifest": "text/cache-manifest",
    ".bin": "application/octet-stream",
    ".elf": "application/octet-stream",
    ".js": "application/javascript",
    ".mjs": "application/javascript",
    ".json": "application/json",
    ".css": "text/css",
    ".html": "text/html; charset=utf-8",
    ".svg": "image/svg+xml",
    ".png": "image/png",
    ".ico": "image/x-icon",
    ".woff": "font/woff",
    ".woff2": "font/woff2",
}


def local_ip() -> str:
    # Best-effort LAN IP (no traffic sent).
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.connect(("8.8.8.8", 80))
        ip = s.getsockname()[0]
        s.close()
        return ip
    except Exception:
        try:
            return socket.gethostbyname(socket.gethostname())
        except Exception:
            return "127.0.0.1"


class Handler(SimpleHTTPRequestHandler):
    extensions_map = {**SimpleHTTPRequestHandler.extensions_map, **MIME_TYPES}

    def log_message(self, fmt, *args):
        # Keep output readable.
        sys.stdout.write("%s - %s\n" % (self.address_string(), fmt % args))
        sys.stdout.flush()

    def end_headers(self):
        # Avoid stale files during testing; manifests still control PS4 appcache.
        self.send_header("Cache-Control", "no-store, no-cache, must-revalidate")
        self.send_header("Pragma", "no-cache")
        self.send_header("Expires", "0")
        super().end_headers()


def main() -> int:
    port = DEFAULT_PORT
    if len(sys.argv) > 1:
        try:
            port = int(sys.argv[1])
        except ValueError:
            print(f"Invalid port: {sys.argv[1]!r}")
            return 2

    # Ensure known MIME types are registered globally too.
    for ext, mime in MIME_TYPES.items():
        mimetypes.add_type(mime, ext)

    os.chdir(ROOT)
    handler = partial(Handler, directory=ROOT)
    server = ThreadingHTTPServer(("0.0.0.0", port), handler)

    ip = local_ip()
    print("WebKitty host running (serving {})".format(ROOT))
    print("  Local:   http://127.0.0.1:{}/".format(port))
    print("  Network: http://{}:{}/".format(ip, port))
    print()
    print("On PS4 (FW 14.04): open the Network URL in the browser and use the Slopkit Afterglow chain.")
    print("Press Ctrl+C to stop.")

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nStopping...")
    finally:
        server.server_close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
'''
path = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\host.py")
path.write_text(content, encoding='utf-8')
print('ok')
