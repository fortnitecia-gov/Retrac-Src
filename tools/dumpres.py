import pefile, os, struct
base = r"C:\Program Files\Retrac Launcher" + "\\"
out = r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\resources"
os.makedirs(out, exist_ok=True)
for exe in ["Retrac.exe", "RetracService.exe", "Uninstall.exe"]:
    print("=" * 90)
    print(exe)
    pe = pefile.PE(base + exe)
    if not hasattr(pe, "DIRECTORY_ENTRY_RESOURCE"):
        print("no resources")
        continue
    d = os.path.join(out, exe)
    os.makedirs(d, exist_ok=True)
    for entry in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        tname = entry.name.string.decode(errors="replace") if entry.name else pefile.RESOURCE_TYPE.get(entry.struct.Id, str(entry.struct.Id))
        for e2 in entry.directory.entries:
            nname = e2.name.string.decode(errors="replace") if e2.name else str(e2.struct.Id)
            for e3 in e2.directory.entries:
                lang = e3.name.string.decode(errors="replace") if e3.name else str(e3.struct.Id)
                data = pe.get_data(e3.data.struct.OffsetToData, e3.data.struct.Size)
                fn = os.path.join(d, f"{tname}_{nname}_{lang}.bin".replace("/", "_").replace("\\", "_"))
                with open(fn, "wb") as f:
                    f.write(data)
                head = data[:16].hex(" ")
                print(f"  {tname:20} {nname:12} lang={lang:5} size={len(data):9} head={head}  -> {os.path.basename(fn)}")
PY = None
