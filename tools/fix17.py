import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\jb.js")
s = p.read_text(encoding='utf-8')
old = """function finishUI(ok, ran) {
  if (stateEl) {"""
new = """function finishUI(ok, ran) {
  try { persistExploitLog(); } catch (e) {}
  try {
    const btn = document.createElement("button");
    btn.textContent = "Download exploit log";
    btn.style.cssText = "margin:8px;padding:8px 12px;border-radius:8px;background:#1d4ed8;color:#fff;border:none;";
    btn.onclick = downloadExploitLog;
    const box = document.getElementById("out") || document.body;
    if (box && !document.getElementById("webkitty-download-log-btn")) { btn.id = "webkitty-download-log-btn"; box.appendChild(btn); }
  } catch (e) {}
  if (stateEl) {"""
if old not in s:
    print('NOT FOUND'); raise SystemExit(1)
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
