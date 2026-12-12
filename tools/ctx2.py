import re
d = open(r"C:\Program Files\Retrac Launcher\Retrac.exe", "rb").read()
needle = b"https://cloud-chunks-v3.retrac-cdn-mirror.com"
i = d.find(needle)
print("offset:", hex(i))
def dump_ascii(a, b):
    seg = d[a:b]
    for m in re.finditer(rb"[\x20-\x7e]{4,}", seg):
        print("  %08X %r" % (a + m.start(), m.group().decode()))
def dump_utf16(a, b, minlen=6):
    seg = d[a:b]
    for m in re.finditer(rb"(?:[\x20-\x7e]\x00){%d,}" % minlen, seg):
        print("  %08X W %r" % (a + m.start(), m.group().decode("utf-16le")))
print("--- ascii around ---")
dump_ascii(max(0, i-1200), i+1400)
print("--- utf16 around ---")
dump_utf16(max(0, i-1600), i+1600)
j = d.find(b"{}/{:02}/{:016X}_{}.chunk")
print("template off:", hex(j) if j > 0 else None)
if j > 0:
    print("--- ascii around template ---")
    dump_ascii(j-800, j+800)
