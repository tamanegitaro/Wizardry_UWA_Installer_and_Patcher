#!/usr/bin/env python3
"""Static regression for UWA Installer v1.0.6.
- Wizardry 1-5 CGA option removed (svga_s3 CONF only, no Files/Runtime/Config/CGA)
- English and Japanese EXEs from one source (UWA_LANG_JA at build time)
- standard themed dialogs only for installer-owned windows; original main window untouched
- VERSIONINFO structurally valid; Common Controls v6 only as manifest id 2
- program icon (src/uwa_installer.ico) in both EXEs
"""
from pathlib import Path
import struct, subprocess, sys, difflib
root = Path(__file__).resolve().parent.parent
main = (root/'uwa_installer_v1.0.6.c').read_text()
ui = (root/'integration/uwa_ui_v105.inc').read_text()
rt = (root/'integration/uwa_runtime_v105.inc').read_text()
std = (root/'integration/uwa_std_dialogs_v105.inc').read_text()
gold_launcher = (root/'integration/uwa_gold_launcher_v0187r8.inc').read_text()
old_main = (root/'reference/uwa_installer_v1.0.3.c').read_text()
exe = (root/'build/UWA_Installer_v1.0.6-base.exe').read_bytes()
cfg = root/'Files/Runtime/Config'
checks = []
def ck(name, cond):
    checks.append(name)
    if not cond: raise AssertionError(name)
def section(t, a, b): return t[t.index(a):t.index(b)]
def u16(s): return s.encode('utf-16-le')

# ---- CGA option removed --------------------------------------------------
for n in range(1, 8):
    data = (cfg/f'Wizardry{n}_dosbox-x.conf').read_bytes()
    ck(f'Wizardry {n} CONF is svga_s3', data.count(b'machine                   = svga_s3') == 1 and b'machine                   = cga' not in data)
ck('no Files/Runtime/Config/CGA folder', not (cfg/'CGA').exists())
for name, text in (('UI', ui), ('runtime', rt), ('main', main)):
    code = '\n'.join(l for l in text.splitlines() if not l.lstrip().startswith(('/*', '*')))
    ck(f'no CGA code in {name}', 'CGA' not in code and 'cga' not in code)
ck('no CGA text in the EXE', u16('CGA') not in exe)
ck('installer options back to four bits (parent and child)', '((hi<<4)|lo)&15:0' in ui and 'g_uwa_install_options=flags&15;' in ui and '&31' not in ui)
ck('only Gold has the fourth option row', 'BOOL gold=(game==8),optional=gold;' in ui and 'WORD count=(WORD)(optional?11:10);' in ui)
ck('Wizardry 1-5 / 6-7 install flow', 'if(game<=5){if(!uwa_install_w15_after_confirm(owner,game))return FALSE;}' in ui and 'else if(!uwa_install_w67_after_confirm(owner,game))return FALSE;' in ui)
ck('Gold update option kept', '#define UWA_OPT_GOLD_UPDATE 8' in rt and 'g_uwa_v017_game==8&&g_uwa_v017_update_ready' in ui)
ck('Gold launcher SHA = original launcher (Gold keeps its original icon)', 'launcher_sha="588098dd9ef037df' in gold_launcher and 'prev_launcher_sha="c130d07f300c460c' in gold_launcher)

