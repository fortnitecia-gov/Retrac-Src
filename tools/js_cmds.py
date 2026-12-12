import re, collections
p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\resources\Retrac.exe\RT_RCDATA_1006_1033.bin"
js = open(p, encoding='utf-8', errors='replace').read()
# command-like literals
cmds = collections.Counter()
for m in re.finditer(r'["\']([a-z][a-z0-9_]*(?:\.[a-z][a-z0-9_]*)+)["\']', js):
    cmds[m.group(1)] += 1
print("### dotted command-like strings")
for k, v in sorted(cmds.items()):
    print(f"{v:4} {k}")
print("\n### route-like strings")
routes = sorted(set(re.findall(r'["\'`]/(?:app|auth|launch|settings|compete|player|store|news|tournament)[^"\'`]{0,100}', js)))
for r in routes: print(r)
print("\n### absolute asset refs")
assets = sorted(set(re.findall(r'["\'`](/[A-Za-z0-9_@%.\-/]{2,120}\.(?:png|jpg|jpeg|webp|avif|svg|woff2?|ttf|otf|mp3|mp4|webm|json|css|js))', js)))
for a in assets: print(a)
print("\n### service.like calls / known commands contexts")
for cmd in ['service.request','service.status','prepare_launch','get_install_options','move_install','change_profile_settings','settings.get','settings.set','session.login','session.logout','session.get','legacy.status','legacy.remove','window.close','window.minimize','app.version','browser.open_link','download.','install','uninstall','launcher.developer_panel','launcher_update']:
    for m in list(re.finditer(re.escape('"'+cmd), js))[:1]:
        s = max(0, m.start()-150); e = min(len(js), m.start()+250)
        print(f"\n-- {cmd} --\n", js[s:e].replace('\n',' '))
PY = None
