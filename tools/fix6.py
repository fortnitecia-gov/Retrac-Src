import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\afterglow.js")
s = p.read_text(encoding='utf-8')
old = '''const PATCH_TABLE = {
  "14.02": [
  [0x0000acd,"eb",       "bcopy"],
  [0x2BDA9D, "eb",       "bzero"],
  [0x2BDAE1, "eb",       "pagezero"],
  [0x2BDB5D, "eb",       "memcpy"],
  [0x2BDBA1, "eb",       "pagecopy"],
  [0x2BDD4D, "eb",       "copyin"],
  [0x2BE1FD, "eb",       "copyinstr"],
  [0x2BE2CD, "eb",       "copystr"],
  [0x1B7C63, "eb04",     "dlsym, first check"],
  [0x1B7C73, "eb04",     "dlsym, second check"],
  [0x1B7C93, "90e9",     "dlsym, nop and jump"],
  [0x1B7724, "90e9",     "load_prx"],
  [0x1B7CD8, "90e93c01", "dlsym, open it to every caller"],
  [0x628B04, "eb00",     "self verification"],
  [0x6293EF, "eb00",     "delayed panic on suspend"],
  ],'''
new = '''const PATCH_TABLE = {
  "14.04": [
  [0x0000acd, "eb",       "bcopy"],
  [0x02bda0d, "eb",       "bzero"],
  [0x02bda51, "eb",       "pagezero"],
  [0x02bdacd, "eb",       "memcpy"],
  [0x02bdb11, "eb",       "pagecopy"],
  [0x02bdb93, "eb",       "word-zero (new in 14.04)"],
  [0x02be16d, "eb",       "copyinstr"],
  [0x02be23d, "eb",       "copystr"],
  [0x02be3ad, "eb",       "copyout (new in 14.04)"],
  [0x01b7c62, "90e9",     "dlsym, first check (JNE near)"],
  [0x01b7c70, "90e9",     "dlsym, second check (JNE near)"],
  [0x01b7694, "90e9",     "load_prx (JE, validates 0x3b35c0)"],
  [0x01b7caf, "90e90000", "dlsym, open it to every caller"],
  [0x0628ac4, "eb00",     "self verification"],
  [0x06293af, "eb00",     "delayed panic on suspend"],
  ],
  "14.02": [
  [0x0000acd,"eb",       "bcopy"],
  [0x2BDA9D, "eb",       "bzero"],
  [0x2BDAE1, "eb",       "pagezero"],
  [0x2BDB5D, "eb",       "memcpy"],
  [0x2BDBA1, "eb",       "pagecopy"],
  [0x2BDD4D, "eb",       "copyin"],
  [0x2BE1FD, "eb",       "copyinstr"],
  [0x2BE2CD, "eb",       "copystr"],
  [0x1B7C63, "eb04",     "dlsym, first check"],
  [0x1B7C73, "eb04",     "dlsym, second check"],
  [0x1B7C93, "90e9",     "dlsym, nop and jump"],
  [0x1B7724, "90e9",     "load_prx"],
  [0x1B7CD8, "90e93c01", "dlsym, open it to every caller"],
  [0x628B04, "eb00",     "self verification"],
  [0x6293EF, "eb00",     "delayed panic on suspend"],
  ],'''
if old not in s:
    print('NOT FOUND'); raise SystemExit(1)
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
