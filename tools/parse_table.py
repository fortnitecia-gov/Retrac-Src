import pefile, struct, os, json
path = r"C:\Program Files\Retrac Launcher\Retrac.exe"
data = open(path,"rb").read()
pe = pefile.PE(data=data)
base = pe.OPTIONAL_HEADER.ImageBase
def rva2off(r): return pe.get_offset_from_rva(r)
def is_valid_ptr(v):
    return base <= v < base+pe.OPTIONAL_HEADER.SizeOfImage
def wstr(rva):
    o=rva2off(rva)
    end=data.find(b"\x00\x00",o)
    # align to 2
    while end%2: end+=1
    return data[o:end].decode('utf-16le','replace')
entries=[]
for i in range(0,len(data)-16,8):
    a,b=struct.unpack_from("<QQ",data,i)
    if not(is_valid_ptr(a) and is_valid_ptr(b)): continue
    ra,rb=a-base,b-base
    try:
        sa=wstr(ra); sb=wstr(rb)
    except Exception: continue
    if sa.startswith('/') and ('/' in sb) and len(sa)>1 and all(31<ord(c)<127 for c in sa):
        try: orva=pe.get_rva_from_offset(i)
        except: orva=None
        entries.append((i,orva,ra,sb,sa,sb))
print("candidate entries:",len(entries))
for idx,(i,orva,ra,sb,sa,mime) in enumerate(entries):
    print("%2d off=%08X rva=%s id=%d path=%s mime=%s"%(idx,i,("%08X"%orva if orva else "-"),1000+idx,sa,mime))
json.dump([{"index":idx,"off":i,"rva":orva,"path":sa,"mime":mime,"resource_id":1000+idx} for idx,(i,orva,ra,sb,sa,mime) in enumerate(entries)], open(r"C:\Users\Nigga12\AppData\Local\Temp\opencode\asset_table.json","w"), indent=1)
