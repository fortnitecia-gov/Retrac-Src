import json
p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))
ch = j["ChunkFilesizeList"]
for f in j["FileManifestList"]:
    print("FILE:", f["Filename"], "filehash len", len(f.get("FileHash", "")))
    tot = 0
    for c in f["FileChunkParts"]:
        tot += int(c["Size"])
        print("   %s off=%d size=%d" % (c["Guid"], int(c["Offset"]), int(c["Size"])))
    print("   total size:", tot)
