# Retrac — Full Reverse-Engineering Report

Date: 2026-12-12
Installed product: **Retrac 4.9** ("Retrac Launcher" + "Retrac Service"), publisher *Retrac* (code-signing subject **CN=Lezah Limited**)
Analysis root: `C:\Program Files\Retrac Launcher` (+ `C:\Program Files\Retrac`, `C:\Program Files\Alea`, `%APPDATA%\Retrac`, `%LOCALAPPDATA%\Retrac`)

All decompiled artifacts, extracted resources, rebuilt binaries and the reconstructed web UI live in:

```
C:\Users\Nigga12\AppData\Local\Temp\opencode\retrac-decompiled\
```

---

## 1. Executive summary

Retrac is a game launcher for a private *Fortnite* (UE 4.26 / `++Fortnite+Release-14.60-CL-14786821-0007-Windows`) build. It has three Retrac-authored native components plus an embedded web frontend:

| Component | Type | Version | Size | Signed |
|---|---|---|---|---|
| `Retrac.exe` | C++20 / Win32 desktop host + WebView2 UI | 4.9 | 16,809,616 B | Lezah Limited |
| `RetracService.exe` | C++20 Windows service (SCM, LocalSystem) | 4.9 | 3,443,344 B | Lezah Limited |
| `Uninstall.exe` | NSIS 3.12 uninstaller | 4.8 | 116,189 B | unsigned |
| embedded UI | React/Vite SPA (66 resources) | bundle `index-BqDy8G9S.js` | ~1.1 MB JS | n/a |

A separate, older launcher generation **Retrac 3.0.13** exists as an MSI payload (a **Tauri/Rust** app), which the 4.x service can detect and remove as "legacy".

Key capabilities:
- Custom `app.retrac` scheme serving the SPA from in-binary resources.
- A JSON-over-named-pipe IPC bridge (`\\.\pipe\RetracService`) with 6 privileged commands run inside a LocalSystem service.
- OAuth2 session management with DPAPI at-rest encryption.
- A chunked CDN downloader for the 64.7 GB game (UE BuildManifest + zlib chunk containers).
- Self-update of the launcher itself from the same CDN, verified by SHA1 and Authenticode.
- Anti-cheat ("Alea") installer that downloads, signature-pins and runs `AleaService.exe /install`.
- Removal of the legacy MSI-based 3.0.13 launcher via `msiexec`.

---

## 2. Hashes & signatures

```
Retrac.exe          16809616  sha256 a8b31f769d54706cec1f42f18df8fdeedbe07c67636503257753f16c667a7295
                              sha1   f7fb5fd06d8b86da6d995c1dced62b64be5b0078
RetracService.exe    3443344  sha256 ddcf853f7023280dce34ba0f0ba15deab131c30377215fd3be397ba8c3759361
                              sha1   50a1a627155c0e92853b79309bb6f1635e81f9f5
Uninstall.exe         116189  sha256 11c39d5a3d9c5b6c37da413ecbdd3e06a2cbcbfda387e13e745cbeb412bf2374
                              sha1   fec579fd992c94d5d452510da03bd19f0838b1d1
legacy retrac.exe   27315448  sha256 31f5fac8644a5803759edbd3e53e42bbcf4f8b2ba17b4dd8033582516c3a17f9
                              sha1   bd97e07b8b59b8f9bdaea7047f2623b2c5f09aa6
```

Authenticode:
- `Retrac.exe` / `RetracService.exe`: signer `CN=Lezah Limited`, DigiCert chain, thumbprint `8E9377229D0FDD03EFA55FA0DFEC8C7D64E6DEAA`.
- `Retrac.exe` (3.0.13 Tauri): signer `CN=Lezah Limited`, thumbprint `F12F50B37A1CFD87FBA2C4C1C358674AF616BA5E`.
- `Uninstall.exe` (4.8): **unsigned**.

The two thumbprints above are exactly the two entries in the service's pinned anti-cheat signer list.

