import re
base = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled" + "\\"
files = {"Retrac.exe": "Retrac.exe.rva-strings.tsv", "RetracService.exe": "RetracService.exe.rva-strings.tsv"}
keywords = [
 "hello","prepare_game_folder","ensure_anticheat","update_launcher","apply_launcher_update",
 "download.","command","params","pipe", "RetracService", "AleaService", "anticheat", "signer",
 "https://", "http://", "retr.ac", "retrac.site", "winhttp", "WebSocket",
 "Program Files", "AppData", "LocalAppData", "registry", "SOFTWARE\\\\", "SOFTWARE/",
 "Manifest", "manifest", "chunk", "BuildManifest", "Fortnite", "launcher", "Launcher",
 "session", "token", "auth", "oauth", "discord", "fiscal", "api.",
 "error", "refus", "trusted", "thumbprint", "certificate", "WinVerifyTrust",
 ".json", ".gz", ".exe", ".dll", "User-Agent", "Mozilla", "Content-Type",
]
for exe, fn in files.items():
    rows = []
    for line in open(base + fn, encoding="utf-8", errors="replace"):
        line = line.rstrip("\n")
        rva, _, s = line.partition("\t")
        if any(k.lower() in s.lower() for k in keywords):
            rows.append((rva, s))
    print("=" * 100)
    print(exe, len(rows))
    seen = set()
    for rva, s in rows:
        if s in seen:
            continue
        seen.add(s)
        print(f"{rva}  {s}")
PY = None
