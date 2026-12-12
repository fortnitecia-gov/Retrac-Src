import json, urllib.request
p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))

def dec(s):
    s = s.zfill((len(s) + 2) // 3 * 3)
    return int.from_bytes(bytes(int(s[i:i+3]) for i in range(0, len(s), 3)), "little")

base = "https://cloud-chunks-v3.retrac-cdn-mirror.com"
guid, grp = list(j["DataGroupList"].items())[0]
h = "%016X" % dec(j["ChunkHashList"][guid])
g_le = "%016X" % int.from_bytes(bytes.fromhex(guid)[:8], "little")
g_be = guid[:16]
secs = [("hashLE", h), ("guidLE", g_le), ("guidBE", g_be)]
tried = 0
for pref in ("ChunksV3", "ChunksV4", "Chunks", ""):
    for grp2 in {grp, grp.lstrip("0"), grp.lstrip("0").zfill(2)}:
        for name, sec in secs:
            for lc in (False, True):
                u = "%s/%s/%s/%s_%s.chunk" % (base, pref, grp2, sec.lower() if lc else sec, guid.lower() if lc else guid)
                u = u.replace("//", "/").replace("https:/", "https://")
                tried += 1
                try:
                    r = urllib.request.urlopen(urllib.request.Request(u, method="HEAD", headers={"User-Agent": "Retrac/4.9"}), timeout=12)
                    print("OK ", r.status, r.headers.get("Content-Length"), u)
                except Exception as e:
                    print("ERR", getattr(e, "code", "x"), u)
print("tried", tried)
