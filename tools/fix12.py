import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\afterglow.js")
s = p.read_text(encoding='utf-8')
old = """const TUNE = {
  sprays: 126,   /* a hard floor, one short of it never lands */
  object: 104,   /* sprayed object, falls into the 128 byte zone */
  window: 0x4000,
  entries: 420,
  stride: 0x90,
  seed: 45,
  spare: 8,
  batch: 60,     /* setsockopt per rop entry */
  ceiling: 63,   /* how far up to look for a free unit */
};"""
new = """const TUNE = {
  sprays: 126,   /* a hard floor, one short of it never lands */
  object: 104,   /* sprayed object, falls into the 128 byte zone */
  window: 0x4000,
  entries: 420,
  stride: 0x90,
  seed: 45,
  spare: 8,
  batch: 60,     /* setsockopt per rop entry */
  ceiling: 63,   /* how far up to look for a free unit */
};
/* URL overrides for 14.04/field debugging (e.g. ?ag_seed=20&ag_spare=2&ag_sprays=126) */
try {
  const _q = new URLSearchParams(location.search);
  for (const [k, def] of [["ag_sprays","sprays"],["ag_object","object"],["ag_seed","seed"],["ag_spare","spare"],["ag_ceiling","ceiling"],["ag_batch","batch"]]) {
    const v = parseInt(_q.get(k) || "", 10);
    if (Number.isFinite(v) && v > 0) TUNE[def] = v;
  }
} catch (e) {}"""
if old not in s:
    print('NOT FOUND'); raise SystemExit(1)
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
