import re, json
w = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\Retrac.exe.wstrings.txt"
lines = open(w, encoding="utf-8", errors="replace").read().splitlines()
out = []
started = False
for l in lines:
    m = re.match(r"^([0-9A-Fa-f]{8})\t(.*)$", l)
    if not m:
        continue
    off = int(m.group(1), 16)
    txt = m.group(2)
    if 0x334F00 <= off <= 0x336600:
        out.append(txt)
open(r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\bootstrap.js", "w", encoding="utf-8").write("\n".join(out))
print("lines", len(out), "chars", sum(len(x) for x in out))
print("\n".join(out[:40]))