PE facts: both 4.9 binaries are PE32+ x64, image base `0x140000000`, compiler `x86:LE:64:default:clangwindows` (MSVC/clang), `Retrac.exe` `.text` ≈ 3.29 MB, `.rsrc` ≈ 11.46 MB (embedded UI), timestamp `1797043131` (2026-12-12 02:38:51Z); service timestamp `1797042978`.

Decompiled source dumps:
- `Retrac.decompiled.c` — 15,782 functions, 20.8 MB
- `RetracService.decompiled.c` — 10,290 functions, 15.6 MB
- `Uninstall.decompiled.c` — 159 KB

---

## 3. Architecture overview

```
┌──────────────────────────────────────────────────────────────┐
│ Retrac.exe  (user session, medium IL)                        │
│                                                              │
│  Win32 window  ──►  WebView2 (Edge)  ──►  SPA @ https://app.retrac/ │
│       ▲                    │  ▲                              │
│       │                    │  │ window.__RETRAC_NATIVE__      │
│       │   AddScriptToExecuteOnDocumentCreated (bootstrap.js) │
│       │                    ▼  │                              │
│  Native bridge  ◄──── postMessage / WebMessageReceived ──────┘│
│       │                                                      │
│       ├─ HTTP(S)  WinHTTP: channel manifest, OAuth, CDN       │
│       ├─ WebSocket WinHTTP: presence / socket:*               │
│       ├─ chunk downloader (zlib inflate)                      │
│       ├─ DPAPI session store (%LOCALAPPDATA%\Retrac)          │
│       └─ MachineServiceClient ── named pipe ──┐               │
└───────────────────────────────────────────────┼──────────────┘
                                                │ JSON lines
                                   \\.\pipe\RetracService
                                                │
┌───────────────────────────────────────────────▼──────────────┐
│ RetracService.exe  (SCM service, LocalSystem)                │
│  hello / ensure_anticheat / prepare_game_folder /            │
│  update_launcher / apply_launcher_update /                   │
│  remove_legacy_launcher                                      │
│  ├─ WindowsAleaMachine  → Alea pipe \\.\pipe\AleaAntiCheat    │
│  ├─ AleaInstaller       → download+verify+run AleaService.exe│
│  ├─ LauncherSelfUpdate  → channel fetch, stage, swap          │
│  ├─ MsiLegacyRemover    → msiexec uninstall of Retrac 3.x     │
│  ├─ GameWatcher / GameLock / FileGameLock                    │
│  └─ DefaultFolderPreparer / ProgramFolderChanges             │
└──────────────────────────────────────────────────────────────┘
```

---

## 4. Retrac.exe — the launcher host

### 4.1 Window / WebView2
- Creates a frameless, resizable window (`WS_THICKFRAME`) with a native tray icon; drag/resize are driven from JS through the bootstrap.
- Single-instance enforcement via `CreateMutexW`; second instance hands its command line (deep link) to the first: log `Instance mutex taken after waiting: window={}`, error `Instance mutex failed, single instance not enforced: (Error: {})`.
- Registers and claims the `app.retrac` URL scheme for deep links (`Claimed url scheme`, `Url scheme unclaimed, deep links will not reach us`; non-matching links dropped: `Ignoring deep link of another scheme: {}`).
- WebView2 environment is created with hardening flags, e.g.:
  ```
  --disable-features=msSmartScreenProtection,Translate,AutofillServerCommunication,
                     OptimizationHints,SpareRendererForSitePerProcess
  --disable-domain-reliability
  ```
- Serves the UI itself: `AddWebResourceRequestedFilter` intercepts `https://app.retrac/*` (and deep-link/session routes) and answers from an embedded asset table.
- Injects `bootstrap.js` with `AddScriptToExecuteOnDocumentCreated` so `window.__RETRAC_NATIVE__` exists before page scripts run.

### 4.2 Embedded asset table
The frontend is stored in `.rsrc` and mapped by a 24-byte-per-record table in `.rdata` (file offset `0x330760`), 66 entries:

