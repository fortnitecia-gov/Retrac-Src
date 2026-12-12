import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\jb.js")
s = p.read_text(encoding='utf-8')
old = """function finishUI(ok, ran) {
  if (SHOW_LOG || !document.body) return;
  const m = document.getElementById("state");
  if (m)
    m.textContent = ok
      ? "DONE"
      : ran
        ? "Restart your console"
        : "Refresh the page and run again";
  document.body.classList.add(ok ? "done" : "fail");
  if (ok) window.jailbreakSuccess();
}"""
new = """function finishUI(ok, ran) {
  try { persistExploitLog(); postExploitLog({ reset: true, text: lines.join("\\n") }); } catch (e) {}
  if (document.body && !document.getElementById("webkitty-download-log-btn")) {
    try {
      const btn = document.createElement("button");
      btn.id = "webkitty-download-log-btn";
      btn.textContent = "Download exploit log";
      btn.style.cssText = "margin:8px;padding:8px 12px;border-radius:8px;background:#1d4ed8;color:#fff;border:none;";
      btn.onclick = downloadExploitLog;
      (document.getElementById("console") || document.body).appendChild(btn);
    } catch (e) {}
  }
  if (SHOW_LOG || !document.body) return;
  const m = document.getElementById("state");
  if (m)
    m.textContent = ok
      ? "DONE"
      : ran
        ? "Restart your console"
        : "Refresh the page and run again";
  document.body.classList.add(ok ? "done" : "fail");
  if (ok) window.jailbreakSuccess();
}"""
if old not in s:
    print('NOT FOUND'); raise SystemExit(1)
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
