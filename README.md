<div align="center">
 
# 🧩 RETRAC
### Decompilation & Analysis Archive
 
`Launcher 4.9` · `Service` · `Uninstaller 4.8` · `Legacy 3.0.13` · `Fortnite UE 14.60`
 
[![static-analysis](https://img.shields.io/badge/analysis-static--only-informational)]()
[![hash](https://img.shields.io/badge/CDN%20rebuild-byte--identical-success)]()
[![sig](https://img.shields.io/badge/signer-Lezah%20Limited-blue)]()
 
</div>
 
---
 
> 📖 **Start here:** [`REPORT.md`](REPORT.md) is the full write-up. This README is the map.
 
A full static reverse-engineering pass over every Retrac-authored component found on this machine: the launcher, its privileged service, the uninstaller, the embedded web UI, the game/update CDN manifests, and the older Tauri-based launcher it replaced.
 
---
 
## ⚡ TL;DR
 
| | |
|---|---|
| **What is Retrac?** | A private *Fortnite* launcher (UE `14.60-CL-14786821`) — WebView2 + React UI, an IPC service, a CDN chunk downloader, and an anti-cheat ("Alea") installer |
| **Versions analysed** | `4.9` launcher + service · `4.8` uninstaller · `3.0.13` legacy |
| **Binaries** | `Retrac.exe`, `RetracService.exe`, `Uninstall.exe` — native C++ (legacy = Tauri/Rust) |
| **Decompiled** | `15,782` + `10,290` + `103` functions, fully recovered to C |
| **Verified** | 🟢 Both 4.9 binaries, rebuilt from CDN chunks, are **byte-identical** (SHA1 + SHA256) to what's installed |
| **Signed by** | `CN=Lezah Limited` (DigiCert) — pinned thumbprints `8E9377…` / `F12F50B3…` |
 
---
 
## 📂 Repository layout
 
```
retrac-decompiled/
├─ README.md                     ← you are here
├─ REPORT.md                     ← 🧠 full analysis (architecture, protocol, flows, security)
│
├─ Retrac.decompiled.c           🖥️  launcher — 15,782 functions (20.8 MB)
├─ RetracService.decompiled.c    ⚙️  service  — 10,290 functions (15.6 MB)
├─ Uninstall.decompiled.c        🗑️  NSIS uninstaller (159 KB)
│
├─ Retrac.exe.commands.txt       99 native-bridge commands
├─ Retrac.exe.events.txt         native-bridge events
├─ Retrac.exe.strings.txt        ASCII strings
├─ Retrac.exe.wstrings.txt       UTF-16 strings
├─ Retrac.exe.rva-strings.tsv    strings ↔ file offsets / RVAs
├─ Retrac.exe.rtti-project.txt   RTTI class inventory
├─ RetracService.exe.*           same set, for the service
├─ Uninstall.exe.*               strings for the uninstaller
│
├─ bootstrap.js                  📡 native-bridge bootstrap, extracted from the injected page
├─ RetracLauncher-4.9.manifest   launcher self-update manifest (2 files, 20 chunks)
├─ installed.manifest.json       decompressed UE build manifest (20.68 MB)
│
├─ frontend/                     🎨 reconstructed web UI (66 resources)
│  ├─ index.html
│  └─ assets/
│     ├─ index-BqDy8G9S.js           live SPA bundle
│     ├─ index-BqDy8G9S.pretty.js    beautified (1.93 MB)
│     └─ index-Czl_YF6U.css          stylesheet
│
├─ rebuilt/                      ✅ CDN-rebuilt 4.9 binaries, hash-verified
│  ├─ Retrac.exe
│  └─ RetracService.exe
│
├─ resources/                    📦 raw PE resource dumps
│  ├─ Retrac.exe/
│  ├─ RetracService.exe/
│  └─ Uninstall.exe/
│
├─ Retrac/  RetracService/  Uninstall/   🧠 Ghidra project databases
│
└─ tools/                        🛠️  Python analysis scripts + Ghidra dump script
```
 
---
 
## 📚 Reading order
 
1. 🧠 **[`REPORT.md`](REPORT.md)** — the authoritative analysis
   - §1–3 overview & architecture
   - §4 launcher (WebView2, bridge, endpoints, session, socket, update)
   - §5 service (pipe protocol, error codes, `prepare_game_folder`, update swap, Alea, legacy removal)
   - §6 uninstaller · §7 CDN/manifest/chunks · §8 legacy 3.0.13 · §9 frontend · §10 artifact index · §11 security notes
2. 🔌 **`Retrac.exe.commands.txt` / `.events.txt`** — the full UI↔native surface
3. ⚙️ **`RetracService.decompiled.c`** — start at the dispatcher `FUN_1400cab80`, descriptor table at RVA `0x295ff0`
4. 🖥️ **`Retrac.decompiled.c`** — search `LauncherWindow::`, `RegisterCommands`, `HandleWebMessage`
5. 🎨 **`frontend/assets/index-BqDy8G9S.pretty.js`** — SPA logic & route table
6. 📡 **`bootstrap.js`** — the tiny transport everything else rides on
 
---
 
## 🧱 Component cheat-sheet
 
### 🖥️ `Retrac.exe` — launcher · `4.9` · C++20 · WebView2
- Frameless resizable window, single-instance mutex, `app.retrac` URL scheme
- Serves the SPA from embedded resources under `https://app.retrac/*`
- Injects `bootstrap.js` via `AddScriptToExecuteOnDocumentCreated` → `window.__RETRAC_NATIVE__`
- 99 bridge commands: `app.*` `window.*` `download.*` `game.*` `session.*` `socket.*` `service.*` `launcher_update.*` `legacy.*` `migration.*` `updater.*`
- OAuth2 tokens stored with DPAPI; presence over `wss://…/websocket/launcher`
 
### ⚙️ `RetracService.exe` — service · `4.9` · LocalSystem
- Pipe `\\.\pipe\RetracService`, newline-JSON request/response
- **6 commands:** `hello` · `ensure_anticheat` · `prepare_game_folder` · `update_launcher` · `apply_launcher_update` · `remove_legacy_launcher`
- Pipe ACL restricted; client verified by PID → session
- Stages/swaps launcher updates (SHA1 + Authenticode pin), installs Alea (`AleaService.exe /install`, 120s timeout), removes legacy MSI launcher via `msiexec`
 
### 🗑️ `Uninstall.exe` — uninstaller · `4.8` · NSIS 3.12 · unsigned
- Registry-driven; stops/deletes the service and removes install files + uninstall entry
 
### 🕰️ Legacy `retrac.exe` 3.0.13 — Tauri/Rust
- MSI payload, different stack entirely (`tauri-runtime-wry`, `wry`, `window.ipc.postMessage`); signed by Lezah (`F12F50B3…`); removed by the 4.x service
 
### 🎮 Game data
- UE BuildManifest `RetracReleaseBuilds` / `++Fortnite+Release-14.60-CL-14786821-0007-Windows` — 61,626 chunks / 541 files (~60.2 GiB installed)
- Chunk container: magic `0xB1FE3AA2`, v3, zlib at byte 66, 1 MiB per chunk
- CDN: `https://cloud-chunks-v3.retrac-cdn-mirror.com/ChunksV3/{group}/{hash64:016X}_{GUID}.chunk`
 
---
 
## 🛠️ How this was produced
 
| Step | Tooling |
|---|---|
| 🧾 PE header / section / import / version / resource parsing | `tools/pe_summary.py`, `tools/dumpres.py` |
| 🔤 Strings & offset mapping | `tools/strings_rva.py`, `tools/wstrings.py` |
| 🧬 RTTI class recovery | `tools/rtti_vt*.py` |
| 🧠 Full decompilation | **Ghidra 12.2** headless + `tools/DumpDecomp.java` |
| 🔌 Bridge command extraction | `tools/js_extract.py`, `tools/js_cmds.py`, `tools/cmds_extract.py` |
| 🎨 Frontend reconstruction | `tools/unpack_frontend.py`, `tools/verify_frontend.py`, `tools/fonts.py` |
| 📦 UE manifest / chunk parsing | `tools/gamechunks.py`, `tools/parse_table.py`, `tools/sizes.py` |
| ✅ CDN rebuild + hash check | `tools/rebuild2.py` |
 
### 🔁 Reproducing the decompilation
 
```powershell
$env:MAXMEM = "6G"
$env:DECOMP_OUT = "C:\path\to\out\Retrac.decompiled.c"
& "$env:GHIDRA\support\analyzeHeadless.bat" "$env:PROJ" Retrac `
    -import "C:\Program Files\Retrac Launcher\Retrac.exe" -overwrite `
    -scriptPath "tools" -postScript DumpDecomp.java
```
> `DumpDecomp.java` writes every non-external / non-thunk function to one `.c` file and prints `DONE total=… ok=…`.
 
### 🔁 Reproducing the update rebuild
 
```powershell
python tools/rebuild2.py   # reads RetracLauncher-4.9.manifest + CDN, verifies SHA1 against FileHash
```
 
```
✅ Retrac.exe         sha1 f7fb5fd06d8b86da6d995c1dced62b64be5b0078
✅ RetracService.exe  sha1 50a1a627155c0e92853b79309bb6f1635e81f9f5
```
 
---
 
## 🧭 Conventions used in the decompiled C
 
| Pattern | Meaning |
|---|---|
| `FUN_<rva>` | recovered function at image-base-relative address |
| `param_1`…`param_n` | arguments |
| `local_*` | stack locals |
| `DAT_<rva>` / `PTR_<rva>` | data references |
| `s_<text>_<rva>` | string literal names |
 
Structs are mostly `longlong *` with byte offsets (e.g. hello state at `session+0x80`). Ghidra warnings like `Does not return` or `Type propagation not settling` are decompiler artifacts, not defects.
 
---
 
## ⚠️ Caveats
 
- 🧊 **Static analysis only** — nothing here was executed beyond reading files, parsing resources, and `GET`/`HEAD` on public CDN/manifest URLs.
- 🧩 Decompiled C is approximate: names, types, and control flow are *reconstructed*, not original source.
- 🕐 Hashing/signature/endpoint findings were verified at analysis time (**2026-12-12**); CDN content and manifests can change.
- 🖼️ `frontend/` mirrors the bundled SPA as served; some `/donate/*_big.jpg` files are actually AVIF despite the extension.
- 🚫 No affiliation with Retrac, Lezah Limited, Epic Games, or Fortnite — provided for interoperability, security research, and documentation.
 
---
 
## 📜 License / disclaimer
 
Analysis artifacts are provided as-is for research and educational purposes. Underlying binaries, trademarks, and copyrighted assets belong to their respective owners. Do not redistribute extracted copyrighted content.
 
