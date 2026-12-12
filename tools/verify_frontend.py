import json, os, hashlib
am=json.load(open(r"C:\Users\Nigga12\AppData\Local\Temp\opencode\asset_map.json"))
sigs={b'\x89PNG\r\n\x1a\n':'png',b'RIFF':'webp',b'\xff\xd8\xff':'jpeg',b'wOF2':'woff2'}
root=r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\frontend"
bad=[]
tot=0
for e in am["entries"]:
    p=os.path.join(root,e["path"].lstrip('/').replace('/',os.sep))
    b=open(p,'rb').read(16); tot+=os.path.getsize(p)
    ext=e["path"].rsplit('.',1)[-1].lower()
    sig=next((v for k,v in sigs.items() if b.startswith(k)), 'other')
    exp={'jpg':'jpeg','jpeg':'jpeg','webp':'webp','png':'png','woff2':'woff2'}.get(ext)
    if exp and sig!=exp: bad.append((e["path"],sig,exp,b[:12]))
print("files:",len(am["entries"]),"bytes:",tot,"mismatches:",bad)
print("\n=== HTML refs resolve? ===")
import re
html=open(os.path.join(root,"index.html"),encoding='utf-8').read()
for u in re.findall(r'(?:src|href)="([^"]+)"',html):
    print(u, os.path.exists(os.path.join(root,u.lstrip('/').replace('/',os.sep))))
print("\n=== CSS url refs resolve? ===")
css=open(os.path.join(root,"assets","index-Czl_YF6U.css"),encoding='utf-8').read()
urls=sorted(set(re.findall(r'url\(([^)]+)\)',css)))
print(len(urls),"urls; missing:",[u for u in urls if not u.startswith('data:') and not u.startswith('#') and not os.path.exists(os.path.join(root,u.strip('"\'').lstrip('/').replace('/',os.sep)))])
