import json, urllib.request, zlib, lzma, hashlib

p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))
base = "https://cloud-chunks-v3.retrac-cdn-mirror.com"

def decint(s):
    s = s.zfill((len(s) + 2) // 3 * 3)
    return int.from_bytes(bytes(int(s[i:i+3]) for i in range(0, len(s), 3)), "little")

guid = "B564501DAC630D0D124128AC2CBF0AA8"
grp = j["DataGroupList"][guid]
h = "%016X" % decint(j["ChunkHashList"][guid])
url = "%s/ChunksV3/%d/%s_%s.chunk" % (base, int(grp), h, guid)
data = urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent": "Retrac/4.9"}), timeout=60).read()
print("bytes", len(data))
print("head hex", data[:32].hex())
print("head ascii", data[:32])
for name, fn in [
    ("zlib", lambda d: zlib.decompress(d)),
    ("deflate-15", lambda d: zlib.decompressobj(-15).decompress(d)),
    ("deflate-15+", lambda d: zlib.decompressobj(-15).decompress(d) + zlib.decompressobj(-15).flush()),
    ("lzma", lambda d: lzma.decompress(d)),
    ("lzma_raw", lambda d: lzma.decompress(d, format=lzma.FORMAT_RAW, filters=[{"id": lzma.FILTER_LZMA1, "preset": 6}])),
]:
    try:
        r = fn(data)
        print(name, "OK", len(r), hashlib.sha256(r).hexdigest()[:16], r[:16])
    except Exception as e:
        print(name, "fail", e)
# try raw deflate with partial
try:
    do = zlib.decompressobj(-15)
    out = do.decompress(data)
    print("raw out", len(out), "unused", len(do.unused_data), "eof", do.eof)
except Exception as e:
    print("raw err", e)
