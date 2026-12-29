# Verify the downloads match this source

You don't have to trust anyone blindly. Each release lists the SHA-256 of its files.

## Check a file you were given (no coding needed)

Windows, in a terminal, in the folder with the file:

```
certutil -hashfile PSOLauncher.exe SHA256
```

If the hash matches the one listed here (and on the release), your file is exactly the published one.

## Launcher - build 54 (current)

```
SHA256:  bd690446ca9f9429d65a0092e1437168a3f2fc713429fffbbd9e899d8d9939e4
file:    PSOLauncher.exe  (4,319,528 bytes, code-signed)
built from: launcher/ at this commit + the launcher's pictures (art.h, gpu_icon.h, app.ico)
compiler: ziglang 0.17.1
```

VirusTotal: [0 flags](https://www.virustotal.com/gui/file/bd690446ca9f9429d65a0092e1437168a3f2fc713429fffbbd9e899d8d9939e4) on December 28, 2026.

Build 54 has no server cards, opening hours or Servers tab any more, and when it cannot update itself it says why, offers the download and tries again. Like build 53 it is linked without debug information (`-s`). Since build 52 the launcher keeps everything in one folder, shows why Windows did not start the game, never runs as administrator and removes game files a newer list no longer names. Like build 51 it is only for PSO Phoenix. The PSO UE4 switch is gone, and minimize and close are at the top right. A file list that arrives cut off is downloaded again. It keeps the EU connection check and the saved DX11 or DX12 selection. Both options start the same Phoenix game executable. The launcher verifies the Phoenix client and performs the one-time team reset. It checks and repairs `psoac.dll` before play. It trusts only the server owner's key (strawZ, fingerprint 06A6 D22A 465F 22A1); see README, "Security".
The exe carries a code signature with a time stamp (Windows: Properties > Digital Signatures), so a build of your own from this source always has another hash than the published file.
Build 53 was the same source as build 52, linked without debug information. SHA-256 `1e9cab6808a641f54daf5a956e659c4409449221c8ad5e4fa30a0c433bd63647`, 4,341,544 bytes, code-signed.

Build 52 was the first one with everything in one folder. SHA-256 `1ebcf60905b6675b9d4ba27c1ca53666f46e430c6c826badfb35de09ac75ff6f`, 4,556,584 bytes, code-signed.

Build 51 was the first one only for PSO Phoenix. SHA-256 `1afa11a319c5319e826b75d827e7565a1cb177a585b006575c1bf9c411c3ec15`, 4,538,144 bytes, code-signed.

Build 50 added the EU connection check. SHA-256 `e4d5b2cf27a6a8f1b5773bea4e98af22e21d1bed24c07d731052fa6447b74ac8`, 4,630,304 bytes, code-signed.

Build 49 added the graphics API switch. SHA-256 `4d3ad6115282c4a4fcdb52e1cb53d6868e8d92d296a5366f62fdfc165ba7176d`, 4,627,232 bytes, code-signed.

Build 48 introduced Phoenix. SHA-256 `b6ab470023a4c4886047ebae256bc422733a23d2e5a4e705320fc0d56d0970d9`, 4,619,040 bytes, code-signed.

Build 47 previously served the original game. SHA-256 `017190f7895a44efbd95974ee46435f225cf0c09837749b65e0ad006c1a3315e`, 3,091,744 bytes, code-signed.

Build 46 introduced the new launcher layout, Friends in PSO and the backup connection. SHA-256 `c82abe514ad4b49db554f23a516b4bbd1ab8cdce19237c4d35db0cfbeba86993`, 3,087,136 bytes, code-signed.
Build 44 (previous: build 43 with time left on long checks, checks and downloads that go on after a restart, and pieces kept when a new version comes out in between): `c778e2a688eac18cde79a0d81f27fecd07363710e469060b364529f8759a3f29`, 1,823,520 bytes, code-signed (same key).
Build 43 (previous: build 42 with quick updates of the one game pak): `b7d1b9c8701b3168c6ad5b2b93cfcf259ee2eaae48fb49345832fa49ce51af46`, 1,815,328 bytes, code-signed (same key).
Build 42 (previous: build 40 with a living pitch in the "PSO UE4" look - `launcher/th_pso.h`; there is no build 41): code-signed copy, since 2026-12-15 `fc3de8f01c637edcd5935fe131bc279f4ecab6f4903966141180e31affa8c5ef`, 1,803,040 bytes; first copy, not code-signed, `564d2fbd81643b3833699afa28cec63fe3dd931b461c757ffff6b77ba5b24d43`, 1,787,392 bytes (same key).
Build 40 (previous: build 39 that finds out by itself why it can't reach the server, gets around a broken DNS, and can update one big game pak in small pieces; see README, "What the launcher does"): `5307a6d81a32bc9f7d5b6ffb9a4492dcc48f4997a86eb2a113827f87f19427e9`, 1,773,056 bytes (same key).
Build 39 (previous: build 37 with a seventh look, "PSO UE4", in the style of the game's own menus - `launcher/th_pso.h`; it is the standard look, and the look icons in Settings are small pictures): `14c0fd85bff32e0d0a8158497669794ebd899a98952e1395c8f24989f23aa73e`, 1,755,136 bytes (same key).
Build 37 (previous: build 36 with six looks to pick from in Settings: Floodlight, Aurora, Dusk, Abyss, Nebula, Sayo; the looks are drawn by `launcher/ui_kit.h` and `launcher/th_*.h`): `944389f60bbef40ea682cfa111c8453a60cdbc651b1bc436511760e9edbc31f5`, 1,164,288 bytes (same key).
Build 36 (previous: installs Pro Soccer Online 1.6.4 into its own folder from a second signed list, then offers to delete the old 2023 version): `a8bbf638d5e40e38b39f446004e9c3583f290daf6e2d4cc1dfc251609e1c4c30`, 821,248 bytes (same key).
Build 34 (previous: old layout back, theme picker, Uninstall button): `c8488ac0ab8e4b88ed8682c723281620d3be69c109ea04901203d030d68e4ad8`, 815,616 bytes (same key).
Build 32 (previous): `dfad3c5d51c61c66a11e0551c50459dfb5adee6dc28fd840dc93a2fec14c854a`, 754,176 bytes (same key).
Build 31 (previous): `3087e3ab72fc8594e53958bddb75ce3ff5532c773cf73ce62c92bae85f7319cb`, 754,176 bytes (same key).
Build 30 (previous, Christmas look): `5491a5a01da60b554982a6f8860b80744d73f2b29414661552ed4801607426d0`, 1,048,064 bytes (same key).
Build 28 (previous): `82cffdcc34aff63e463d7a20b4de57cbc1b5fd21d42702a9394207f033c78c20`, 1,376,768 bytes (trusted only the reviewer's key, Vxie, EC18 3E77 6C38 2447).
Build 27 (previous): `8334a7db552693ae95b716bc531dd3bf9b4006e9caede10946c5ae45099ad5c1`, 1,374,208 bytes.

Build 26 (previous): `3688a1ad7f4ea6386e26d59c916aac70eff382ab66dee4d4fd3e3a87db30cec8`, 1,371,648 bytes.
Build 25 (previous): `c9777ab5e964871fe5511a0b2ffb9c94c8081c29e413470a66e0a908c9f5c4e1`, 1,368,064 bytes.

The launcher's pictures (the big header image, background, logo and icon) are not in this repository, so a
rebuild from this source with your own pictures will differ from the release only in those embedded pictures.
Everything the launcher *does* is the code in `launcher/`.

## Old add-on (xinput1_3.dll)

Phoenix doesn't use this file. This part is about the earlier PSO UE4 version.

The add-on build is **reproducible**: compile `addon/` with the exact compiler and you get a byte-for-byte
identical file.

1. Install the exact compiler:  `pip install ziglang==0.17.1`
2. From the repo root, run `build-addon.bat`  (or the one command inside it).
3. Compare the printed SHA256 to the add-on hash of the matching release.

The code in `addon/` at this commit builds to:

```
SHA256:  b6202fd850ff0d92b978e59f04bb72c032375c2a5c2e46d0a52d5f67527c1b4f
file:    xinput1_3.dll
```

## What's not here

The match-server build of the add-on (run on the community's servers, not by players) is a separate, larger
binary and is not in this repo. See the README for the full list of what the add-on and launcher do.
