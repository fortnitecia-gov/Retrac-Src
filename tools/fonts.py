import os, re
from fontTools.ttLib import TTFont
d = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\resources\Retrac.exe"

css = open(os.path.join(d, "RT_RCDATA_1007_1033.bin"), encoding="utf-8", errors="replace").read()

print("=== @font-face src refs ===")
for m in re.finditer(r'@font-face\{(.*?)\}', css):
    body = m.group(1)
    fam = re.search(r'font-family:([^;]+)', body)
    src = re.search(r'url\(([^)]+)\)', body)
    wght = re.search(r'font-weight:([^;]+)', body)
    style = re.search(r'font-style:([^;]+)', body)
    print(f"family={fam.group(1) if fam else '?'} weight={wght.group(1) if wght else '?'} style={style.group(1) if style else '?'} src={src.group(1) if src else '?'}")

print("\n=== font resource internal names ===")
for i in range(1000, 1022):
    p = os.path.join(d, f"RT_RCDATA_{i}_1033.bin")
    try:
        f = TTFont(p)
        name = f["name"]
        fam = name.getDebugName(1)
        sub = name.getDebugName(2)
        full = name.getDebugName(4)
        ps = name.getDebugName(6)
        print(f"{i}: family={fam!r} sub={sub!r} full={full!r} ps={ps!r}")
    except Exception as e:
        print(f"{i}: ERROR {e}")
PY = None
