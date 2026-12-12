import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\includes\caches\manifest\140x.manifest")
s = p.read_text(encoding='utf-8')
old = "../../../src/kpatches/1400.bin"
if old not in s:
    print('not found')
else:
    s = s.replace(old, old + "\n../../../src/kpatches/1404.bin\n../../../includes/payloads/HEN/hen1404.bin")
    s = s.replace("# v4", "# v5", 1)
    p.write_text(s, encoding='utf-8')
    print('ok')
