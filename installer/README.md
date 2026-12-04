# UWA Installer 1.0.6 — source

Native 64-bit Windows program written in C without a C runtime. One source file builds two EXEs:

| Output | Release name | UI |
|---|---|---|
| `build/UWA_Installer_v1.0.6-base.exe` | `UWA_Installer_v1.0.6.exe` | English |
| `build/UWA_Installer_v1.0.6_JP-base.exe` | `UWA_Installer_v1.0.6_JP.exe` | Japanese (`-DUWA_LANG_JA`) |

The language is fixed at build time. Install behaviour, options, file names and shortcut names are identical in both EXEs.

## Build

Requirements: `clang`, `lld-link`, `llvm-dlltool` (the release was built with Ubuntu clang/LLD 18.1.3) and `python3`.

```sh
sh build.sh
python3 -I tests/test_v1.0.6.py
```

`build.sh` generates the import libraries from `importlibs/*.def`, the resources (`src/version_v1.0.6*.s`: version information, manifest and the program icon `src/uwa_installer.ico`; generated, not committed) and the Japanese string table (`integration/uwa_lang_ja_v105.inc`), then compiles and links. With LLVM 18.1.3 the result is byte-identical to the released EXEs:

```
a93b94e5086baefe0bbed9cafafad48a4d92c4cb24d2969f8dcacdf6002af7ce  UWA_Installer_v1.0.6.exe
58f6357834cbe7947c8db908291464a1edb0841b067c0786389bcf04794c6db3  UWA_Installer_v1.0.6_JP.exe
```

Other compiler versions produce working but different bytes.

## Source map

| Path | Contents |
|---|---|
| `uwa_installer_v1.0.6.c` | Main program and the original-style main window |
| `integration/uwa_ui_v105.inc` | Install / Uninstall dialogs |
| `integration/uwa_std_dialogs_v105.inc` | Standard Windows look (Common Controls v6, manifest ID 2) and `uwa_tr()` translation |
| `integration/uwa_runtime_v105.inc` | Wizardry I–VII install, shared DOSBox-X, launchers, shortcuts |
| `integration/uwa_gold_*.inc`, `uwa_w15_gold_*`, `uwa_w67_*` | Wizardry Gold and per-game install logic |
| `integration/uwa_lang_ja_v105.inc` | **Generated** — do not edit |
| `tools/lang_ja_v1.0.6.py` | Japanese UI string table. Every English string shown on screen must be listed here; the build stops otherwise. Strings that are not shown (file names, arguments) go into `NOT_UI`. |
| `tools/gen_rsrc_v1.0.6.py`, `tools/gen_lang_ja_v1.0.6.py` | Generators for version resources and the string table |
| `src/` | Stack-probe helper and the program icon (`uwa_installer.ico`, made by `icons/make_app_icons.py`) |
| `importlibs/` | Windows API name lists for `llvm-dlltool` |
| `tests/test_v1.0.6.py` | Static regression checks |
| `reference/` | v1.0.3 main source and v1.0.4 runtime, used only by the regression test to prove that the main window and runtime did not change unexpectedly |
| `Files/` | Data that ships next to the EXEs (see below) |

### Important rules

- The main window is created **outside** the Common Controls v6 activation context so that the original UWA screen keeps its look. v6 is activated only between `uwa_std_begin()` and `uwa_std_end()` for the installer's own dialogs. Keep the manifest at RT_MANIFEST **ID 2**; ID 1 would apply v6 to the whole process.
- Do not pass file names, shortcut names, launcher names or command-line arguments through `uwa_tr()`.
- The CD game data is never redistributed. The installer reads the main-window dialog template and bitmaps from `SETUP.EXE` on the user's CD at run time.

## `Files/` folder

| Path | In this repository | In the release ZIP |
|---|---|---|
| `Files/InstallOptions.ini` | ✅ | ✅ default state of the completion check boxes |
| `Files/Runtime/Config/` | ✅ | ✅ DOSBox-X configurations, key maps and launcher configurations |
| `Files/Gold/WIZGOLD_REFERENCE_SHA256.tsv` | ✅ | ✅ hashes used to verify the user's CD |
| `Files/Licenses/` | ✅ | ✅ GPL text, where the source code is (`SOURCE_CODE.txt`) and DOSBox-X source information, Pirata One font license (`PirataOne-OFL.txt`, for the launcher icons) |
| `Files/Runtime/*.exe` | ❌ build from [`../launcher`](../launcher) | ✅ |
| `Files/DOSBox-X.zip` | ❌ third-party binary | ✅ unmodified DOSBox-X 2026.07.02 |
| `Files/WING32.DLL` | ❌ Microsoft binary | ✅ redistributable WinG runtime (Gold only) |
| `Files/wgup.exe` | ❌ | ❌ supplied by the user (optional) |

Gold installation requires administrator rights because `WING32.DLL` is copied to the Windows system folder (`SysWOW64` on 64-bit Windows). The installer accepts only `WING32.DLL` with SHA-256 `bb1f552e2525e784b61d2fe0ca23f3402adec05aa5f92f4c1dfbea3966a84cbb` and stops before changing anything if it is missing or different. The shared system DLL is not removed on uninstall.
