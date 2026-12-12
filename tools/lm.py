import json
d = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(d, encoding="utf-8"))
print("keys:", list(j.keys()))
print("AppID", j["AppID"], "App", j["AppNameString"], "Ver", j["BuildVersionString"])
files = j["FileManifestList"]
chunks = j["ChunkFilesizeList"]
print("FileManifestList type:", type(files).__name__, "len", len(files))
print("ChunkFilesizeList len:", len(chunks))
print("LaunchCommand:", j.get("LaunchCommand"), "LaunchExeString:", j.get("LaunchExeString"))
print("ManifestFileVersion:", j.get("ManifestFileVersion"), "bIsFileData:", j.get("bIsFileData"))
print("CustomFields:", json.dumps(j.get("CustomFields"))[:800])
print("DataGroupList:", json.dumps(j.get("DataGroupList"))[:800])
for f in files:
    print(json.dumps(f)[:1500])
    print("---")
