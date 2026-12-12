import json, os
m = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\installed.manifest.json"
raw = open(m, encoding="utf-8").read()
# wrapper
print("head:", raw[:120].replace("\n", " "))
body = raw[raw.index("{"):]
j = json.loads(body)
print("keys:", list(j.keys())[:40])
print("AppNameString:", j.get("AppNameString"), "BuildVersion:", j.get("BuildVersionString"))
cf = j.get("ChunkFilesizeList") or {}
fm = j.get("FileManifestList") or []
print("chunks:", len(cf), "files:", len(fm))
print("sample chunk sizes:", list(cf.items())[:5])
# find a real file to compare
root = r"C:\Program Files\Retrac"
tested = 0
for f in fm:
    name = f.get("Filename", "")
    parts = f.get("FileChunkParts", [])
    if not parts or len(parts) > 1:
        continue
    ondisk = os.path.join(root, name.replace("/", "\\"))
    if not os.path.isfile(ondisk):
        continue
    real = os.path.getsize(ondisk)
    s = int(parts[0].get("Size", "0"))
    print("cmp: %-60s disk=%d manifestsize=%s ratio=%.6f" % (name[:60], real, s, (real / s) if s else 0))
    tested += 1
    if tested >= 12:
        break
