# UWA Tools — The Ultimate Wizardry Archives Installer & Patch Manager

**日本語の説明はこちら → [README_JP.md](README_JP.md)**

Unofficial, fan-made tools for playing **The Ultimate Wizardry Archives (UWA)** on modern Windows 10/11.

| Tool | Version | What it does |
|---|---|---|
| **UWA Installer** | 1.0.6 | Installs Wizardry I–VII and Wizardry Gold from **your own** UWA CD-ROM to a modern Windows PC, with DOSBox-X and per-game launchers. |
| **UWA Patch Manager** | 1.0.4 | Optional bug fixes, CRT display filters and a CGA mode, applied to the games installed by UWA Installer. |

Both tools come in an English (`.exe`) and a Japanese (`_JP.exe`) edition. The two editions behave identically; only the on-screen text differs.

<img width="452" height="324" alt="image" src="https://github.com/user-attachments/assets/aed49778-7948-48c1-90ad-bc02afd65b59" />

---

## ⚠️ Important: you need your own copy of the game

- **You must own a legitimate copy of _The Ultimate Wizardry Archives_ CD-ROM** (a physical disc, or a disc image you made from your own disc).
- **This project does not distribute the games.** No Wizardry game program, game data, artwork, music, manuals or other material from the UWA CD is included in this repository or in any release. The author will not provide game files — please do not ask.
- These tools only work on files that you install from your own disc. Nothing is downloaded from the internet.

### What is (and is not) in this repository

