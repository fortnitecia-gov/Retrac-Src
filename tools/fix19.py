import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\jb.js")
s = p.read_text(encoding='utf-8')
old = """const EXPLOIT_LOG_KEY = "webkitty_exploit_log";
function persistExploitLog() {
  try {
    const txt = lines.join("\\n");
    localStorage.setItem(EXPLOIT_LOG_KEY, txt);
    localStorage.setItem(EXPLOIT_LOG_KEY + "_updated", new Date().toISOString());
  } catch (e) {}
}
function downloadExploitLog() {
  try {
    const blob = new Blob([lines.join("\\n")], { type: "text/plain;charset=utf-8" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = "webkitty-exploit-log.txt";
    document.body.appendChild(a); a.click(); a.remove();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  } catch (e) {}
}"""
new = """const EXPLOIT_LOG_KEY = "webkitty_exploit_log";
const REMOTE_LOG_URL = (function () {
  try {
    // When served by our host.py this posts back to the same origin.
    // Also allow explicit ?loghost=http://192.168.1.9:8080
    const q = new URLSearchParams(location.search).get("loghost");
    if (q) return q.replace(/\\/$/, "") + "/__exploit_log";
    if (location.protocol === "http:" || location.protocol === "https:") return location.origin + "/__exploit_log";
  } catch (e) {}
  return null;
})();
let _remoteLogInit = false;
let _lastRemoteLine = "";
function postExploitLog(payload) {
  if (!REMOTE_LOG_URL) return;
  try {
    const body = JSON.stringify(payload);
    if (navigator.sendBeacon) {
      const ok = navigator.sendBeacon(REMOTE_LOG_URL, new Blob([body], { type: "application/json" }));
      if (ok) return;
    }
    fetch(REMOTE_LOG_URL, { method: "POST", body, headers: { "Content-Type": "application/json" }, keepalive: true }).catch(function () {});
  } catch (e) {}
}
function persistExploitLog() {
  try {
    const txt = lines.join("\\n");
    localStorage.setItem(EXPLOIT_LOG_KEY, txt);
    localStorage.setItem(EXPLOIT_LOG_KEY + "_updated", new Date().toISOString());
  } catch (e) {}
  try {
    const line = lines.length ? lines[lines.length - 1] : "";
    if (!_remoteLogInit) {
      _remoteLogInit = true;
      _lastRemoteLine = line;
      postExploitLog({ reset: true, text: lines.join("\\n") });
      return;
    }
    if (line && line !== _lastRemoteLine) {
      _lastRemoteLine = line;
      postExploitLog({ line: line });
    }
  } catch (e) {}
}
function downloadExploitLog() {
  try {
    const txt = lines.join("\\n");
    postExploitLog({ reset: true, text: txt });
    const blob = new Blob([txt], { type: "text/plain;charset=utf-8" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = "webkitty-exploit-log.txt";
    document.body.appendChild(a); a.click(); a.remove();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  } catch (e) {}
}"""
if old not in s:
    print('NOT FOUND'); raise SystemExit(1)
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
