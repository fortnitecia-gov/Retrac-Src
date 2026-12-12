import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\jb.js")
s = p.read_text(encoding='utf-8')
old = """  if (SHOW_LOG && outEl) {
    outEl.textContent =
      lines.join("\\n");

    scrollEl.scrollTop =
      scrollEl.scrollHeight;
  }"""
new = """  persistExploitLog();

  if (SHOW_LOG && outEl) {
    outEl.textContent =
      lines.join("\\n");

    scrollEl.scrollTop =
      scrollEl.scrollHeight;
  }"""
if old not in s:
    print('NOT FOUND'); raise SystemExit(1)
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