# ---- English and Japanese EXEs (language fixed at build time) -------------
jp = (root/'build/UWA_Installer_v1.0.6_JP-base.exe').read_bytes()
ck('language fixed at build time by UWA_LANG_JA', '#ifdef UWA_LANG_JA\n#define UWA_JA_BUILD 1' in std and 'static const BOOL g_uwa_ja=UWA_JA_BUILD;' in std)
ck('no run-time language detection or switch', 'GetUserDefaultUILanguage' not in std and '--uwa-lang' not in ui and '--uwa-lang' not in std)
ck('English text returned unchanged in the English build', 'if(!s||!g_uwa_ja)return s;' in std and 'if(!s||!g_uwa_ja||exact!=s)return exact;' in std)
ck('font and button width follow the language', '#define UWA_DLG_FONT (g_uwa_ja?L"Yu Gothic UI":L"Segoe UI")' in std and '#define UWA_STD_BW ((short)(g_uwa_ja?64:50))' in std)
ck('all message boxes go through the translator', 'text=uwa_tr_msg(text,tbuf);caption=uwa_tr_msg(caption,cbuf);' in std and '#define MessageBoxW uwa_std_message_box' in std)
ck('runtime-built messages: fragments of 20+ characters only', 'if(len>=20&&len>best_len)' in std)
gen = subprocess.run([sys.executable, '-I', str(root/'tools/gen_lang_ja_v1.0.6.py'), '/dev/null'], capture_output=True, text=True)
ck('translation table: every key in source, nothing untranslated', gen.returncode == 0)
ck('English EXE: English UI, no Japanese text, Segoe UI', u16('Install Wizardry') in exe and u16('インストール') not in exe and u16('Sego') in exe and u16('Yu G') not in exe)
ck('Japanese EXE: Japanese UI text, Yu Gothic UI', u16('インストール') in jp and u16('Yu G') in jp and u16('Sego') not in jp)
jpe = int.from_bytes(jp[0x3c:0x40], 'little')
ck('Japanese EXE PE 64-bit', jp[:2] == b'MZ' and jp[jpe+4:jpe+6] == b'\x64\x86')
names = ('Ultimate Wizardry Archives', 'DOSBox-X.zip', 'Wizardry #1 Proving Grounds of the Mad Overlord.exe', 'Wizardry #7 Crusaders of the Dark Savant.conf')
ck('file and shortcut names stay English in both EXEs', all(u16(n) in exe and u16(n) in jp for n in names))
rt_old = (root/'reference/uwa_runtime_v104_i18n.inc').read_text()
diff = [l for l in difflib.unified_diff(rt_old.splitlines(), rt.splitlines(), lineterm='', n=0) if l[:1] in '+-' and l[:3] not in ('+++', '---')]
ck('runtime v105 = v104 minus CGA (no other additions)', all(l.startswith('-') or l.startswith('+ *') or l.startswith('+/*') for l in diff))

# ---- standard dialogs / original main window ------------------------------
ck('active includes', [l for l in main.splitlines() if l.startswith('#include')] ==
   ['#include "integration/uwa_std_dialogs_v105.inc"'] +
   [l.replace('uwa_runtime_v103_cga_option', 'uwa_runtime_v105').replace('uwa_ui_v103_cga_option', 'uwa_ui_v105')
    for l in old_main.splitlines() if l.startswith('#include')])
for a, b in [('static INT_PTR dialog_proc(', 'static void initialize_dpi_compat('), ('static BOOL enum_child(', 'static ButtonAsset*find_button('), ('static void paint_bitmap(', 'static void size_and_center_dialog(')]:
    new = section(main, a, b).replace('uwa_tr(L"The Ultimate Wizardry Archives Installer v1.0.6")', 'L"The Ultimate Wizardry Archives Installer v1.0.3"')
    ck('main window code unchanged from v1.0.3: ' + a.split('(')[0].split()[-1], new == section(old_main, a, b))
ck('main window created outside the v6 context', 'uwa_std_begin' not in main[main.index('void wWinMainCRTStartup(void){'):])
ck('main window title', 'Installer v1.0.6' in main)
ck('no legacy MS Shell Dlg', 'MS Shell Dlg' not in ui and 'w=uwa_putw(w,9);w=uwa_putws(w,UWA_DLG_FONT);' in ui)
ck('dialogs centered on owner', '|UWA_DS_CENTER)' in ui)
ck('standard metrics', 'const short W=300,M=7,BW=UWA_STD_BW,BH=14,GAP=4;' in ui and 'const short W=300,M=7,BW=UWA_STD_BW,BH=14,GAP=4,BY=43;' in ui)
ck('sunken client-edge edits', ui.count('UWA_WS_EX_CLIENTEDGE,') == 2 and 'WS_BORDER|ES_READONLY' not in ui)
ck('install and uninstall dialogs inside v6 context', ui.count('cookie=uwa_std_begin();') == 2 and ui.count('uwa_std_end(cookie);') == 3)
ck('default button focused', 'uwa_std_focus(h,UWA_INSTALL_BUTTON);' in ui and 'uwa_std_focus(h,IDOK);' in ui)
ck('missing-CD notice is a standard message box', 'uwa_missing_cd_proc' not in ui)
inst = section(ui, 'static BOOL uwa_v017_install_dialog(', 'static BOOL uwa_v017_game_work(')
unin = section(ui, 'static BOOL uwa_v0187r3_choose_uninstall_folder(', 'static BOOL uwa_v0187r3_uninstall_game_core(')
rows = lambda t: t.count('p=uwa_add_item') + t.count('p=uwa_std_add_item_ex')
ck('install template rows = 10 + Gold row', rows(inst) == 11 and 'if(gold){' in inst)
ck('uninstall template rows', rows(unin) == 5 and 'uwa_std_dialog_header(w,5,' in unin)

