import pefile, struct, sys
path = r'C:\Program Files\Retrac Launcher\RetracService.exe'
pe = pefile.PE(path, fast_load=True)
base = pe.OPTIONAL_HEADER.ImageBase
data = pe.get_memory_mapped_image()
name = sys.argv[1] if len(sys.argv) > 1 else '.?AVWindowsAleaMachine@Anticheat@Service@@'
needle = name.encode()
off = data.find(needle)
print('type name off', hex(off))
if off < 0:
    sys.exit(1)
td = off - 16
print('td rva', hex(td), data[td:td+24].hex())
ptr = struct.pack('<Q', base + td)
locs = [i for i in range(0, len(data) - 8) if data[i:i+8] == ptr]
print('refs to td', [hex(x) for x in locs][:20])
cols = []
for l in locs:
    col = l - 12
    sig, off_, cdo = struct.unpack('<III', data[col:col+12])
    if sig == 1:
        cols.append(col)
        print('COL', hex(col), 'off', off_, 'cdo', cdo)
for col in cols:
    p = struct.pack('<Q', base + col)
    refs = [i for i in range(0, len(data) - 8) if data[i:i+8] == p]
    print('COL', hex(col), 'refs', [hex(r) for r in refs])
    for r in refs:
        vs = r + 8
        fns = []
        for k in range(16):
            f = struct.unpack('<Q', data[vs + k*8:vs + k*8 + 8])[0]
            fns.append(f)
            if f == 0:
                break
        print(' vtable', hex(vs), [hex(f) for f in fns])
