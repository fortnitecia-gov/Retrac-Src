import re, os
base = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled" + "\\"

cmd_re = re.compile(r'^[a-z][a-z0-9_]*(?:\.[a-z][a-z0-9_]*)+$')
evt_re = re.compile(r'^[a-z][a-z0-9_]*(?::[a-z][a-z0-9_]+)+$')

for exe in ["Retrac.exe", "RetracService.exe"]:
    cmds, evts = set(), set()
    for line in open(base + exe + ".rva-strings.tsv", encoding="utf-8", errors="replace"):
        _, _, s = line.rstrip("\n").partition("\t")
        s = s.strip()
        if cmd_re.match(s):
            cmds.add(s)
        elif evt_re.match(s):
            evts.add(s)
    with open(base + exe + ".commands.txt", "w", encoding="utf-8") as f:
        f.write("\n".join(sorted(cmds)))
    with open(base + exe + ".events.txt", "w", encoding="utf-8") as f:
        f.write("\n".join(sorted(evts)))
    print("=" * 30, exe, "commands:", len(cmds))
    print("\n".join(sorted(cmds)))
    print("-" * 30, exe, "events:", len(evts))
    print("\n".join(sorted(evts)))
PY = None
