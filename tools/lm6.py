import json, urllib.request, itertools
p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))

def dec(s):
    s = s.zfill((len(s) + 2) // 3 * 3)
    return int.from_bytes(bytes(int(s[i:i+3]) for i in range(0, len(s), 3)), "little")

guids = list(j["DataGroupList"].items())[:3]
base = "https://cloud-chunks-v3.retrac-cdn-mirror.com"
combos = []
for guid, grp in guids:
    h = "%016X" % dec(j["ChunkHashList"][guid])
    g0 = "%016X" % int.from_bytes(bytes.fromhex(guid)[:8], "little")
    g0b = guid[:16]
    for grp2 in (grp, grp.lstrip("0"), grp.lstrip("0").zfill(2)):
        for second in (h, g0, g0b):
            for first in ("", ):
                u = "%s/%s/%s_%s.chunk" % (base, grp2, second, guid)
                combos.append(u)
seen = set()
for u in combos:
    if u in seen:
        continue
    seen.add(u)
    try:
        r = urllib.request.urlopen(urllib.request.Request(u, method="HEAD", headers={"User-Agent": "Retrac/4.9"}), timeout=15)
        print("OK ", r.status, r.headers.get("Content-Length"), u)
    except Exception as e:
        code = getattr(e, "code", str(e))
        print("ERR", code, u)
