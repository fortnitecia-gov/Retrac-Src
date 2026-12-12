import pefile, struct
path = r"C:\Program Files\Retrac Launcher\Retrac.exe"
data = open(path,"rb").read()
pe = pefile.PE(data=data)
base = pe.OPTIONAL_HEADER.ImageBase
def off2rva(o):
    try: return pe.get_rva_from_offset(o)
    except: return None
def rva2off(r): return pe.get_offset_from_rva(r)

print("=== all 64-bit pointers into 0x331000-0x334000 ===")
hits=[]
for i in range(0, len(data)-8):
    v=struct.unpack_from("<Q", data, i)[0]
    if base+0x330000 <= v < base+0x334000:
        hits.append((i, v-base))
print("count", len(hits))
for o,t in hits[:200]:
    print("off=%08X rva=%s -> %08X %r" % (o, ("%08X"%off2rva(o) if off2rva(o) is not None else "-"), t, data[rva2off(t):rva2off(t)+60].decode('utf-16le','replace').split('\x00')[0]))
