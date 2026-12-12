import re
w = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\Retrac.exe.wstrings.txt"
lines = open(w, encoding="utf-8", errors="replace").read().splitlines()
parsed = []
for i, l in enumerate(lines):
    m = re.match(r"^([0-9A-Fa-f]{8})\t(.*)$", l)
    if m:
        parsed.append((int(m.group(1), 16), m.group(2), i))
d = open(r"C:\Program Files\Retrac Launcher\Retrac.exe", "rb").read()

def decode_at(off):
    out = []
    while off + 1 < len(d):
        ch = d[off] | (d[off+1] << 8)
        if ch == 0 or ch > 0x7F:
            break
        out.append(chr(ch))
        off += 2
    return "".join(out)

targets = [b"cloud-chunks-v3", b".chunk", b"Mirrors", b"AleaService", b"launcher-service"]
for t in targets:
    print("=" * 20, t.decode())
    tx = t.decode()
    idxs = [i for i, l in enumerate(lines) if tx in l]
    for i in idxs[:3]:
        print("  line", i+1, ":", lines[i][:160])
        if parsed:
            # find nearest parsed offset
            off = None
            for o, s, li in parsed:
                if li <= i:
                    off = o
                else:
                    break
            if off:
                print("   nearby wide:", repr(decode_at(off + 4000))[:0])
# Find the rdata neighborhood of the chunk template
low = d.find(b"c\x00l\x00o\x00u\x00d\x00-\x00c\x00h\x00u\x00n\x00k\x00s")
print("cloud-chunks wide offset:", hex(low) if low > 0 else None)
if low > 0:
    start = low - 1500
    # dump continuous ASCII from nearby wide strings
    j = start
    while j < low + 2500:
        s = decode_at(j)
        if s:
            print(hex(j), repr(s))
            j += len(s) * 2
        j += 2
