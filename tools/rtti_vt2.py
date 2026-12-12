import pefile, struct, sys
path = r'C:\Program Files\Retrac Launcher\RetracService.exe'
pe = pefile.PE(path, fast_load=True)
base = pe.OPTIONAL_HEADER.ImageBase
data = pe.get_memory_mapped_image()
name = sys.argv[1] if len(sys.argv) > 1 else '.?AVWindowsAleaMachine@Anticheat@Service@@'
off = data.find(name.encode())
print('type name rva', hex(off))
td = off - 16
for label, pat in [('abs', struct.pack('<Q', base + td)), ('rva', struct.pack('<I', td))]:
    locs = [i for i in range(0, len(data) - len(pat)) if data[i:i+len(pat)] == pat]
    print(label, 'refs', [hex(x) for x in locs][:20])
    cols = []
    for l in locs:
        for delta in range(-20, 21, 4):
            col = l + delta
            if col < 0 or col + 12 > len(data):
                continue
            sig, off_, cdo = struct.unpack('<III', data[col:col+12])
            if sig == 1 and 0 < off_ < 0x1000:
                cols.append(col)
    for col in cols:
        p = struct.pack('<Q', base + col)
        refs = [i for i in range(0, len(data) - 8) if data[i:i+8] == p]
        print(' COL? ', hex(col), 'refs', [hex(r) for r in refs][:10])
        for r in refs:
            vs = r + 8
            fns = []
            for k in range(16):
                f = struct.unpack('<Q', data[vs + k*8:vs + k*8 + 8])[0]
                fns.append(f)
                if f == 0:
                    break
            print('  vtable', hex(vs), [hex(f) for f in fns])
