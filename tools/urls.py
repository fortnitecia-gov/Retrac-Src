import re, os, json
base=r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled"
for name in ["Retrac.exe","RetracService.exe","Uninstall.exe"]:
    print("="*20,name,"="*20)
    txt=open(os.path.join(base,name+".strings.txt"),encoding='utf-8',errors='replace').read()
    txt2=open(os.path.join(base,name+".rva-strings.tsv"),encoding='utf-8',errors='replace').read()
    # URLs from ASCII strings
    urls=sorted(set(re.findall(r'https?://[A-Za-z0-9._~:/?#\[\]@!$&\'()*+,;=%-]+',txt+txt2)))
    for u in urls: print(u[:300])
    print("-- path-like endpoints --")
    paths=sorted(set(re.findall(r'/(?:manifest|launcher|oauth|websocket|api|v\d|download|update|service|assets|chunks?)[A-Za-z0-9._~:/?&=%-]*',txt)))
    for p in paths[:80]: print(p)