# ---- PE / resources ---------------------------------------------------------
pe = int.from_bytes(exe[0x3c:0x40], 'little')
ck('PE 64-bit', exe[:2] == b'MZ' and exe[pe+4:pe+6] == b'\x64\x86')
def vs_strings(b, o):
    out = {}
    def walk(o):
        L, vl, t = struct.unpack_from('<HHH', b, o); k = o+6; e = k
        while b[e:e+2] != b'\0\0': e += 2
        key = b[k:e].decode('utf-16le'); v = (e+5) & ~3
        if t == 1 and vl: out[key] = b[v:v+vl*2-2].decode('utf-16le'); v += vl*2
        elif vl: out[key] = b[v:v+vl]; v += vl
        v = (v+3) & ~3
        while v < o+L: v = (walk(v)+3) & ~3
        return o+L
    return out, walk(o)-o
vi = exe.find(u16('VS_VERSION_INFO')) - 6
vs, vlen = vs_strings(exe, vi)
ck('VERSIONINFO parses to its declared length', vlen == struct.unpack_from('<H', exe, vi)[0])
ck('VERSIONINFO 1.0.6.0', vs.get('FileVersion') == '1.0.6.0' and vs.get('ProductVersion') == '1.0.6.0' and vs.get('OriginalFilename') == 'UWA_Installer_v1.0.6.exe')
off = exe.find(bytes.fromhex('bd 04 ef fe'))
ck('fixed file version 1.0.6.0', struct.unpack_from('<6I', exe, off)[2:] == (0x10000, 0x60000, 0x10000, 0x60000))
def resources(pe):
    # minimal PE resource directory reader: {type: {id: bytes}}
    po = struct.unpack_from('<I', pe, 0x3C)[0]; nsec = struct.unpack_from('<H', pe, po + 6)[0]
    opt = struct.unpack_from('<H', pe, po + 20)[0]; sec = po + 24 + opt
    rva = struct.unpack_from('<I', pe, po + 24 + 112 + 2 * 8)[0]   # PE32+ data directory 2
    secs = [struct.unpack_from('<8sIIII', pe, sec + 40 * i) for i in range(nsec)]
    def off(r):
        for _, vs, va, rs, ro in secs:
            if va <= r < va + max(vs, rs): return r - va + ro
        raise ValueError(r)
    base = off(rva)
    def entries(o):
        n = sum(struct.unpack_from('<HH', pe, base + o + 12))
        return [struct.unpack_from('<II', pe, base + o + 16 + 8 * i) for i in range(n)]
    out = {}
    for t, to in entries(0):
        for i, io in entries(to & 0x7FFFFFFF):
            (_, lo), = entries(io & 0x7FFFFFFF)
            dr, size = struct.unpack_from('<II', pe, base + lo)
            out.setdefault(t, {})[i] = pe[off(dr):off(dr) + size]
    return out
res = resources(exe)
ck('Common Controls v6 only as manifest id 2', list(res.get(24, {})) == [2] and b'Microsoft.Windows.Common-Controls' in res[24][2])
ico = (root/'src/uwa_installer.ico').read_bytes()
def icon_ok(r):
    n = struct.unpack_from('<H', ico, 4)[0]; g = r.get(14, {}).get(1, b'')
    if list(r.get(14, {})) != [1] or len(g) != 6 + 14 * n or g[:6] != ico[:6]: return False
    for k in range(n):
        size, off_ = struct.unpack_from('<II', ico, 6 + 16 * k + 8)
        if g[6 + 14 * k:6 + 14 * k + 12] != ico[6 + 16 * k:6 + 16 * k + 12] or struct.unpack_from('<H', g, 6 + 14 * k + 12)[0] != k + 1: return False
        if r.get(3, {}).get(k + 1) != ico[off_:off_ + size]: return False
    return True
ck('program icon (RT_GROUP_ICON 1 + RT_ICON, same images as src/uwa_installer.ico)', icon_ok(res))
ck('activation context from id 2', 'UWA_STD_MANIFEST_ID 2' in std and 'CreateActCtxW' in std)

jvi = jp.find(u16('VS_VERSION_INFO')) - 6
jvs, jvlen = vs_strings(jp, jvi)
ck('Japanese VERSIONINFO valid (1.0.6.0, _JP name, 0411/04B0)', jvlen == struct.unpack_from('<H', jp, jvi)[0] and jvs.get('FileVersion') == '1.0.6.0' and jvs.get('OriginalFilename') == 'UWA_Installer_v1.0.6_JP.exe' and jvs.get('Translation') == bytes.fromhex('1104b004'))
ck('Japanese EXE has the v6 manifest too', b'Microsoft.Windows.Common-Controls' in jp)
ck('Japanese EXE has the same program icon', icon_ok(resources(jp)))
print(f'v1.0.6 checks PASS: {len(checks)}')
for c in checks: print('PASS', c)
