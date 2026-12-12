import re
p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\resources\Retrac.exe\RT_RCDATA_1006_1033.bin"
js = open(p, encoding='utf-8', errors='replace').read()
for fn in ['xi','kt','za','ls','cs','Uf','ch','zE','$D','YD','KD','XD','WD','PE','ZD','QD','JD','eL','tL']:
    names = set(re.findall(re.escape(fn) + r'\(\s*["\']([a-z0-9_.:]+)["\']', js))
    if names:
        print(f"### {fn}: {sorted(names)}")
# find definition of xi
for m in list(re.finditer(r'(?:const|let|var|function)\s+xi\b', js))[:3]:
    print("\n--- xi def ---\n", js[m.start():m.start()+1500])
# service request command ids maybe transmitted via socket
for m in list(re.finditer(r'PD\b', js))[:6]:
    print("\n--- PD use ---\n", js[max(0,m.start()-300):m.start()+400])
# socket api
for m in list(re.finditer(r'socket\.status', js))[:2]:
    print("\n--- socket ---\n", js[max(0,m.start()-1200):m.start()+800])
# all quoted strings that look like service commands used in switch statements
print("\n### likely service commands (kebab/snake ids)")
ids = sorted(set(re.findall(r'["\']((?:hello|prepare_game_folder|ensure_anticheat|update_launcher|apply_launcher_update|download\.[a-z_]+|[a-z_]+_(?:folder|launcher|anticheat|update|state|status|game|session|settings|install|uninstall|cancel|pause|resume|folder))["\']', js)))
for i in ids: print(i)
PY = None
