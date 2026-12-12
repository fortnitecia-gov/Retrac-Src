import json, urllib.request, zlib, hashlib, os

p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))
base = "https://cloud-chunks-v3.retrac-cdn-mirror.com"
out = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\rebuilt"
os.makedirs(out, exist_ok=True)

def dec(s):
    s = s.zfill((len(s) + 2) // 3 * 3)
    return bytes(int(s[i:i+3]) for i in range(0, len(s), 3))

def decint(s):
    return int.from_bytes(dec(s), "little")

cache = {}
def chunk(guid):
    if guid in cache:
        return cache[guid]
    grp = j["DataGroupList"][guid]
    h = "%016X" % decint(j["ChunkHashList"][guid])
    url = "%s/ChunksV3/%d/%s_%s.chunk" % (base, int(grp), h, guid)
    data = urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent": "Retrac/4.9"}), timeout=60).read()
    print("  dl %s %d bytes" % (guid[:8], len(data)))
    cache[guid] = data
    return data

for f in j["FileManifestList"]:
    name = f["Filename"]
    print("FILE", name, "expected sha1", dec(f["FileHash"]).hex())
    buf = bytearray()
    for part in f["FileChunkParts"]:
        data = chunk(part["Guid"])
        off = decint(part["Offset"])
        size = decint(part["Size"])
        piece = data[off:off+size]
        try:
            raw = zlib.decompress(piece)
        except Exception as e:
            raw = None
            print("   inflate fail at", part["Guid"][:8], e)
        if raw is None:
            print("   trying raw")
            raw = piece
        buf += raw
        print("   part %s off=%d size=%d -> raw %d" % (part["Guid"][:8], off, size, len(raw)))
    path = os.path.join(out, name)
    open(path, "wb").write(buf)
    print("   wrote", path, len(buf), "sha1", hashlib.sha1(buf).hexdigest(), "sha256", hashlib.sha256(buf).hexdigest())
