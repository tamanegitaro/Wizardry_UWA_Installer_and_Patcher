# UWA Patch Manager v1.0.0 RC5 — Byte-oriented patching & bulk GUI

## Scope
Independent Windows x64 application designed specifically for the output of UWA Installer v1.0.0. Default installation root `C:\Games\UWA`. All eight titles stay expanded in a scrollable list. Top folder selector and bulk controls remain fixed.

## Patch rows and groups

| Group | Patch rows |
|---|---|
| Wizardry 1 | RNG / KANDI / Priest's Ring / Resurrection / CRT |
| Wizardry 2 | RNG / KANDI / Resurrection / CRT |
| Wizardry 3 | RNG / KANDI / Resurrection / CRT |
| Wizardry 4 | Resurrection / CRT |
| Wizardry 5 | Bidirectional Transfer / CRT |
| Wizardry 6 | CRT |
| Wizardry 7 | CRT |
| Wizardry Gold | Fullscreen / Window Scaling |

Total: 20 rows. Per-game group header has **Apply All** and **Remove All**. Global fixed header has **Apply All Games** and **Remove All Games**.

## Exact-byte status rules

Each DSK edit has a known offset and BEFORE and AFTER byte array. With proper DSK size, the patch is **Not Applied** if all its bytes equal BEFORE, **Applied** if all equal AFTER, and **Unsupported / Modified** if any required byte equals neither, or if a multi-byte/multi-span group has an inconsistent state. No unrelated data is compared.

WIZ5 and Gold similarly check their designated changed-byte spans. In addition they require either the correct pre-patch or post-patch file size; the post-patch variant must include the exact appended code region. The Gold EXE also requires an MZ/PE header. Changes outside these bytes are neither used for state detection nor overwritten. No whole-file SHA-256 is used. See `RC5_Patch_Byte_Offsets.csv` for all 34 changed byte ranges (11 DSK, 4 WIZ5, 19 Gold).

| Executable | Original size | Patched size | Changed byte ranges | Bytes in common part | Appended payload |
|---|---:|---:|---:|---:|---:|
| WIZ5.COM | 14,742 | 15,343 | 4 | 12 | 601 |
| WIZGOLD/WIZARD.EXE | 729,088 | 730,624 | 19 | 34 | 1,536 |

Full-byte read-back verification after atomic writes protects against partial output. Existing backups are never overwritten; surgical Remove does not depend on them. The appended payload must exactly match before a removal can truncate it.

CRT checks only `output` (`[sdl]`) and `scaler`/`glshader` (`[render]`) and its separately saved prior settings. Shader files are size/CRC32-checked as distribution assets (not installed game states).

## Apply All / Remove All behavior

An item is eligible for Apply if **Not Applied**, or if it is an existing managed CRT filter with a *different* selection chosen in the combo box. It is eligible for Remove if **Applied**. Missing, pending/incomplete, unsupported, already-correct rows are skipped. Buttons are disabled when no eligible rows exist.

After a single confirmation, the app rechecks each row immediately before changing it. Independent patches are applied/removed sequentially; one failing row does not modify other rows or stop later eligible operations. The footer shows completed/skipped/failed counts; the first failure is presented in one dialog.

**Important:** Apply All includes CRT filters. Users should choose the desired filter for each game first; the default is CRT-Hyllian. Remove All removes eligible game fixes *and* managed CRT filters.

## Native code and build

`src/patch_manager.c` is Win32 GUI and patch engine (no third-party runtimes). `src/patch_manifest.inc` contains only known changed bytes and two append-only code segments, *not* full copyrighted game binaries. `src/generate_byte_manifest.py` can regenerate it using user-supplied original WIZ5 COM, v1.0 BPS, original Gold 1.1b EXE and Gold fullscreen v0.2 EXE. Original binaries are never redistributed.

Build: `cd src && sh build.sh` (clang/lld-link on Linux for Windows x64). Tests: `python tests/verify_rc5.py`; optionally pass four owner-supplied real WIZ5/Gold file paths to additionally test exact binary equivalence.

## Risks and final validation

- Unsupported values at any required location disable both buttons. Never blindly patch a different product/revision.
- The DSK must be a fixed-size 320 KiB UWA disk image. This avoids patching arbitrary formats.
- `WIZ5.COM` and Gold EXE shape is also guarded by file size, and Gold by PE header. This cannot establish absolute provenance; explicitly requested byte-local matching trades strict full-file identity for tolerance of unrelated modifications.
- Verify GUI behavior, scrolling, administrative privileges, and in-game Gold fullscreen mouse/display operations on a Windows PC before declaring a final release.
