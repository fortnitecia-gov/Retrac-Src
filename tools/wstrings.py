import re, os, pefile
path = r"C:\Program Files\Retrac Launcher\Retrac.exe"
out = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\Retrac.exe.wstrings.txt"
data = open(path, "rb").read()
pe = pefile.PE(data=data)
rows = []
# UTF-16LE printable runs
for m in re.finditer(rb"(?:[\x20-\x7e]\x00){4,}", data):
    s = m.group().decode("utf-16le", "replace")
    try:
        rva = pe.get_rva_from_offset(m.start())
    except Exception:
        rva = None
    rows.append((rva, s))
with open(out, "w", encoding="utf-8") as f:
    for rva, s in rows:
        f.write(("%08X\t%s\n" % (rva, s)) if rva is not None else ("-\t%s\n" % s))
print("wstrings", len(rows))
print("=== asset-like wide strings ===")
seen = set()
for rva, s in rows:
    if any(k in s for k in [".woff2", "/assets/", ".webp", ".png", ".avif", ".jpg", ".css", ".js", "index.html", "RCDATA", "_1033"]):
        if s not in seen:
            seen.add(s)
            print(("%08X" % rva if rva is not None else "-"), s)
PY = None
