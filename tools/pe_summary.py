import pefile, hashlib, os, json, re
files={
 "Retrac.exe": r"C:\Program Files\Retrac Launcher\Retrac.exe",
 "RetracService.exe": r"C:\Program Files\Retrac Launcher\RetracService.exe",
 "Uninstall.exe": r"C:\Program Files\Retrac Launcher\Uninstall.exe",
 "legacy retrac.exe (3.0.13)": r"C:\Users\Nigga12\AppData\Local\Temp\opencode\legacy-msi\PFiles\Retrac\retrac.exe",
 "RetracLauncherSetup-4.8.exe": r"C:\Users\Nigga12\AppData\Local\Temp\RetracLauncherSetup-3fbdf1b65a7d.exe",
 "Retrac_3.0.13_x64_en-US.msi": r"C:\Users\Nigga12\Downloads\Retrac_3.0.13_x64_en-US.msi",
}
out={}
for name,p in files.items():
    d=open(p,"rb").read()
    e={"size":len(d),"sha256":hashlib.sha256(d).hexdigest(),"md5":hashlib.md5(d).hexdigest()}
    try:
        pe=pefile.PE(data=d)
        e["machine"]=hex(pe.FILE_HEADER.Machine)
        e["timestamp"]=pe.FILE_HEADER.TimeDateStamp
        e["imagebase"]=hex(pe.OPTIONAL_HEADER.ImageBase)
        e["entry"]=hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint)
        e["subsystem"]=pe.OPTIONAL_HEADER.Subsystem
        e["dllchar"]=hex(pe.OPTIONAL_HEADER.DllCharacteristics)
        e["sections"]=[(s.Name.decode(errors="replace").rstrip("\x00"),s.Misc_VirtualSize,s.SizeOfRawData) for s in pe.sections]
        e["imports"]=sorted({imp.dll.decode(errors="replace") for imp in getattr(pe,"DIRECTORY_ENTRY_IMPORT",[])})
        e["version"]={}
        if hasattr(pe,"VS_VERSIONINFO"):
            for fi in pe.FileInfo:
                for st in getattr(fi,"StringTable",[]):
                    for k,v in st.entries.items():
                        e["version"][k.decode(errors="replace")]=v.decode(errors="replace")
        e["pdb"]=sorted(set(re.findall(rb'[A-Za-z]:\\[^\x00\r\n]*?\.pdb',d)))[:4]
        e["pdb"]=[x.decode("latin1") for x in e["pdb"]]
    except Exception as ex:
        e["pe_error"]=str(ex)
    out[name]=e
    print("="*30,name)
    for k,v in e.items():
        if k=="version": print(" version:",v)
        elif k=="sections": print(" sections:",", ".join("%s(vs=%X,raw=%X)"%s for s in v))
        elif k=="imports": print(" imports(%d): %s"%(len(v),", ".join(v)))
        else: print(" %s: %s"%(k,v))
json.dump(out,open(r"C:\Users\Nigga12\AppData\Local\Temp\opencode\pe_summary.json","w"),indent=1)
