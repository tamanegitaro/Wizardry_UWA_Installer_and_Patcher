Wizardry Gold v1.1b -> Fullscreen / Window Scaling v0.2
=======================================================

UWA Patch Manager RC5 uses a byte-local patch manifest compiled into the EXE.
The BPS file WIZARD_1.1b_to_FS.bps is included only as a historical/manual
reference. The manager does NOT need it when applying or removing the patch.

Source: WIZGOLD\WIZARD.EXE (from the authorized wgup.exe v1.1b update),
        expected file length 729,088 bytes.
Target: Fullscreen / Window Scaling v0.2,
        expected file length 730,624 bytes.

Runtime patch test: 19 exact changed byte spans, 34 bytes in total, plus
1,536 bytes appended in a .fsfix PE section; valid MZ/PE header required.
An unknown value at a modified address disables both Apply and Remove.
Unrelated game bytes are NOT compared, overwritten or restored.

Apply: verify size, PE header, known pre-patch byte spans; save a safety
backup if one does not exist; rewrite only those spans and append 1,536 bytes.
Remove: verify size, PE header, known post-patch byte spans and the entire
1,536-byte appended section; restore only old byte spans and truncate the
known section. A clean original backup is not required for removal.

The patch adds Alt+Enter fullscreen switching, proportional 8:5 scaling,
letterboxing and mouse-coordinate correction. The added code may require
Windows compatibility testing before final release.

No game executable is included. The user must own an authorized installation.
