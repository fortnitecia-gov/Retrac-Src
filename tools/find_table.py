import struct, re, pefile, os
path = r"C:\Program Files\Retrac Launcher\Retrac.exe"
data = open(path, "rb").read()
pe = pefile.PE(data=data)

# asset path RVAs from the wide strings (re-extract in order)
paths = []
for m in re.finditer(rb"(?:[\x20-\x7e]\x00){4,}", data):
    s = m.group().decode("utf-16le", "replace")
    if s.startswith("/") and ("." in s.split("/")[-1]) and ("/assets/" in s or s.count("/")>=1) and not s.startswith("//"):
        try:
            rva = pe.get_rva_from_offset(m.start())
        except Exception:
            continue
        # filter to the embedded asset table region
        if 0x331000 <= rva <= 0x333100:
            paths.append((rva, s))

print("paths in table:", len(paths))
for rva, s in paths:
    print("%08X %s" % (rva, s))

# scan for 32-bit LE occurrences of each path RVA
locs = {}
for rva, s in paths:
    pat = struct.pack("<I", rva)
    idxs = [i for i in range(len(data)) if False]  # placeholder
    idx = 0
    found = []
    while True:
        j = data.find(pat, idx)
        if j < 0:
            break
        found.append(j)
        idx = j + 1
    locs[rva] = found

print("\n=== pointer occurrences ===")
for rva, s in paths[:8]:
    print("%08X %-45s -> file offsets %s" % (rva, s, [hex(x) for x in locs[rva][:10]]))

# Build pointer-table clusters: file offsets where path pointer appears
allptr = []
for rva, s in paths:
    for off in locs[rva]:
        allptr.append((off, rva, s))
allptr.sort()
print("\n=== sorted pointer sites (first 80) ===")
for off, rva, s in allptr[:80]:
    # read surrounding 40 bytes as words
    seg = data[off-8:off+16]
    words = [struct.unpack_from("<I", seg, k)[0] for k in range(0, min(len(seg),24), 4)]
    try:
        frva = pe.get_rva_from_offset(off)
    except Exception:
        frva = None
    print("off=%08X rva=%s target=%08X %-40s around=%s" % (off, ("%08X"%frva if frva else "-"), rva, s, " ".join("%08X"%w for w in words)))
PY = None
