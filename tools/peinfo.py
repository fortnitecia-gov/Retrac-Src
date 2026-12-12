import pefile, math
from collections import Counter
base = r"C:\Program Files\Retrac Launcher" + "\\"
for name in ["Retrac.exe", "RetracService.exe", "Uninstall.exe"]:
    p = base + name
    pe = pefile.PE(p, fast_load=True)
    print("=" * 80)
    print(name, "Machine:", hex(pe.FILE_HEADER.Machine), "Subsys:", pe.OPTIONAL_HEADER.Subsystem,
          "DLL:", bool(pe.FILE_HEADER.Characteristics & 0x2000),
          "Linker:", pe.OPTIONAL_HEADER.MajorLinkerVersion, pe.OPTIONAL_HEADER.MinorLinkerVersion,
          "Timestamp:", pe.FILE_HEADER.TimeDateStamp)
    for s in pe.sections:
        data = s.get_data()
        ent = 0
        if data:
            c = Counter(data); n = len(data)
            ent = -sum(v / n * math.log2(v / n) for v in c.values())
        print(f"  {s.Name.decode(errors='replace').strip(chr(0)):8} VA={s.VirtualAddress:08X} VS={s.Misc_VirtualSize:08X} RS={s.SizeOfRawData:08X} ent={ent:.2f} {s.Characteristics:08X}")
    pe = pefile.PE(p)
    print("EntryPoint:", hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint))
    for d in pe.OPTIONAL_HEADER.DATA_DIRECTORY:
        if d.VirtualAddress:
            print(f"  dir {d.name}: RVA={d.VirtualAddress:X} size={d.Size:X}")
    try:
        for fi in pe.FileInfo:
            for e in fi:
                if hasattr(e, 'StringTable'):
                    for st in e.StringTable:
                        for k, v in st.entries.items():
                            print("  ", k.decode(errors="replace"), "=", v.decode(errors="replace"))
    except Exception as ex:
        print("verinfo err", ex)
    try:
        import peutils
    except Exception:
        pass