The repository and the release packages were checked so that they contain **no copyrighted material belonging to third parties other than freely licensed or redistributable software** (DOSBox-X, shaders, the WinG runtime and the Pirata One font — see [Third-party components](#third-party-components)):

- ❌ No game executables, disk images, data files, graphics, sound or text from the UWA CD.
- ❌ No Wizardry Gold 1.1b updater (`wgup.exe`) and no *Where Are We?* utility.
- ✅ Patches are stored only as the **bytes this project changes** (a few dozen bytes per fix, plus new code written for this project). They are useless without your own game files, and every patch verifies the exact original bytes before it changes anything.
- ✅ The UWA Installer's main window uses the dialog layout and pictures **loaded at run time from the `SETUP.EXE` on your own CD**; none of that artwork is stored in this repository.

---

## Contents

- [Download](#download)
- [Requirements](#requirements)
- [UWA Installer](#uwa-installer)
- [UWA Patch Manager](#uwa-patch-manager)
- [Building from source](#building-from-source)
- [Repository layout](#repository-layout)
- [License](#license)
- [Third-party components](#third-party-components)
- [Disclaimer](#disclaimer)

---

## Download

Get the ready-to-use packages from the **[Releases](../../releases)** page:

| File | Contents |
|---|---|
| `UWA_Tools_Installer_v1.0.6_Patch_Manager_v1.0.4.zip` | Both tools, each in its own folder:<br>`UWA_Installer_v1.0.6\` — `UWA_Installer_v1.0.6.exe`, `UWA_Installer_v1.0.6_JP.exe`, `readme.txt`, `Files\` (DOSBox-X, launchers, configuration, WinG runtime)<br>`UWA_Patch_Manager_v1.0.4\` — `UWA_Patch_Manager_v1.0.4.exe`, `UWA_Patch_Manager_v1.0.4_JP.exe`, `readme.txt`, `readme_JP.txt`, `Patches\`, `Licenses\` |
| `dosbox-x-dosbox-x-v2026_07_02.zip` | Unmodified DOSBox-X 2026.07.02 source code (the GPL corresponding source for the DOSBox-X bundled with the installer). Not needed to use the tools. |

Extract the tools ZIP **completely**. Keep each EXE next to its `Files\` / `Patches\` folder.

## Requirements

- Windows 10 or 11, 64-bit
- **The Ultimate Wizardry Archives CD-ROM** (your own copy), in a CD/DVD drive or mounted from your own disc image in a virtual drive with a drive letter
- OpenGL-capable graphics for the CRT filters (optional)

---

## UWA Installer

The UWA Installer replaces the original 1998 setup program, which does not work on modern 64-bit Windows.

- Installs **Wizardry I, II, III, IV, V, VI, VII and Wizardry Gold** from your UWA CD.
- Wizardry I–VII run in a bundled, pre-configured **DOSBox-X 2026.07.02**. One shared copy of DOSBox-X is used by all seven games.
- Each game gets a launcher (`Wizardry #1 Proving Grounds of the Mad Overlord.exe`, …) plus optional desktop and Start-menu shortcuts.
- Default install folder: `C:\Games\UWA` (administrator rights are requested only if you choose a protected folder, or for Wizardry Gold).
- Uninstall is available from the same program; save files are treated with care, but **please back up your saves** before reinstalling or uninstalling.

<img width="377" height="246" alt="image" src="https://github.com/user-attachments/assets/e3b6eeb9-9291-4c81-92bf-4592249a0e6a" />

<img width="550" height="266" alt="image" src="https://github.com/user-attachments/assets/f1e9638a-657d-4a78-8597-a9d552799659" />

### How to install

1. Extract the tools ZIP and open the `UWA_Installer_v1.0.6` folder. Keep the EXEs, `readme.txt` and the whole `Files` folder together.
2. Insert your UWA CD (or mount your own disc image).
3. Run `UWA_Installer_v1.0.6.exe` (English) or `UWA_Installer_v1.0.6_JP.exe` (Japanese).
4. Pick a game, choose the install folder and click **Install**.
5. Start the game with its launcher or shortcut.

### Wizardry Gold and WING32.DLL

Wizardry Gold is a Windows game that needs Microsoft's redistributable **WinG** runtime (`WING32.DLL`). The release ZIP includes it as `Files\WING32.DLL`; it is not stored in this repository (like the other binaries, it is only part of the release package).

When you install Wizardry Gold, the installer asks for administrator rights and copies `WING32.DLL` to the Windows system folder (`SysWOW64` on 64-bit Windows). An existing different copy is backed up first. Only the known file is accepted (SHA-256 `bb1f552e2525e784b61d2fe0ca23f3402adec05aa5f92f4c1dfbea3966a84cbb`); the shared DLL is left in place when Gold is uninstalled. Wizardry I–VII do not need it.

### Wizardry Gold 1.1b update (optional, recommended)

The official Wizardry Gold 1.1b updater (`wgup.exe`) is not included either. If you obtain it yourself and place it at `Files\wgup.exe`, the installer offers an **"Update to 1.1b"** option. The installer does not download anything and only accepts the known file:

```
SHA-256: 13a86216ecd8a50043d108cb6e025da129f6d013eae729cd3d7a4a22bd6f7eda
```

### Where Are We? (optional)

The third-party *Where Are We?* automapper for Wizardry I–V is not included; get it from its own site (<https://www.eskimo.com/~edv/lockscroll/WhereAreWe/>). If you install it yourself, it can be started together with DOSBox-X from the launcher configuration (see [launcher/README-ja.txt](launcher/README-ja.txt) and `launcher/Examples/`).

For *Where Are We?* to follow the games running in DOSBox-X, change these settings in *Where Are We?* (**View → Options**):

| Tab | Setting | Value |
|---|---|---|
| **Play** | Aggressively auto-switch | **On** |
| **DOSBox** | DOSBox memory quick-scan only (check only known memory offsets) | **Off** |

---

## UWA Patch Manager

Run the Patch Manager **after** installing the games with UWA Installer. It finds your install folder (default `C:\Games\UWA`, or use **Browse**) and shows one tab per category. Each entry has **Apply**, **Remove** and **Details** buttons.

<img width="696" height="536" alt="image" src="https://github.com/user-attachments/assets/26fb56c0-9456-42fe-ae3e-78d0e7b17023" />

### Bug Fix tab

| Game | Fix |
|---|---|
| Wizardry I–III | **RNG Bias Fix (Stat Loss on Level-Up)**, KANDI Spell Fix, Resurrection Status Fix |
| Wizardry I | Priest's Ring Drop Fix |
| Wizardry IV | Resurrection Status Fix |
| Wizardry V | Bidirectional Character Transfer (to/from Wizardry I, II, III and V) |
| Wizardry Gold | Fullscreen & Window Scaling v0.2 (Alt+Enter, 8:5 scaling, letterboxing, mouse correction) |

The **RNG Bias Fix** addresses the long-standing problem of the DOS versions of Wizardry I–III where ability scores keep dropping at level-up: the game's random number generator is broken (only 128 of 32,768 values occur), which skews the level-up rolls. The one-byte fix corrects the generator itself, so other chance-based events (combat, traps) also use properly distributed random numbers.

Every patch checks the exact bytes it is going to change. If your file is not in a known state, Apply and Remove are disabled ("Unsupported / Modified"); the tool never forces a patch. A backup is made on the first Apply in `<UWA>\PatchManager\Backups`. **Back up your `SAVE*.DSK` files before playing.**

### Display tab

- **CRT filter** (Wizardry I–VII): CRT-Hyllian, CRT-Lottes Fast or CRT-Geom Tweaked (requires OpenGL). Only the `[sdl] output` and `[render] scaler/glshader` lines of the game's DOSBox-X configuration are changed; Remove restores them.
- **CGA mode** (Wizardry I–V): **Apply** switches DOSBox-X to an emulated CGA video card (`machine = cga`); **Remove** restores the previous value. Not included in Apply All / Remove All.

<img width="696" height="536" alt="image" src="https://github.com/user-attachments/assets/b224750f-6bd6-41b3-a529-c94244405c67" />

<img width="322" height="279" alt="image" src="https://github.com/user-attachments/assets/e4f8f4a3-9dff-4d13-84c5-70457df2025e" />
<img width="322" height="279" alt="image" src="https://github.com/user-attachments/assets/444f0766-129f-46d7-95ab-b08969ed299a" />

---

## Building from source

All programs are plain C without a C runtime and are cross-built on Linux with LLVM. **No Windows SDK and no Wine are required**: the import libraries are generated from lists of Windows API names. Both builds below were verified to reproduce the released EXEs **byte for byte** with Ubuntu clang/LLD 18.1.3.

### UWA Installer

Requirements: `clang`, `lld-link`, `llvm-dlltool` (LLVM 18), `python3`.

```sh
cd installer
sh build.sh                     # -> build/UWA_Installer_v1.0.6-base.exe, build/UWA_Installer_v1.0.6_JP-base.exe
python3 -I tests/test_v1.0.6.py # static regression checks (54 items)
```

The `-base.exe` files are the released `UWA_Installer_v1.0.6.exe` / `UWA_Installer_v1.0.6_JP.exe`. Any English text shown on screen must also be added to `tools/lang_ja_v1.0.6.py`; the build stops if a translation is missing. See [installer/README.md](installer/README.md).

### UWA Patch Manager

Requirements: `clang`, `lld-link`, `llvm-rc` (LLVM 18), `python3`.

```sh
cd patch-manager/src
sh build.sh                     # -> patch-manager/UWA_Patch_Manager_v1.0.4.exe and _JP.exe
cd .. && python3 -I tests/verify.py <release folder>   # 24 checks
```

See [patch-manager/README.md](patch-manager/README.md).

### Game launchers

The per-game launchers are a small C# (.NET Framework 4.x) program (GPL-2.0-or-later). Build on Windows with `launcher/Source/Build.ps1`. See [launcher/README.md](launcher/README.md) for how the released launcher EXEs relate to this source.

---

## Repository layout

```
.
├── README.md / README_JP.md
├── LICENSE                      GNU GPL version 2
├── THIRD_PARTY_NOTICES.md       components not written for this project
├── icons/                       generator of the Installer and Patch Manager program icons
├── installer/                   UWA Installer (C source, build script, tests)
│   ├── Files/                   data shipped next to the installer (configs, licenses, reference hashes)
│   ├── importlibs/              Windows API name lists (.def) used to generate import libraries
│   └── reference/               earlier sources used only by the regression test
├── launcher/                    per-game launcher (C# source, icons, configs)
├── patch-manager/               UWA Patch Manager (C source, build script, tests, patch data)
│   ├── Patches/                 byte patches and CRT shaders
│   └── Licenses/                license texts shipped with the Patch Manager
└── docs/
    ├── RELEASING.md             how the release ZIPs are assembled
    └── images/                  screenshots for this README
```

Binary files that are not built from this repository (DOSBox-X itself, the built launchers, `WING32.DLL`) are only in the release ZIPs. See [docs/RELEASING.md](docs/RELEASING.md).

---

## License

The UWA Installer, UWA Patch Manager, the launchers and the patch data written for this project are released under the **GNU General Public License, version 2 or (at your option) any later version** (GPL-2.0-or-later) — the same license as DOSBox-X. See [LICENSE](LICENSE).

This license covers only the work created for this project. It does **not** cover:

- the Wizardry games and anything on the UWA CD (they belong to their respective rights holders and are not included here);
- the third-party components listed below, which keep their own licenses.

## Third-party components

These components were **not** written for this project. They are listed here so that their licenses are easy to tell apart from the project's own license. Full details: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

| Component | Where | License |
|---|---|---|
| DOSBox-X 2026.07.02 (DOSBox-X Team) | installer release ZIP (`Files\DOSBox-X.zip`) | GPL-2.0-or-later |
| Fonts and files bundled with the official DOSBox-X distribution (Sarasa Gothic, WenQuanYi bitmap fonts, Nouveau IBM, inpout32, …) | installer release ZIP, unchanged | their own licenses, as distributed with DOSBox-X |
| Microsoft WinG runtime (`WING32.DLL`) | release ZIP (`Files\WING32.DLL`), Wizardry Gold only | Microsoft redistributable runtime; © Microsoft Corporation |
| Pirata One font (Rodrigo Fuenzalida, Nicolas Massi) | numbers on the #1–#7 launcher icons and lettering on the program icons; unmodified font file in `launcher/Source/Icons/tools/fonts/` | SIL Open Font License 1.1 |
| CRT-Hyllian (Hyllian) | `patch-manager/Patches/Shaders/crt-hyllian.glsl` | MIT |
| CRT-Lottes Fast (Timothy Lottes, adapted by hunterk) | `patch-manager/Patches/Shaders/crt-lottes-fast.glsl` | Unlicense (public domain) |
| CRT-Geom Tweaked (cgwg, Themaister, DOLLS) | `patch-manager/Patches/Shaders/crt-geom.tweaked.glsl` | GPL-2.0-or-later |

## Disclaimer

- This is an **unofficial fan project**. It is not affiliated with, endorsed by, or supported by the owners of Wizardry, Sir-Tech, Interplay, Drecom, Atari, or the DOSBox-X Team.
- *Wizardry* is a registered trademark of Drecom Co., Ltd. All game titles, names and content are the property of their respective rights holders.
- The software is provided **"as is", without warranty of any kind** (see sections 11–12 of the GPL). Always keep backups of your game files and save files.
- The release builds have been verified by static tests and byte-for-byte rebuilds; please report problems on the [Issues](../../issues) page.
