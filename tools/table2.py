import pefile, struct
path = r"C:\Program Files\Retrac Launcher\Retrac.exe"
data = open(path,"rb").read()
pe = pefile.PE(data=data)
print("ImageBase 0x%X" % pe.OPTIONAL_HEADER.ImageBase)
for s in pe.sections:
    print("%-10s VA=%08X VSize=%08X Raw=%08X RawSize=%08X" % (s.Name.decode(errors='replace').rstrip('\x00'), s.VirtualAddress, s.Misc_VirtualSize, s.PointerToRawData, s.SizeOfRawData))
print()
# hexdump around table start 0x331770 RVA
def rva2off(r):
    return pe.get_offset_from_rva(r)
for rva in (0x331700,0x331770,0x331F80,0x332840,0x333100):
    try:
        off=rva2off(rva)
    except Exception as e:
        print("rva %X: %s"%(rva,e)); continue
    print("=== RVA %08X off %08X ==="%(rva,off))
    for i in range(0,0x100,16):
        chunk=data[off+i:off+i+16]
        hexs=' '.join('%02x'%b for b in chunk)
        asc=''.join(chr(b) if 32<=b<127 else '.' for b in chunk)
        print("%08X  %-47s  %s"%(rva+i,hexs,asc))
    print()
# search 64-bit pointers to first few path strings
print("=== 64-bit pointer search ===")
for rva in (0x331770,0x331F90,0x3321F8,0x332840):
    pat=struct.pack('<Q',pe.OPTIONAL_HEADER.ImageBase+rva)
    idx=0; found=[]
    while True:
        j=data.find(pat,idx)
        if j<0: break
        found.append(j); idx=j+1
    print("%08X -> %s"%(rva,[hex(x) for x in found[:8]]))
