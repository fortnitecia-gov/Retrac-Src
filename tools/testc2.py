import json, urllib.request, zlib, hashlib, struct

p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))
base = "https://cloud-chunks-v3.retrac-cdn-mirror.com"
def decint(s):
    s = s.zfill((len(s) + 2) // 3 * 3)
    return int.from_bytes(bytes(int(s[i:i+3]) for i in range(0, len(s), 3)), "little")
guid = "B564501DAC630D0D124128AC2CBF0AA8"
h = "%016X" % decint(j["ChunkHashList"][guid])
url = "%s/ChunksV3/%d/%s_%s.chunk" % (base, int(j["DataGroupList"][guid]), h, guid)
data = urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent": "Retrac/4.9"}), timeout=60).read()
magic, ver, grp, sz = struct.unpack_from("<IIII", data, 0)
print("magic=%08X ver=%d group=%d size=%d len=%d" % (magic, ver, grp, sz, len(data)))
print("payload head:", data[32:96].hex())
print("payload ascii:", data[32:96])
print("last 32:", data[-32:].hex())
# scan offsets for zlib / raw deflate success producing 1048576 bytes
for off in range(0, 129):
    for wbits, tag in ((-15, "raw"), (15, "zlib"), (47, "gzip")):
        try:
            d = zlib.decompressobj(wbits)
            out = d.decompress(data[off:]) + d.flush()
            if len(out) > 100000:
                print("SUCCESS off=%d %s -> %d bytes" % (off, tag, len(out)))
        except Exception:
            pass
