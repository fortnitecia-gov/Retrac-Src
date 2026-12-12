import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\afterglow.js")
lines = p.read_text(encoding='utf-8').splitlines()
# insert after line containing const FIRMWARE = {
out=[]
inserted=False
for i,l in enumerate(lines):
    out.append(l)
    if (not inserted) and l.strip() == 'const FIRMWARE = {':
        out.extend([
            '  "14.04": {',
            '    anchor:    0x00e6c30,   /* the lock the leak hands us */',
            '    swap_rbp:  0x0a81418,   /* MOV RSP,[RDI+0x38]; POP RBP; (RET) -- 14.04 */',
            '    prison0:   0x0111fa18,',
            '    rootvnode: 0x02136e90,',
            '    padding:   0x0b3a258,   /* fake-ops staging; 14.04 uses 0xb3a258 */',
            '    ghKmem:    0x0466920,   /* 14.04 kpatch start (dump-verified in 1404test project) */',
            '  },',
        ])
        inserted=True
p.write_text('\n'.join(out) + ('\n' if p.read_text(encoding="utf-8").endswith('\n') else ''), encoding='utf-8')
print('ok', inserted)
