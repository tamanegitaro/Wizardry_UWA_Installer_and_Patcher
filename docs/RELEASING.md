# Release packaging

Each GitHub release has two assets: the tools ZIP (both programs, each in its own folder) and the DOSBox-X source ZIP. Binaries that are not built from this repository are only included in these ZIPs, never committed.

## 1. `UWA_Tools_Installer_v1.0.6_Patch_Manager_v1.0.4.zip`

One ZIP with two folders, `UWA_Installer_v1.0.6/` and `UWA_Patch_Manager_v1.0.4/`.

### `UWA_Installer_v1.0.6/`

```
UWA_Installer_v1.0.6.exe          installer/build/UWA_Installer_v1.0.6-base.exe
UWA_Installer_v1.0.6_JP.exe       installer/build/UWA_Installer_v1.0.6_JP-base.exe
readme.txt                        user readme (English, then Japanese)
Files/
  DOSBox-X.zip                    unmodified DOSBox-X 2026.07.02, 32-bit Windows build
  WING32.DLL                      Microsoft WinG runtime (SHA-256 bb1f552e…4cbb)
  InstallOptions.ini              installer/Files/
  Gold/WIZGOLD_REFERENCE_SHA256.tsv
  Licenses/GPL-2.0.txt, SOURCE_CODE.txt, DOSBox-X-source.txt, PirataOne-OFL.txt
  Runtime/*.exe                   launchers built from launcher/ (8 files)
  Runtime/Config/*                installer/Files/Runtime/Config/
```

**Do not include** `wgup.exe` or *Where Are We?*. Users add `wgup.exe` to `Files\` themselves.

### `UWA_Patch_Manager_v1.0.4/`

```
UWA_Patch_Manager_v1.0.4.exe
UWA_Patch_Manager_v1.0.4_JP.exe
readme.txt, readme_JP.txt
Licenses/                          patch-manager/Licenses/
Patches/
  REFERENCE_PATCHES.txt, WIZ5_UWA_Bidirectional_v1.0.bps, Gold/, Shaders/
```

Run `python3 -I patch-manager/tests/verify.py <the folder above>` before zipping (24 checks).

## 2. `dosbox-x-dosbox-x-v2026_07_02.zip`

The unmodified DOSBox-X source archive of tag `dosbox-x-v2026.07.02`
(https://github.com/joncampbell123/dosbox-x/archive/refs/tags/dosbox-x-v2026.07.02.zip).
Attaching it to every release keeps the GPL corresponding source of the bundled DOSBox-X (`Files\DOSBox-X.zip` in the installer package) available from the same place as the binaries (GPL-2.0 section 3). It is not committed to the repository: it is about 140 MB / 5,000+ files of upstream code that this project does not change, and the release asset is tied to the exact binaries of that release.

## Checklist

- [ ] Rebuild both programs and compare SHA-256 with the values in `installer/README.md` and `patch-manager/README.md` (or update them).
- [ ] `python3 -I installer/tests/test_v1.0.6.py` passes.
- [ ] No game files, game screenshots or `wgup.exe` in any ZIP.
- [ ] Release notes mention that the user needs their own UWA CD.
