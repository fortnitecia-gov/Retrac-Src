import json, re
p = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\RetracLauncher-4.9.manifest"
j = json.load(open(p, encoding="utf-8"))
print("ChunkHashList sample:", list(j["ChunkHashList"].items())[:5])
print("ChunkShaList sample:", list(j["ChunkShaList"].items())[:3])
print("counts:", len(j["ChunkHashList"]), len(j["ChunkShaList"]))
print("custom:", j.get("CustomFields"))
print("gg:", list(j["DataGroupList"].items())[:5])
