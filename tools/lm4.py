import json
p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))
print(json.dumps(j["FileManifestList"][1], indent=1))
print("--- first file parts (first 4) ---")
print(json.dumps(j["FileManifestList"][0]["FileChunkParts"][:4], indent=1))
print("--- chunk sizes raw ---")
for k, v in list(j["ChunkFilesizeList"].items())[:6]:
    print(k, repr(v), len(v))
