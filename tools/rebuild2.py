import json, urllib.request, zlib, hashlib, os

p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))
base = "https://cloud-chunks-v3.retrac-cdn-mirror.com"
out = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\rebuilt"
os.makedirs(out, exist_ok=True)

def decbytes(s):
    s = s.zfill((len(s) + 2) // 3 * 3)
    return bytes(int(s[i:i+3]) for i in range(0, len(s), 3))

def decint(s):
    return int.from_bytes(decbytes(s), "little")

def inflate_auto(data):
    for off in range(0, 256):
        try:
            d = zlib.decompressobj(15)
            out = d.decompress(data[off:]) + d.flush()
            if len(out) >= 1024:
                return off, out
        except Exception:
            pass
    raise RuntimeError("no zlib stream")

cache = {}
def chunk(guid):
    if guid not in cache:
        grp = j["DataGroupList"][guid]
        h = "%016X" % decint(j["ChunkHashList"][guid])
        url = "%s/ChunksV3/%d/%s_%s.chunk" % (base, int(grp), h, guid)
        raw = urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent": "Retrac/4.9"}), timeout=90).read()
        off, plain = inflate_auto(raw)
        print("  %s: cdn=%d zlib@%d plain=%d" % (guid[:8], len(raw), off, len(plain)))
        cache[guid] = plain
    return cache[guid]

for f in j["FileManifestList"]:
    name = f["Filename"]
    want = decbytes(f["FileHash"]).hex()
    buf = bytearray()
    for part in f["FileChunkParts"]:
        plain = chunk(part["Guid"])
        off, size = decint(part["Offset"]), decint(part["Size"])
        buf += plain[off:off+size]
    path = os.path.join(out, name)
    open(path, "wb").write(buf)
    got = hashlib.sha1(buf).hexdigest()
    print("%s len=%d sha1=%s match=%s" % (name, len(buf), got, got == want))
