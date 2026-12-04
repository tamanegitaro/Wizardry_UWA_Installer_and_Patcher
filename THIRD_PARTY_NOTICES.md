# Third-party notices

The project's own work (UWA Installer, UWA Patch Manager, the launchers and the patch data) is licensed under GPL-2.0-or-later — see [LICENSE](LICENSE).

The components below were **not** written for this project and keep their own licenses.

## Not included: game content and other proprietary files

- **The Wizardry games / The Ultimate Wizardry Archives CD-ROM.** Not included in this repository or in any release. Users must use their own legitimate copy. *Wizardry* is a registered trademark of Drecom Co., Ltd.; the games and their content belong to their respective rights holders.
- **wgup.exe (Wizardry Gold 1.1b updater).** Not included. Optional; users supply their own copy.
- **Where Are We?** Not included. Optional third-party utility.

## DOSBox-X 2026.07.02

- Authors: The DOSBox Team, the DOSBox-X Team and contributors
- License: GNU General Public License, version 2 or (at your option) any later version
- Upstream: https://dosbox-x.com/ — https://github.com/joncampbell123/dosbox-x
- Used in: UWA Installer release, `Files\DOSBox-X.zip` (unmodified DOSBox-X 2026.07.02, 32-bit Windows build)
- Corresponding source: the unmodified source archive `dosbox-x-dosbox-x-v2026_07_02.zip` is attached to every GitHub release of this project, next to the tools ZIP (also available from the upstream tag `dosbox-x-v2026.07.02`).

### Files bundled with the official DOSBox-X distribution

The DOSBox-X package in the installer release ZIP also contains files that come unchanged from the official DOSBox-X distribution, under their own licenses as distributed by the DOSBox-X project. The fonts and `inpout32.dll` are also contained in the DOSBox-X source archive (`contrib/fonts/`, `contrib/windows/installer/`). For example:

| File | Component |
|---|---|
| `SarasaGothicFixed.ttf` | Sarasa Gothic (SIL Open Font License 1.1) |
| `wqy_11pt.bdf`, `wqy_12pt.bdf` | WenQuanYi bitmap fonts (GPL-2.0 with font embedding exception) |
| `Nouveau_IBM.ttf` | Nouveau IBM font |
| `FREECG98.BMP` | Free PC-98 font bitmap distributed with DOSBox-X |
| `inpout32.dll` | InpOut32 (freeware, distributed with DOSBox-X) |
| `glshaders\*`, `shaders\*` | Shaders shipped with DOSBox-X (each file states its own license) |
| `languages\*.lng` | DOSBox-X translations |

See the DOSBox-X `README.txt`, `CHANGELOG.txt` and `COPYING_DOSBox-X.txt` in those folders, and the upstream repository, for details.

## Pirata One font

- © 2012 Rodrigo Fuenzalida and Nicolas Massi, with Reserved Font Name "Pirata"
- License: SIL Open Font License 1.1 — [`launcher/Source/Icons/tools/fonts/OFL-PirataOne.txt`](launcher/Source/Icons/tools/fonts/OFL-PirataOne.txt) (also `Files\Licenses\PirataOne-OFL.txt` in the installer release)
- Upstream: https://fonts.google.com/specimen/Pirata+One — https://github.com/google/fonts/tree/main/ofl/pirataone
- Used in: the numbers on the Wizardry #1–#7 launcher icons and the lettering on the UWA Installer and UWA Patch Manager program icons (also `patch-manager\Licenses\PirataOne-OFL.txt` in the Patch Manager release). The font file `launcher/Source/Icons/tools/fonts/PirataOne-Regular.ttf` (unmodified, SHA-256 `5347a2e1…1ecc0`) is included only so that `make_icons.py` and `icons/make_app_icons.py` can rebuild the icons; it is not part of any program and is not covered by the GPL.

## Microsoft WinG runtime (WING32.DLL)

- © Microsoft Corporation. Redistributable WinG 1.0 runtime.
- Used in: UWA Installer release, `Files\WING32.DLL` (not stored in this repository). Installed to the Windows system folder only when Wizardry Gold is installed; required by Wizardry Gold.
- SHA-256: `bb1f552e2525e784b61d2fe0ca23f3402adec05aa5f92f4c1dfbea3966a84cbb`
- Not covered by this project's GPL license.

## CRT shaders (UWA Patch Manager, `patch-manager/Patches/Shaders/`)

The shader files are unmodified; keep their source headers intact.

| Shader | Authors | License | License text |
|---|---|---|---|
| `crt-hyllian.glsl` | Hyllian (2011–2016) | MIT | `patch-manager/Licenses/LICENSE-MIT-CRT-HYLLIAN.txt` |
| `crt-lottes-fast.glsl` | Timothy Lottes; RetroArch adaptation by hunterk | Unlicense / public domain | `patch-manager/Licenses/LICENSE-UNLICENSE-CRT-LOTTES.txt` |
| `crt-geom.tweaked.glsl` | cgwg, Themaister, DOLLS (2010–2012) and contributors | GPL-2.0-or-later | `patch-manager/Licenses/LICENSE-GPL-2.0.txt` |

Sources: the DOSBox-X repository (`contrib/glshaders/`) and https://github.com/dosbox-staging/dosbox-shaders.

## Other data

- `installer/Files/Gold/WIZGOLD_REFERENCE_SHA256.tsv` — SHA-256 hashes and file names used to verify files on the user's own CD. It contains no game data.
- `installer/importlibs/*.def` — lists of Windows API function names used to generate import libraries. They contain no Microsoft code.
