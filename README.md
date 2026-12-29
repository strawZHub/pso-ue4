# PSO Phoenix launcher

This is the source code of the launcher for **PSO Phoenix**, the community version of *Pro Soccer Online* on Unreal Engine 4.

**The launcher is open source. The game is not:** *Pro Soccer Online* belongs to Skywall Studios. This project isn't affiliated with or endorsed by them.

## Is it safe?

- **Signed:** the launcher carries a code signature. You can see it in Windows with right click > Properties > Digital Signatures.
- **Scanned:** build 54 had 0 flags on December 28, 2026: [VirusTotal](https://www.virustotal.com/gui/file/bd690446ca9f9429d65a0092e1437168a3f2fc713429fffbbd9e899d8d9939e4).
- **Checkable:** [VERIFY.md](VERIFY.md) shows how to compare your download with the published fingerprint.
- **Your Steam account:** it never asks for your Steam password. It reads your Steam name and play time only on your PC and sends them nowhere.
- **The warning of builds 51 and 52** was a false alarm. A leftover debug file name (`PSOLauncher.pdb`) set off Bitdefender's detection, which several other programs use too. Builds since 53 are made without it. If your antivirus blocked the launcher, download it again.

## Use it

Open the Play tab and press Install or Play. Choose **DX11** or **DX12** below Play. The launcher remembers the choice for your next start. DX12 is the default. Before the first launch, copy the SaveGames folder under %LOCALAPPDATA%\ProSoccerOnline\Saved if you want to keep the previous team and kit saves. The first launch resets those slots.

## What is in here

| Folder | What it is |
|---|---|
| `launcher/` | `PSOLauncher.exe` (**build 54**, the one players use): installs and updates the game files from a PSO server (since build 36: Pro Soccer Online 1.6.4 as one game, no add-on, in its own folder; since build 37: looks to pick from in Settings; since build 39: a seventh look in the style of the game's own menus, which is the standard one; since build 40: it finds out by itself why it can't reach the server and gets around a broken DNS), starts the game, hides while you play and comes back when the game closes. While the game is running, the launcher automatically checks the UDP connection to the EU server. Normal play continues if the check is unavailable. **Download it from [Releases](../../releases).** |
| `addon/` | The **old** add-on (`xinput1_3.dll`) of the earlier PSO UE4 version. **Phoenix doesn't use it.** It stays here for reference, see the end of this page. |

**Not included, on purpose:**
- The game itself (executable, `.pak` files, art) and the Phoenix changes to it. *Pro Soccer Online* belongs to Skywall Studios. You need a copy on Steam.
- The server, database, owner panel and admin tools.

## What the launcher does

So nobody has to guess (everything is in `launcher/psolauncher.c`):
- Talks to the community server `play.pso-ue4.com` over HTTPS for the file list, news and launcher updates. Since build 26 the server's certificate is checked by Windows like in a browser (Let's Encrypt); if it can't be verified, the launcher downloads nothing.
- Downloads nothing unless the file list is signed with the server owner's key (**strawZ**, see **Security** below).
- Downloads the game files into the folder you choose and checks each file's SHA-256 against the signed list. Big files come from the server's Cloudflare storage (`files.pso-ue4.com`) when available, otherwise from the server itself - either way the same SHA-256 check applies.
- When it can't reach the server (build 40+): it checks why by itself. For that it asks Cloudflare's `1.1.1.1` (then Google's `8.8.8.8`) over HTTPS for the address of the server's name, and may send one empty request to `pso-ue4.com` to see whether other sites answer. If the name lookup was the problem it connects to the looked-up address - still under the server's name, with the same certificate check. Nothing but the server's name is sent to those services.
- When Windows itself can't look the server's name up (build 40+), it asks whether it may set this PC's DNS to Cloudflare's `1.1.1.1` so the game can connect too. Only on **Yes**, and after Windows' own permission prompt, Windows' own `netsh` changes the DNS servers of the adapter your internet goes through (`win_safe.h`). Since build 52 the launcher never starts itself as administrator, and it loads DLLs only from Windows' own System32 folder. You can set it back in Windows Settings (DNS server assignment: Automatic).
- Can update one big game pak in small pieces (build 40+): pieces you already have are copied from your own files, the rest is downloaded, and the result must match the SHA-256 in the signed list. Since build 43 it remembers the result of a full check (`files164.pieces` next to `launcher.log`), so the next update only reads, downloads and writes the part that changed; the whole file's SHA-256 is still worked out and compared first. Since build 44 a long check shows the time left, a stopped check or download goes on where it was after a restart, and a new version published in the middle of a download keeps the pieces that are already there. Old add-on paks (`ProSoccerOnline-WindowsNoEditor_*.pak`, `ZZZ_PSO_3_P.pak`) that the signed list no longer names are removed afterwards.
- Reads your Steam account name, avatar, Pro Soccer Online play time and achievements from your own Steam folder (`steamstats.h`, read only) to show them in the launcher window ("Your Steam account"), only once Steam is running. It does not sign in to Steam and never asks for a password; none of that is sent anywhere.
- Starts the game, hides while you play, and checks for updates when the game closes. It can replace itself with a newer launcher build from the server, but only with the exact file (size and SHA-256) named in the signed list. When that fails, it says why and offers the download (build 54+).
- On Linux/Mac (Wine, Proton) it finds the real Steam folder; it recognises Wine by the `HKCU\Software\Wine` registry key Wine creates.
- Checks `psoac.dll` against the signed file list before starting the game. A missing or damaged copy triggers a repair. If the DLL disappears again, the launcher stops and records the error in `launcher.log`.
- Draws its window with the graphics card (build 46+): Direct3D 11, its shaders compiled at start with Windows' `d3dcompiler_47.dll` (`gpu_glass.h`, `gpu_scene.h`, `th_loader.h`). Without a usable graphics card it uses Windows' software renderer (WARP), and without that the older drawing. It draws nothing while the window is behind other windows or minimised.
- **Friends in PSO** (build 46+): while its window is open and the game is not running, it connects to the Steam app on your PC as Pro Soccer Online (app 1583320, through a copy of the game's own `steam_api64.dll` in `%LOCALAPPDATA%\PSO Phoenix\Launcher`) and reads which of your Steam friends are in Pro Soccer Online. So Steam shows you in Pro Soccer Online while the launcher is open. The names stay on your PC. It lets go of Steam before the game starts, while the game runs, and while the launcher is hidden or minimised.
- **Playing now** (build 46+): while the game runs, the launcher's regular question to the server (every 20 s) carries a header `X-PSO-Open` with a random number made fresh each time the launcher starts, so the server can count how many players have the game open. Nothing else is in it.
- **Backup way in** (build 46+): when the server can't be reached the normal way, nor through the name lookup above, it tries a backup address: the one the server last named (kept as `backup=` in `%LOCALAPPDATA%\PSO Phoenix\Launcher\launcher-settings.txt`), otherwise the one built in (`BACKUP_SERVER` in `psolauncher.c`). The same signed list and SHA-256 checks apply. It writes that address (only the name) to `%LOCALAPPDATA%\ProSoccerOnline\Saved\PsoBackupHost.txt` for the game.
- Logs to `%LOCALAPPDATA%\PSO Phoenix\Launcher\launcher.log`.
- Keeps everything in `%LOCALAPPDATA%\PSO Phoenix` (build 52+): the game in `Phoenix`, its own files in `Launcher`. The older `UE4PSO` folder is renamed, not downloaded again, and nothing of yours is deleted; a game folder you chose yourself stays (`tidy.h`). Game files that a newer signed list no longer names are removed (`gone.h`: a fixed list, nothing else).
- When Windows does not start the game, it shows the error Windows gave and what helps (`start_error.h`).
- The fonts are Space Grotesk and, since build 46, Inter (both SIL Open Font License 1.1; see the notes at the top of `fonts.h` and `font_inter.h`).

## Security (launcher build 26+)

- **Transport:** HTTPS with normal certificate checking (no "accept any certificate" flags, no fallback to a bare IP address).
- **Signed file list (build 29+):** every file list must be signed by the server owner (**strawZ**) with an
  ECDSA P-256 key that only exists on his PC. The signed text is `PSO-FILES-1`, then one line per game file
  `path<TAB>size<TAB>sha256` (sorted by path), then `@launcher<TAB>size<TAB>sha256` for the launcher the server hands out.
  The server passes the signature on as `"sig3"` in `/launcher/manifest3`; the launcher rebuilds the same text and checks it with the
  only key built into it (`FILES_PUB` in `launcher/psolauncher.c`, fingerprint **06A6 D22A 465F 22A1**, also shown in the launcher's
  Settings). Without that signature nothing is downloaded and no launcher update is taken. State of the current list: https://play.pso-ue4.com/approval
- **1.6.4 list (build 36+):** the 1.6.4 game is a second list with the same rules and the same key: the text starts with
  `PSO-FILES-164`, the server passes the signature on as `"sig4"` in `/launcher/manifest4`, and the launcher installs it into its
  own folder (`%LOCALAPPDATA%\PSO Phoenix\Phoenix`, before build 52 `%LOCALAPPDATA%\UE4PSO\Game164`). Its newest signed text is [`file-list-164.txt`](file-list-164.txt).
- **What changed on 2026-11-30:** build 28 accepted only the signature of an independent reviewer (Vxie, key fingerprint
  EC18 3E77 6C38 2447). From build 29 on the server owner signs updates himself again, so updates are no longer checked by a
  second person - they are still signed, logged in `UPDATES.md`, and the launcher's source is here. Build 28 launchers keep
  receiving the last list the reviewer approved and show a notice to download the new launcher.
- Builds 26/27 checked an earlier owner key (`"sig"`), retired on 2026-11-27.
- **Files:** SHA-256 per file (SHA-1 is only kept as the file's name on the Cloudflare storage).
- **Public update log:** every signed list is recorded in [`UPDATES.md`](UPDATES.md) (what changed, with SHA-256) and the newest signed text is [`file-list.txt`](file-list.txt), so the whole update history is public.
- **Check it yourself:** `python launcher/verify_file_list.py` checks the server's list and signature with the same rules
  (add `--164` for the 1.6.4 list);
  `python launcher/verify_file_list.py "<your game folder>"` also checks every installed file against it.
- Owner's public key (X || Y): `69b94607842639cece2586248fbf3b221fdd38361d92d8122816bf1c72cdfcf8e45c3988860fdb90de4dfc070abecea863a9e8f0ca12eec776ccdc620cdccc3e`
- Not covered: the very first download of the launcher itself - check its SHA-256 against the release (see VERIFY.md).

## Building

You need [Zig](https://ziglang.org/) (used as a C compiler for Windows), or `pip install ziglang` and use `python -m ziglang`.

**Old add-on** (not used by Phoenix)
```
cd addon
zig cc -target x86_64-windows-gnu pso_addon.c xinput1_3.def -lwinhttp -luser32 -lgdi32 -lgdiplus -lws2_32 -lwinmm -shared -O2 -o xinput1_3.dll
```

**Launcher**
1. Put your own pictures (the list is at the top of `make_art.py`) and `app.ico` in `launcher/` and run `python make_art.py`; it writes `art.h` and `gpu_icon.h`. The images are not included.
2. The server address is `DEFAULT_SERVER` in `psolauncher.c` (`play.pso-ue4.com`). For your own server, change it or put `server=<address>` in a `PSOLauncher.ini` next to the exe.
3. Build (zig 0.17.1, `pip install ziglang==0.17.1`):
```
cd launcher
python -m ziglang cc -target x86_64-windows-gnu -O2 -DUNICODE -municode -s -Wl,--subsystem,windows psolauncher.c app.rc -lws2_32 -lwinhttp -lbcrypt -ldwmapi -lshell32 -lshlwapi -lole32 -lgdi32 -luser32 -lgdiplus -ladvapi32 -o PSOLauncher.exe
```
(`-Wl,--subsystem,windows` matters: without it zig makes a command-prompt program.)

## The old add-on

Everything in this part is about the earlier PSO UE4 version. Phoenix doesn't install or load this file.

The old game loaded `xinput1_3.dll` from `Binaries\Win64`. All XInput functions are forwarded to `pso_core.dll` (see `addon/xinput1_3.def`), so controllers keep working.

The add-on then read the game's UE 4.27 reflection data (UObject / UProperty layout) to find the game's widgets and objects, and changed them through the game's own functions on the game thread. It only works with the game builds it was written for (`refl.h` checks the exe size and disables itself otherwise).

What it changed besides looks:
- **Stamina:** the player's own stamina refills 5% faster (`stamina.h`). The match servers apply the same bonus to everyone, so nobody gains over anyone else.
- **Stutter:** the engine's memory clean-up interval is raised from 61 s to 15 min by one line in the game's `Engine.ini` (`gc_interval_setup` in `pso_addon.c`). A `pso-keep-gc.txt` file in `%LOCALAPPDATA%\UE4PSO` leaves the file alone.
- **Region label:** the Custom Lobbies lists read "NA (Virginia)" instead of "NA (Ohio)" (`region.h`).

Files:
- `theme.h`: the colour engine (Sun / Moon), the in-game switch, hover handling, scoreboard and icons.
- `tags2.h`: coloured / rainbow name tags and chat colours (the tag list comes from the server's `/pso-tags`).
- `goalfx.h`, `d3dfx.h`: the goal effects. They are drawn inside the game's own picture (a Direct3D 11 `Present` hook) and the sounds are made in code. `clown_pcm.h` is the one recorded sound, arranged from the CC0 VSCO 2 Community Edition sample library.
- `clown3d.h`: the clown effect on the goalkeeper (wig, white face, red nose).
- `goaltab.h`, `goalvid.h`, `goalsync.h`: the effect picker in the menu, the Goal Effects row in Settings > Video, and sharing each player's choice through the server.
- `region.h`: the region label.
- `stamina.h`: the stamina bonus (the file also holds the match-server half).
- `refl.h`: minimal UE 4.27 reflection (object array, names, properties).
- `uidump.h`, `watchdog.h`: troubleshooting helpers (a list of the menu's widgets on request; a note in the log if the game stops responding).
- `launcher_upd.h`: replaces an older launcher with a newer build from the server.

Settings are saved in `%LOCALAPPDATA%\UE4PSO` (`theme.txt`, `goalfx-on.txt`, ...), and the log is `pso-addon.log` in the same folder.

The released `xinput1_3.dll` was built from a larger private tree with the match-server side, which isn't in this repository. `pso_core.dll`, the file it forwarded to, isn't either.

## License

GPL-3.0: see `LICENSE`. You can use and change this code, but anything you publish that's based on it must also be open source under GPL-3.0, with credit.

**Please don't use the names "PSO UE4" and "PSO Phoenix" or their logos for your own fork.**

*Pro Soccer Online* is a trademark of its owners. This project isn't affiliated with or endorsed by Skywall Studios.
