import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\host.py")
s = p.read_text(encoding='utf-8')
old = """import mimetypes
import os
import socket
import sys
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer

ROOT = os.path.dirname(os.path.abspath(__file__))
DEFAULT_PORT = 8080"""
new = """import mimetypes
import os
import socket
import sys
import json
from datetime import datetime
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer

ROOT = os.path.dirname(os.path.abspath(__file__))
DEFAULT_PORT = 8080
ACCESS_LOG = os.path.join(ROOT, "host-access.log")
EXPLOIT_LOG = os.path.join(ROOT, "exploit-log.txt")"""
if old not in s:
    print('NOT FOUND'); raise SystemExit(1)
s = s.replace(old, new)

old2 = """    def log_message(self, fmt, *args):
        # Keep output readable.
        sys.stdout.write("%s - %s\\n" % (self.address_string(), fmt % args))
        sys.stdout.flush()"""
new2 = """    def log_message(self, fmt, *args):
        # Keep output readable and also persist to main folder.
        line = "%s - %s" % (self.address_string(), fmt % args)
        ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        out = f"[{ts}] {line}"
        sys.stdout.write(out + "\\n")
        sys.stdout.flush()
        try:
            with open(ACCESS_LOG, "a", encoding="utf-8") as f:
                f.write(out + "\\n")
        except Exception:
            pass"""
if old2 not in s:
    print('NOT FOUND2'); raise SystemExit(1)
s = s.replace(old2, new2)

old3 = """    def end_headers(self):
        # Avoid stale files during testing; manifests still control PS4 appcache.
        self.send_header("Cache-Control", "no-store, no-cache, must-revalidate")
        self.send_header("Pragma", "no-cache")
        self.send_header("Expires", "0")
        super().end_headers()"""
new3 = """    def end_headers(self):
        # Avoid stale files during testing; manifests still control PS4 appcache.
        self.send_header("Cache-Control", "no-store, no-cache, must-revalidate")
        self.send_header("Pragma", "no-cache")
        self.send_header("Expires", "0")
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")
        super().end_headers()

    def do_OPTIONS(self):
        self.send_response(204)
        self.end_headers()

    def do_POST(self):
        if self.path in ("/__exploit_log", "/__exploit_log/"):
            try:
                length = int(self.headers.get("Content-Length", "0") or "0")
            except Exception:
                length = 0
            raw = self.rfile.read(length) if length > 0 else b""
            text = raw.decode("utf-8", errors="replace")
            # Accept either plain text or JSON {"line":"..."} / {"reset":true,"text":"..."}
            line = text
            reset = False
            try:
                obj = json.loads(text)
                if isinstance(obj, dict):
                    if obj.get("reset"):
                        reset = True
                    if "text" in obj:
                        line = str(obj.get("text") or "")
                    elif "line" in obj:
                        line = str(obj.get("line") or "")
                    else:
                        line = text
            except Exception:
                pass
            ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
            try:
                mode = "w" if reset else "a"
                with open(EXPLOIT_LOG, mode, encoding="utf-8") as f:
                    if reset:
                        f.write(f"=== exploit log reset {ts} ===\\n")
                        if line:
                            f.write(line)
                            if not line.endswith("\\n"):
                                f.write("\\n")
                    else:
                        if line:
                            f.write(f"[{ts}] {line}\\n")
            except Exception as e:
                self.send_response(500)
                self.send_header("Content-Type", "text/plain; charset=utf-8")
                self.end_headers()
                self.wfile.write(str(e).encode("utf-8", errors="replace"))
                return
            self.send_response(200)
            self.send_header("Content-Type", "text/plain; charset=utf-8")
            self.end_headers()
            self.wfile.write(b"ok")
            return

        self.send_response(404)
        self.send_header("Content-Type", "text/plain; charset=utf-8")
        self.end_headers()
        self.wfile.write(b"not found")"""
if old3 not in s:
    print('NOT FOUND3'); raise SystemExit(1)
s = s.replace(old3, new3)
p.write_text(s, encoding='utf-8')
print('ok')