```c
struct Asset { const wchar_t *path; uint32_t id; uint32_t reserved; const wchar_t *mime; };
```

Resource IDs 1000–1065 map to URL paths (`/`, `/assets/...`, `/banners/...`, `/donate/...`, fonts, images). Full tree reconstructed in `frontend\`:
- `index.html` → `assets/index-BqDy8G9S.js` + `assets/index-Czl_YF6U.css`
- 33 woff2 fonts (Archivo, Inter), 7 banner webp, donation art, icons, `retrac_banner.png`
- 5 `/donate/*_big.jpg` files are actually AVIF (extension is cosmetic)
- Pretty-printed bundle: `frontend\assets\index-BqDy8G9S.pretty.js` (1.93 MB)

### 4.3 Native bridge protocol
`bootstrap.js` (2,863 B) installs:
- `window.__RETRAC_NATIVE__.invoke(command, params) → Promise`
- `registerCallback(handler, once)` / `unregisterCallback(id)` for native→JS events
- messages tagged with `__native_bridge__`; id-matched request/response
- drag/resize handlers for the frameless window

Host side: `HandleWebMessage` receives `postMessage` JSON, dispatches to a command registry; responses/events are posted back via `PostWebMessageAsJson`.

**99 bridge commands** were recovered (`Retrac.exe.commands.txt`). Functional groups:

- App: `app.version`, `app.windows_version`, `app.take_action`, `app.report_fps`
- Window: `window.close/minimize/focus/frame/start_drag/start_resize/set_size/set_resizable/request_attention/tray/open_downloads`
- Dialog/Shell: `dialog.pick_folder`, `browser.open_link`, `explorer.open_folder`, `explorer.show_file`, `path.resolve_dir`
- Downloads: `download.start`, `download.start_tree`, `download.cancel`, `download.pause`, `download.resume`, `download.set_manifest_mirrors`, `download.set_alea_cdn_root`
- Game: `game.launch`, `game.close`, `game.is_running`, `game.is_starting`
- Session: `session.login`, `session.login_url`, `session.callback`, `session.logout`, `session.get`
- Settings: `settings.get`, `settings.set`, `settings.set_page`
- Socket: `socket.connect`, `socket.disconnect`, `socket.send`, `socket.status`
- Service: `service.request`, `service.status`
- Launcher update: `launcher_update.state`, `launcher_update.restart`, `launcher_update.try_again`
- Legacy/migration: `legacy.status`, `legacy.remove`, `legacy.remove_shortcuts`, `migration.read`, `migration.adopt_session`, `migration.finish`
- Update: `updater.check`, `updater.download`, `updater.install`
- Events/bridge: `event.emit/listen/unlisten`, `bridge.events`, `bridge.thread`, `process.relaunch`
- Builds: `build.delete`, `build.uninstall`, `build.uninstall_custom_content`
- `deep_link.new_url`

**Events** (`Retrac.exe.events.txt`): `game:starting`, `launcher_update:changed`, `service:event`, `service:status`, `session:changed`, `settings:changed`, `socket:message`, `socket:status`, `tray:play`.

### 4.4 Endpoints
Production unless noted:

| Purpose | URL |
|---|---|
| Channel manifest | `https://launcher-service-prod.retr.ac/manifest/v2` |
| Presence WebSocket | `wss://launcher-service-prod.retr.ac/websocket/launcher` |
| OAuth | `https://oauth-service-prod.retr.ac` (`/oauth/authorise`, `/oauth/token`) |
| Fiscal / store | `https://fiscal-service-prod.retr.ac` |
| Cosmetics CDN | `https://storage-prod-cdn.retr.ac/assets/cosmetics/` |
| Chunk CDN | `https://cloud-chunks-v3.retrac-cdn-mirror.com` |
| Alea setup | `https://alea-storage-cdn.retr.ac/AleaService.exe` |
| Assets fallback | `https://cdn.retrac.site`, `https://fortnite-api.com/images/cosmetics/br/$` |
| Discord | `https://discord.gg/6sNFtW4Hva` |
| Staging | `*.retrac.site` (`oauth-service-staging`, `launcher-service-staging`, `alea-storage-staging-cdn`) |
| Dev | `*.localhost` (`ws://launcher-service-dev.localhost/...`, `http://oauth-service-dev.localhost`) |

### 4.5 Session / OAuth
- Fields: `access_token`, `refresh_token`, `authorization_code`, `auth_login`, `auth_type`, `auth_password`, `alea_auth`, `anticheat_token`.
- OAuth2 authorize + token exchange; refresh on expiry (`Refresh failed, session kept: environment={} {}`).
- Session persisted DPAPI-encrypted: `%LOCALAPPDATA%\Retrac\Session\production.session` (`CryptProtectData`/`CryptUnprotectData`).
- Deep-link/session handover between launcher generations: token `retrac-launcher-handover-v1`, marker file `%LOCALAPPDATA%\Retrac\Handover\prod.taken`; log `Hand-over read: has_session={} settings={} installs={}`, `Session adopted: environment={}`, `Session not adopted, already signed in: environment={}`.
- Migration commands also adopt a legacy 3.x session (`migration.*`).

### 4.6 Presence WebSocket
- `Socket::WinHttpConnection` / `WinHttpWebSocket`; connects with the session token (`Socket token not ready: environment={} code={}`).
- Lifecycle logs: `Socket connecting/connected/closed/broke`, `Socket stopped, banned`, `Socket stopped, replaced by another session`, `Socket stopping`, `Socket message not JSON, dropped`, `Socket closing on a server error`.
- Message types observed in UI: friendship (`friend_action`, `friend_request`), tournament trackers (`request_tracker_tournaments`, `request_tracker_tournament_rankings`, `request_tracker_tournament_team`).
- On socket payloads, native re-emits `socket:message` / `socket:status` to the SPA.

### 4.7 Launcher self-update (launcher side)
1. Fetch channel manifest `manifest/v2` (mirrors configurable via `download.set_manifest_mirrors`).
2. Compare offered `version`/`minimum_version` with own; log `Launcher update offered: version={} minimum={} own={}`.
3. Stage via service (`Ask the service to fetch the launcher update: refused_at_hello={}`), then apply (`Asking the service to apply the launcher update: version={}`).
4. On success log `Launcher update applied: version={}`; failures: `Launcher update not fetched: service had nothing to fetch`, `Launcher update not applied: {} ({})`.
5. `launcher_update.restart` → process relaunch into the new binaries; presence/session survives via the handover file.
6. A *required* update blocks other actions: `Refused while a required launcher update is under way`.

### 4.8 Settings / state files
- `%APPDATA%\Retrac\game_config.json` — game install preferences.
- `%APPDATA%\Retrac\Settings.json`, `State.json` (schema `Version: 2`, `HighestGameCounter: 7`), `GameLocation.json`.
- Session under `%LOCALAPPDATA%\Retrac\Session\`.

---

## 5. RetracService.exe — the privileged service

Runs as **LocalSystem** (`S-1-5-18`), `RedirectionGuard on` (`SetProcessMitigationPolicy`), exposing a named pipe.

### 5.1 Command surface
Exactly **6** commands (descriptor table at RVA `0x295ff0`, dispatcher `FUN_1400cab80`):

| Command | Purpose |
|---|---|
| `hello` | handshake / version gate; must be first |
| `ensure_anticheat` | ensure Alea service installed (download+run setup) |
| `prepare_game_folder` | validate/prepare target game folder + disk space + manifest |
| `update_launcher` | fetch & stage launcher update from CDN |
| `apply_launcher_update` | swap staged binaries into place |
| `remove_legacy_launcher` | uninstall legacy MSI launcher (Retrac 3.x) |

### 5.2 Wire protocol
Newline-delimited JSON over `\\.\pipe\RetracService`:

```json
Request : {"id":<0..2^53-1>,"command":"<string>","params":<object>}
Response: {"id":<id>,"result":<any>}
Error   : {"id":<id>,"error":{"code":<int|string>,"message":"<string>"}}
```

Handshake state at `session+0x80`: `0`=no hello, `1`=ok, `2`=version mismatch.
- `hello` requires `params.version` string equal to the service version → returns `{"version":<ver>}`.
- Any non-hello command before hello → `hello_required` (29); wrong version → `version_mismatch` (30); bad body → `bad_request` / `params must be an object` (28).

`params.environment` ∈ `production|staging|dev`; `params.reinstall` bool; `params.folder` string.

Error codes (names): `unknown_command`, `hello_required`, `internal_error`, `bad_request`, `folder_refused`, `manifest_unavailable`, `manifest_unreadable`, `launcher_update_unavailable`, `launcher_update_not_ready`, `launcher_swap_failed`, `legacy_launcher_not_installed`, `legacy_launcher_not_removed`, `anticheat_*`, `no_pipe`, `server_not_trusted`, `launcher_outdated`, `version_mismatch`, `swap_failed`; detail codes `folder`, `unavailable`, `not_ready`, `swap_failed`, `not_installed`, `not_removed`.

Numeric result table at RVA `0x299c00` (0x22 entries × 0x28 B) includes:
0 *No game installed or queued*, 1 *No game offered…*, 2 *Game already installed or queued*, 5 *Folder cannot hold the game*, 6 *Game is running*, 7 *Anti-cheat did not say whether the game is running*, 14 *State not saved, nothing changed*, 19 *Default game folder cannot be made ready, left as it is*, 22 *Launcher update not read from the channel or not fetched*.

### 5.3 Pipe security
Pipe SD is assembled from templates (`0x2997e0` and a second ACE list), producing roughly:

```
D:P(A;;0x12008b;;;IU)(A;;GA;;;SY)(A;;GA;;;BA)(A;;GA;;;OW)
D:(A;;CCDCLCSWRPWPDTLOCRSDRCWDWO;;;SY)(A;;CCDCLCSWRPWPDTLOCRSDRCWDWO;;;BA)(A;;CCLCRP;;;IU)
```

i.e. Interactive Users may connect/read (and limited write), SYSTEM/Administrators full. Created by `FUN_1400fbec0`:
`CreateNamedPipeW(name, mode|0x40000003, 8, 0xff, outBuf, outBuf, 0, &sa)`.
Errors mapped by `FUN_1400c5a10`: *pipe security not built*, *pipe name held by another server*, *pipe not created*.
Every client is checked: `GetNamedPipeClientProcessId` + `ProcessIdToSessionId` (and Authz `AuthzInitializeContextFromSid`), so a request can only come from the interactive launcher.

### 5.4 CLI / service lifecycle
`RetracService.exe` accepts:
- `install` — register SCM service
- `uninstall` — stop + unregister (requires admin: *Uninstall needs administrator rights, nothing changed*)
- `run` — foreground mode; `--root <folder>` sets logs/downloads/default game folder; `--pipe <name>` client mode (pipe name must be letters/digits/`-`)
- unknown → *Unknown command, expected install, uninstall or run*

Service log facts: `pipe=\\.\pipe\RetracService`, owner `S-1-5-18`, `environment=production`, `game_folder='C:\Program Files\Retrac'`, `downloads='C:\Program Files\Retrac Launcher\Downloads'`, `anticheat_signers=2`.

### 5.5 `prepare_game_folder`
(`FUN_1400b6500` and helpers.)
- Resolves/creates the default game folder (`DefaultGameFolderPreparer`, `MachineFolders`), enforces ACLs and takes ownership if needed (`folder taken over and users still may not make folders in it`, `Default game folder taken over, its own rights replaced`).
- Rejects reparse points/symlinks (`folder is a link or marked as one`), non-folders (`file in place of folder`), and folders held elsewhere (`folder open elsewhere`, `FileGameLock`).
- Validates the UE BuildManifest and available disk space (`Folder cannot hold the game`), detects running game (`Game is running`), and records the install (`installed.manifest.gz`, `installed.manifest.gz` + `lock`).
- Failure wrapper: `Default game folder not prepared: detail='{}'`.

### 5.6 Launcher update (`update_launcher` / `apply_launcher_update`)
- Channel manifest source same as launcher; skips if the channel lives on the machine: `Launcher update not looked for: channel is on this machine`.
- Staging: requires the manifest to list both programs (`launcher manifest does not list both programs`); writes to `Downloads\...\pending`, logs `Launcher update staged: version={}`.
- Refuses when already current (`no launcher on offer`, `launcher on offer is already in place`, `pending folder does not hold the launcher on offer`).
- Apply/swap (`FUN_1400ba960`):
  1. Verify staged files (size + SHA1), Authenticode verify (`WinVerifyTrust`, `FUN_140103ed0`) and thumbprint pin (`WTHelperGetProvSignerFromChain`, `FUN_140104420`).
  2. Record applied version; `MoveFileExW` the running binaries aside and the new ones into place (`Launcher swapped: from={} to={}`).
  3. On failure, put the old binaries back (`Launcher program not put back: file='{}' (Error: {})`, `FUN_1400b9630`).
  4. Delete leftovers at next start (`Leftover in use, deleted at restart: file='{}'`), remove pending folder.
  5. New service is started on the next command: `Launcher swapped, the next call starts the new service`, `Launcher swapped, taking no new clients`.
- Wrappers: `Launcher update not staged: code={} detail='{}'`, `a download of the update is under way`, `Launcher update not applied`, `No downloaded launcher update to apply`.

### 5.7 `remove_legacy_launcher` (MsiLegacyRemover)
- Enumerates Windows Installer entries by product/name (`no entry of Windows Installer by its name`, `Windows Installer does not know the product`) and uninstalls the legacy product (`Retrac 3.0.13`, ProductCode `{8638F244-7326-4667-8400-E035604C8B3E}`).
- Runs `msiexec.exe` (`CreateProcessW`, `msiexec not started`, `msiexec exit code {}`, `msiexec did not end in time`, `stopped while msiexec ran`).
- Terminates leftover processes (`process {} still running`, `process {} not ended (Error: {})`), and reports `Previous launcher is not installed` / `Previous launcher not removed by Windows Installer`.
- Also removes shortcuts (`legacy.remove_shortcuts` on launcher side) and legacy artifacts.
- Failure wrapper: `Previous launcher not removed: code={} detail='{}'`.

### 5.8 `ensure_anticheat` (Alea)
Flow (`FUN_1400c6db0` → `FUN_1400c7490` → `FUN_1400c8fe0`):
1. Ask `AleaMachine` for the setup path for the environment; empty → `Alea not installed by service: environment={} (no setup)`, code 9.
2. If `params.reinstall == 1`, skip the installed check (`Alea reinstall asked, installing: environment={}`); else `IsInstalled` → `Alea installed already: environment={}`.
3. Download `AleaService.exe` from the environment CDN into `Downloads`, deleting any old copy first.
4. Reject reparse points / hardlinks (`nNumberOfLinks != 1`) → `setup is a link`.
5. Verify Authenticode against the **2 pinned thumbprints**; log `Alea setup trusted, running: thumbprint={}`.
6. Ask `AleaGameWatcher` (Alea pipe `\\.\pipe\AleaAntiCheat`, `_STAGING`, `_DEV`) whether the game is running; if so `game running, setup not run`.
7. Run `"<downloads>\AleaService.exe" /install` with a **120 s** timeout; on timeout/shutdown `TerminateProcess` + 5 s wait; delete the setup afterwards.
8. Re-check `IsInstalled`; failure → `setup succeeded, Alea still not installed`, `Alea installed: environment={}`.
- Other messages: `setup not fetched: {}`, `setup failed (Exit code: {})`, `Alea not ensured: environment={} code={} detail='{}'`.

### 5.9 Service log strings (selected)
`launcher not installed: {} {}`, `Default folder…`, `Launcher update offered: version=4.9 minimum=0.0 own=4.8`, `Launcher swapped: from=4.8 to=4.9`, `Alea installed: production`. Full logs under `C:\Program Files\Retrac Launcher\Logs\`.

---

## 6. Uninstall.exe (NSIS 3.12)

- Version 4.8, unsigned, 116,189 B; decompiled to `Uninstall.decompiled.c` (158 KB).
- Registry-driven NSIS uninstaller: reads the install/uninstall keys written by the installer, stops & deletes `RetracService`, removes `C:\Program Files\Retrac Launcher`, shortcuts, and the uninstall registry entry `Retrac 4.8` (publisher `Lezah Limited`, uninstall string `"C:\Program Files\Retrac Launcher\Uninstall.exe"`).
- Service `RetracService`: Start=3 (Manual), Type=16, LocalSystem; `AleaAntiCheat` service path `"C:\Program Files\Alea\AleaService.exe"`.

---

## 7. Game install: manifest, chunks, CDN

### 7.1 UE BuildManifest
`C:\Program Files\Retrac\.retrac\installed.manifest.gz` → `installed.manifest.json` (20.68 MB):
- Build: `RetracReleaseBuilds` / `++Fortnite+Release-14.60-CL-14786821-0007-Windows`
- 61,626 chunks, 541 files; wrapper `retrac-record 2 environment production chunk0 chunk0optional chunk10 chunk11 chunk2 chunk5 chunk7 chunk8 chunk9`
- Installed size 64,653,644,514 B (~60.2 GiB) under `Engine\`, `FortniteGame\`.

### 7.2 Custom number encoding
Manifest list values are decimal triplets (3 digits per byte, little-endian), 24 digits for 8-byte chunk sizes and trimmed to 4 bytes for offsets/sizes. Decoding confirms:
- `Retrac.exe` = 16×1 MiB + 32,400 B tail = 16,809,616 B
- `RetracService.exe` = 1,016,176 + 2×1,048,576 + 330,016 = 3,443,344 B

### 7.3 Chunk URLs
```
https://cloud-chunks-v3.retrac-cdn-mirror.com/ChunksV3/{group}/{hash64:016X}_{GUID}.chunk
```
`group` from `DataGroupList`, `hash64` from `ChunkHashList` triplet decode; GUID from the manifest. Verified HTTP 200 + correct `Content-Length`.

### 7.4 Chunk container format
32-byte header:
```
magic 0xB1FE3AA2 | version=3 (u32) | group (u32) | payload size (u32) | 16-byte mixed-endian GUID
```
followed by extra header fields (GUID/CRC); a zlib stream (`78 da`) starts at byte 66 and inflates to exactly 1,048,576 B (1 MiB) per chunk, except tails.

### 7.5 Channel manifest (`/manifest/v2`)
`Game.Counter=7`, `Size=20682094`, `Sha256=d344a558…`, `DownloadSize=58,280,661,022`, `InstallSize=64,657,407,172`, plus frontend metadata.

### 7.6 Launcher update manifest + verified rebuild
Downloaded `RetracLauncher-4.9.manifest` (7,290 B, sha256 `2F5A974B39F1F9F354BB4E2005CCA257601F23DDF03FB390B3BDC48E0E7E6945`):
- 2 files, 20 chunks, `ManifestFileVersion 013000000000`, `bIsFileData false`.
- Rebuilt both binaries from CDN chunks (`rebuild2.py`) and the SHA1s match the manifest `FileHash` **exactly**:
  - `Retrac.exe` → `f7fb5fd06d8b86da6d995c1dced62b64be5b0078`
  - `RetracService.exe` → `50a1a627155c0e92853b79309bb6f1635e81f9f5`
- Rebuilt files are byte-identical to the installed binaries (same SHA256) in `rebuilt\`.

---

## 8. Legacy Retrac 3.0.13 (Tauri/Rust)

Extracted via `msiexec /a Retrac_3.0.13_x64_en-US.msi` → `legacy-msi\PFiles\Retrac\retrac.exe` (27,315,448 B).
- Different stack from 4.x: **Tauri 1.x / Rust** (`tauri-runtime-wry`, `wry`, `window.ipc.postMessage`, cargo path `C:\Users\Frederik\.cargo\...`, `/retrac_banner.png`).
- MSI metadata: ProductName `Retrac 3.0.13`, UpgradeCode `{FB76F93D-3D12-57C7-85F1-360AA3C36CFB}`, ProductCode `{8638F244-7326-4667-8400-E035604C8B3E}`, Manufacturer `retrac`.
- Signed by Lezah Limited (thumbprint `F12F50B37A1CFD87FBA2C4C1C358674AF616BA5E`).
- The 4.x service removes it on demand (`remove_legacy_launcher`) and migrates its session (`migration.*`, handover token `retrac-launcher-handover-v1`).

---

## 9. Reconstructed frontend (SPA)

- React + Vite single-page app; routes: `/app`, `/app/blog(/$id)`, `/app/compete/...`, `/app/developer`, `/app/islands/$mnemonic`, `/app/player/$accountId`, `/app/settings`, `/app/stats/{matches,tournaments}`, `/app/tracker`, `/app/updates/history`, plus `product/$id`.
- Styling via Tailwind-like utility classes; syntax highlighting (highlight.js) included in bundle.
- Store/tournament UI assets: `banners/*.webp` (Arsenal, Close Encounters, Domination, Endgame, One Shot, Slide, Sniper Shootout, Soaring), donation art (`donate/*`), rank/tournament icons.
- Native integration through `src/native/ipc.ts` → `__RETRAC_NATIVE__.invoke` + callbacks.

---

## 10. Artefact index (`retrac-decompiled\`)

```
Retrac.decompiled.c                 15,782-function launcher decompilation (20.8 MB)
RetracService.decompiled.c          10,290-function service decompilation (15.6 MB)
Uninstall.decompiled.c              NSIS uninstaller decompilation (159 KB)
Retrac.exe.commands.txt             99 bridge commands
Retrac.exe.events.txt               bridge events
Retrac.exe.strings.txt              ASCII strings
Retrac.exe.wstrings.txt             UTF-16 strings
Retrac.exe.rva-strings.tsv          strings with RVA/offset
Retrac.exe.rtti-project.txt         RTTI class inventory
RetracService.exe.*                 same set for the service
RetracLauncher-4.9.manifest         launcher update manifest
rebuilt\Retrac.exe                  CDN rebuild (sha1 verified)
rebuilt\RetracService.exe           CDN rebuild (sha1 verified)
frontend\                           full reconstructed web UI (66 resources)
  assets\index-BqDy8G9S.js          live bundle
  assets\index-BqDy8G9S.pretty.js   beautified bundle (1.93 MB)
  assets\index-Czl_YF6U.css         stylesheet
bootstrap.js                        extracted native-bridge bootstrap JS
installed.manifest.json             decompressed UE game build manifest (20.68 MB)
resources\                          raw dumped PE resources (launcher/service/uninstall)
Retrac\ , RetracService\ , Uninstall\   Ghidra projects
```

---

## 11. Security-relevant observations

- The privileged service authenticates pipe clients by PID→session mapping and restricts the pipe ACL, but the protocol itself is plaintext JSON (no per-message auth beyond the `hello` version check). Integrity of the launcher is enforced only through the initial client-process check and launcher self-update signature pinning.
- Launcher/service self-update is protected by SHA1 (manifest `FileHash`) **plus** Authenticode verification pinned to a single thumbprint (`8E9377…`) — SHA1 alone would be weak, but the pin closes the gap.
- Anti-cheat installer verifies `AleaService.exe` against **two** pinned thumbprints and refuses reparse points/hardlinks before running it as LocalSystem.
- `RedirectionGuard` is enabled; binaries are signed and timestamped; launcher hosts UI purely from embedded resources (no remote code in the UI shell).
- Session tokens are DPAPI-protected at rest; handover marker prevents cross-environment replay.
