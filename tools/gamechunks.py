import json, urllib.request

m = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\installed.manifest.json"
raw = open(m, encoding="utf-8").read()
j = json.loads(raw[raw.index("{"):])

def decint(s):
    s2 = s.zfill((len(s) + 2) // 3 * 3)
    return int.from_bytes(bytes(int(s2[i:i+3]) for i in range(0, len(s2), 3)), "little")

base = "https://cloud-chunks-v3.retrac-cdn-mirror.com"
for guid, grp in list(j["DataGroupList"].items())[:4]:
    h = "%016X" % decint(j["ChunkHashList"][guid])
    sz = decint(j["ChunkFilesizeList"][guid])
    url = "%s/ChunksV3/%d/%s_%s.chunk" % (base, int(grp), h, guid)
    try:
        r = urllib.request.urlopen(urllib.request.Request(url, method="HEAD", headers={"User-Agent": "Retrac/4.9"}), timeout=20)
        print("OK", r.status, r.headers.get("Content-Length"), "manifest_size", sz, url)
    except Exception as e:
        print("ERR", getattr(e, "code", e), url)
