import pefile, struct, os, json, shutil, hashlib
exe = r"C:\Program Files\Retrac Launcher\Retrac.exe"
data = open(exe,"rb").read()
pe = pefile.PE(data=data)
base = pe.OPTIONAL_HEADER.ImageBase
def rva2off(r): return pe.get_offset_from_rva(r)
def wstr(rva):
    o=rva2off(rva); out=[]
    while True:
        ch=data[o:o+2]
        if len(ch)<2 or ch==b"\x00\x00": break
        out.append(ch.decode('utf-16le','replace')); o+=2
    return "".join(out)
def valid(v): return base <= v < base+pe.OPTIONAL_HEADER.SizeOfImage

# locate first entry: scan .rdata for struct start where path str starts with '/' and id in 1000..1100
entries=[]
start=None
for off in range(0x330700, 0x330900):
    if off % 8: continue
    p,i1,i2,m = struct.unpack_from("<QIIQ", data, off)
    if valid(p) and valid(m) and 900 <= i1 <= 1200:
        try: s=wstr(p-base); mm=wstr(m-base)
        except: continue
        if s.startswith('/') and '/' in mm and ' ' not in mm:
            start=off; break
assert start, "table not found"
off=start
while True:
    p,i1,i2,m = struct.unpack_from("<QIIQ", data, off)
    if not(valid(p) and valid(m)): break
    try: s=wstr(p-base)
    except: break
    if not s.startswith('/'): break
    mm=wstr(m-base) if valid(m) else ''
    entries.append({"id":i1,"path":s,"mime":mm,"off":off})
    off+=24
print("entries:",len(entries))
print("ids:",entries[0]["id"],"..",entries[-1]["id"])
for e in entries:
    print("%4d %-55s %s"%(e["id"],e["path"],e["mime"]))

root=r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\frontend"
resdir=r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\resources\Retrac.exe"
os.makedirs(root, exist_ok=True)
report=[]
missing=[]
for e in entries:
    src=os.path.join(resdir, "RT_RCDATA_%d_1033.bin"%e["id"])
    rel=e["path"].lstrip('/')
    dst=os.path.join(root, rel.replace('/', os.sep))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    if os.path.exists(src):
        shutil.copyfile(src,dst)
        b=open(dst,'rb').read(12)
        report.append((e["id"],rel,e["mime"],len(open(src,'rb').read()),hashlib.sha256(open(src,'rb').read()).hexdigest()[:16],b.hex()))
    else:
        missing.append((e["id"],rel))
json.dump({"entries":entries,"missing":missing,"report":report}, open(r"C:\Users\Nigga12\AppData\Local\Temp\opencode\asset_map.json","w"), indent=1)
print("\nmissing:",missing)
print("wrote frontend to",root)
