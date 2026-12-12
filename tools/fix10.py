import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\index.html")
s = p.read_text(encoding='utf-8')
old = "WebKitty is a user-friendly, feature-rich PS4 exploit host for 4.50-5.07 & 6.70 - 14.02."
new = "WebKitty is a user-friendly, feature-rich PS4 exploit host for 4.50-5.07 & 6.70 - 14.04."
if old not in s:
    print('not found')
else:
    p.write_text(s.replace(old,new), encoding='utf-8')
    print('ok', s.count(old))
