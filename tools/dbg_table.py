import pefile, struct, json
path = r"C:\Program Files\Retrac Launcher\Retrac.exe"
data = open(path,"rb").read()
pe = pefile.PE(data=data)
base = pe.OPTIONAL_HEADER.ImageBase
def rva2off(r): return pe.get_offset_from_rva(r)
def is_valid_ptr(v): return base <= v < base+pe.OPTIONAL_HEADER.SizeOfImage
def wstr(rva):
    o=rva2off(rva); out=[]
    while True:
        ch=data[o:o+2]
        if len(ch)<2 or ch==b"\x00\x00": break
        out.append(ch.decode('utf-16le','replace')); o+=2
    return "".join(out)
for off in (0x330760,0x330770,0x330760+16*65):
    a,b=struct.unpack_from("<QQ",data,off)
    print(hex(off),hex(a),hex(b),repr(wstr(a-base)) if is_valid_ptr(a) else None, repr(wstr(b-base)) if is_valid_ptr(b) else None)
