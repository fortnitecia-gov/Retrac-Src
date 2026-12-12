import pefile, re, os, json, gzip
base = r"C:\Program Files\Retrac Launcher" + "\\"
out = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled"

def strings_with_rva(path, minlen=5):
    pe = pefile.PE(path)
    data = open(path, "rb").read()
    res = []
    for m in re.finditer(rb"[\x20-\x7e]{%d,}" % minlen, data):
        rva = None
        try:
            rva = pe.get_rva_from_offset(m.start())
        except Exception:
            pass
        res.append((rva, m.group().decode("latin1")))
    return res

for name in ["Retrac.exe", "RetracService.exe", "Uninstall.exe"]:
    path = base + name
    ss = strings_with_rva(path)
    with open(os.path.join(out, name + ".rva-strings.tsv"), "w", encoding="utf-8") as f:
        for rva, s in ss:
            f.write(("%08X\t%s\n" % (rva, s)) if rva is not None else ("-\t%s\n" % s))
    print(name, len(ss))

# Project RTTI only
for name in ["Retrac.exe", "RetracService.exe"]:
    txt = open(os.path.join(out, name + ".strings.txt"), encoding="utf-8", errors="replace").read().splitlines()
    rtti = sorted({s for s in txt if s.startswith(".?A") and not any(x in s for x in [
        "@std@@", "spdlog", "WRL@Microsoft", "nlohmann", "json_abi", "fmt@@", "std@@", "Microsoft" ])})
    with open(os.path.join(out, name + ".rtti-project.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(rtti))
    print(name, "project rtti", len(rtti))

# Manifest
mp = r"C:\Program Files\Retrac\.retrac\installed.manifest.gz"
try:
    raw = open(mp, "rb").read()
    print("manifest bytes", len(raw), raw[:8].hex())
    try:
        dec = gzip.decompress(raw)
    except Exception:
        import zlib
        dec = zlib.decompress(raw, 16 + zlib.MAX_WBITS)
    print("manifest decompressed", len(dec), dec[:400])
    open(os.path.join(out, "installed.manifest.json"), "wb").write(dec)
except Exception as e:
    print("manifest error", e)
PY = None
