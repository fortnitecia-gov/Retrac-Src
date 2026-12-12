import re, json, os
p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\resources\Retrac.exe\RT_RCDATA_1006_1033.bin"
js = open(p, encoding='utf-8', errors='replace').read()
print("bytes", len(js))
# native host bridge context
for m in re.finditer(r'__RETRAC_NATIVE__', js):
    s = max(0, m.start()-600); e = min(len(js), m.end()+1200)
    print("\n--- bridge context ---\n", js[s:e])
# invocation helper and call sites
for pat in [r'\.invoke\(', r'\bls\(', r'\bcs\(', r'\bpl\(']:
    print("\n###", pat, len(re.findall(pat, js)))
# string literals
lits = re.findall(r'"((?:\\.|[^"\\]){2,200})"|\'((?:\\.|[^\'\\]){2,200})\'|`((?:\\.|[^`\\]){2,200})`', js)
strings = set()
for a,b,c in lits:
    v = a or b or c
    strings.add(v)
print("unique string literals", len(strings))
urls = sorted({s for s in strings if 'http' in s or 'retr.ac' in s or 'retrac.site' in s or '.cdn' in s})
print("\n### URLs")
for u in urls: print(u[:300])
keys = ['invoke','command','get_','set_','ensure_','update_','apply_','launch','download','install','uninstall','login','logout','auth','session','account','game','window','settings','version','stream','asset','aleas','alea','anticheat','legacy','handover','pipe','service']
cand = sorted({s for s in strings if any(k in s.lower() for k in keys) and len(s) < 80 and ' ' not in s})
print("\n### command-like strings")
for s in cand: print(s)
PY = None
