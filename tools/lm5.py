import json, urllib.request
p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))

def dec(s):
    s = s.zfill((len(s) + 2) // 3 * 3)
    bs = bytes(int(s[i:i+3]) for i in range(0, len(s), 3))
    return int.from_bytes(bs, "little")

base = "https://cloud-chunks-v3.retrac-cdn-mirror.com"
print("%-33s %-14s %-18s %s" % ("GUID", "group", "hash64", "size"))
for guid, grp in list(j["DataGroupList"].items())[:6]:
    h = dec(j["ChunkHashList"][guid])
    sz = dec(j["ChunkFilesizeList"][guid])
    print("%-33s %-14s %016X %d" % (guid, grp, h, sz))
    url = "%s/%s/%016X_%s.chunk" % (base, grp, h, guid)
    req = urllib.request.Request(url, method="HEAD", headers={"User-Agent": "Retrac/4.9"})
    try:
        r = urllib.request.urlopen(req, timeout=20)
        print("   HEAD OK", r.status, r.headers.get("Content-Length"), url)
    except Exception as e:
        print("   HEAD", getattr(e, "code", e), url)
