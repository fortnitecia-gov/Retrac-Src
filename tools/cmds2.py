import re, os, json
base=r"C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled"
# 1) Launcher commands: plausible tokens from strings, grouped by known prefixes
strings=open(os.path.join(base,"Retrac.exe.strings.txt"),encoding='utf-8',errors='replace').read().splitlines()
pref=("app.","bridge.","browser.","build.","deep_link.","dialog.","download.","event.","explorer.","game.","launcher_update.","legacy.","migration.","path.","process.","service.","session.","settings.","socket.","updater.","window.")
cands=sorted({s.strip() for s in strings if s.strip().startswith(pref)})
print("=== launcher command-like strings (%d) ==="%len(cands))
for c in cands: print(c)

# 2) service commands: look for lowercase identifiers w/ underscore or exact known
print("\n=== service candidate strings ===")
svc=open(os.path.join(base,"RetracService.exe.strings.txt"),encoding='utf-8',errors='replace').read().splitlines()
known=['hello','prepare_game_folder','ensure_anticheat','update_launcher','apply_launcher_update','remove_legacy_launcher','set_alea_cdn_root','set_manifest_mirrors','start_tree','start','pause','resume','cancel','check','download','install','get','set','login','logout','connect','disconnect','send','status','request','emit','listen','unlisten']
seen=set()
for s in svc:
    t=s.strip()
    if t in known and t not in seen:
        seen.add(t); print("EXACT:",t)
# tokens with dot or underscore under 40 chars, ascii lowercase
pat=re.compile(r'^[a-z][a-z0-9_.]{2,40}$')
toks=sorted({t.strip() for t in svc if pat.match(t.strip()) and ('_' in t or '.' in t)})
print("\nidentifier tokens (%d):"%len(toks))
print(" ".join(toks[:400]))
