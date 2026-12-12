import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\jb.js")
s = p.read_text(encoding='utf-8')
old = """const lines = [];
const params = new URLSearchParams(location.search);"""
new = """const lines = [];
const params = new URLSearchParams(location.search);
const EXPLOIT_LOG_KEY = "webkitty_exploit_log";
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
if old not in s:
    print('NOT FOUND'); raise SystemExit(1)
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
