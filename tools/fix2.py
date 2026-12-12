import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\afterglow.js")
s = p.read_text(encoding='utf-8')
old = """const FIRMWARE = {
  "14.02": {
    anchor:    0xE6C30,   /* the lock the leak hands us */
    swap_rbp:  0xA80F68,  /* MOV RSP,[RDI+0x38]; POP RBP; (RET) */
    prison0:   0x111FA18,
    rootvnode: 0x2136E90,
    padding:   0x0B3A300, /* fake-ops staging; no read or write lands here */
    ghKmem:    0x4668D0,  /* GoldHEN's unsigned-kmem patch, one blob per firmware */
  },
  "14.00": {
    anchor:    0x00e6c60,   /* the lock the leak hands us */
    swap_rbp:  0x0a80f68,   /* MOV RSP,[RDI+0x38]; POP RBP; (RET) */
    prison0:   0x0111fa18,
    rootvnode: 0x02136e90,
    padding:   0x0b3a300,   /* fake-ops staging; no read or write lands here */
    ghKmem:    0x04668d0,   /* GoldHEN's unsigned-kmem patch, one blob per firmware */
  },
  "13.52": {
    anchor:    0x00e6c60,   /* same function, same place */
    swap_rbp:  0x0a80cb8,   /* same epilogue, different address */
    prison0:   0x0111fa18,
    rootvnode: 0x02136e90,
    padding:   0x0b3a300,
    ghKmem:    0x04668a0,   /* GoldHEN patchset-1352.bin start 0x1ef4a0 */
  },
};"""
new = """const FIRMWARE = {
  "14.04": {
    anchor:    0x00e6c30,   /* the lock the leak hands us */
    swap_rbp:  0x0a81418,   /* MOV RSP,[RDI+0x38]; POP RBP; (RET) -- 14.04 */
    prison0:   0x0111fa18,
    rootvnode: 0x02136e90,
    padding:   0x0b3a258,   /* fake-ops staging; 14.04 uses 0xb3a258 */
    ghKmem:    0x0466920,   /* 14.04 kpatch start (dump-verified in 1404test project) */
  },
  "14.02": {
    anchor:    0xE6C30,   /* the lock the leak hands us */
    swap_rbp:  0xA80F68,  /* MOV RSP,[RDI+0x38]; POP RBP; (RET) */
    prison0:   0x111FA18,
    rootvnode: 0x2136E90,
    padding:   0x0B3A300, /* fake-ops staging; no read or write lands here */
    ghKmem:    0x4668D0,  /* GoldHEN's unsigned-kmem patch, one blob per firmware */
  },
  "14.00": {
    anchor:    0x00e6c60,   /* the lock the leak hands us */
    swap_rbp:  0x0a80f68,   /* MOV RSP,[RDI+0x38]; POP RBP; (RET) */
    prison0:   0x0111fa18,
    rootvnode: 0x02136e90,
    padding:   0x0b3a300,   /* fake-ops staging; no read or write lands here */
    ghKmem:    0x04668d0,   /* GoldHEN's unsigned-kmem patch, one blob per firmware */
  },
  "13.52": {
    anchor:    0x00e6c60,   /* same function, same place */
    swap_rbp:  0x0a80cb8,   /* same epilogue, different address */
    prison0:   0x0111fa18,
    rootvnode: 0x02136e90,
    padding:   0x0b3a300,
    ghKmem:    0x04668a0,   /* GoldHEN patchset-1352.bin start 0x1ef4a0 */
  },
};"""
if old not in s:
    print('NOT FOUND')
    raise SystemExit(1)
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
