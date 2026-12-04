#!/usr/bin/env python3
"""UWA Patch Manager verification: package contents, UI translation, no game data and no Japanese
translation feature in the distribution, the real engine code (CRT filter, CGA mode) on a
synthetic UWA folder, and the byte-patch core test. Game files are not needed.
usage: python3 -I tests/verify.py <Release dir>      (run after src/build.sh)"""
import os, re, struct, subprocess, sys, tempfile
from pathlib import Path
P = Path(__file__).resolve().parents[1]
REL = Path(sys.argv[1]) if len(sys.argv) > 1 else P.parent / 'Release'
VER = '1.0.4'
checks = []
def check(ok, why):
    checks.append(bool(ok)); print(('PASS ' if ok else 'FAIL ') + why)

exe = (REL / ('UWA_Patch_Manager_v%s.exe' % VER)).read_bytes()
o = struct.unpack_from('<I', exe, 0x3c)[0]
check(exe[:2] == b'MZ' and exe[o:o + 4] == b'PE\0\0' and struct.unpack_from('<H', exe, o + 4)[0] == 0x8664, 'Release EXE is Windows x64 PE32+')
check(exe == (P / ('UWA_Patch_Manager_v%s.exe' % VER)).read_bytes(), 'Release EXE equals the source build')
jexe = (REL / ('UWA_Patch_Manager_v%s_JP.exe' % VER)).read_bytes()
check(jexe == (P / ('UWA_Patch_Manager_v%s_JP.exe' % VER)).read_bytes(), 'Japanese UI EXE equals the source build')
check('バグ修正'.encode('utf-16-le') in jexe and 'バグ修正'.encode('utf-16-le') not in exe, 'Japanese EXE has the Japanese UI; English EXE has none')
src = (P / 'src' / 'patch_manager.c').read_text(encoding='utf-8')
untr = [m for m in re.findall(r'(?<!TR\()L"([A-Z][a-z]+ [a-z][^"]{8,})"', src) if 'eligible entries' not in m]
check(not untr, 'every user-visible English sentence has a Japanese text (%s)' % untr[:3])
check('CRT_SCALER "normal2x"' in src and 'values[1]=CRT_SCALER' in src, 'CRT filter writes scaler = normal2x')
check('CRT_SCALER_LEGACY "hardware_none"' in src, 'RC7 hardware_none still recognised (upgrade path)')
check('SysTabControl32' in src and (P / 'src' / 'app.manifest').read_text().count('Microsoft.Windows.Common-Controls') == 1 and b'Microsoft.Windows.Common-Controls' in exe, 'standard tab control + embedded visual styles manifest')
ico = (P / 'src' / 'app.ico').read_bytes(); n_ico = struct.unpack_from('<H', ico, 4)[0]
imgs = [ico[struct.unpack_from('<I', ico, 6 + 16 * k + 12)[0]:][:struct.unpack_from('<I', ico, 6 + 16 * k + 8)[0]] for k in range(n_ico)]
check(n_ico == 7 and all(im in exe and im in jexe for im in imgs) and 'cls.hIcon=LoadIconW(g_instance,(LPCWSTR)(ULONG_PTR)1)' in src and '1 ICON "app.ico"' in (P / 'src' / 'app.rc').read_text(), 'program icon (src/app.ico) in both EXEs and on the main window')
check('g_panel=CreateWindowExW(WS_EX_CLIENTEDGE|WS_EX_COMPOSITED' in src, 'scroll viewport is composited (double-buffered)')
check('TR(L"Bug Fix",' in src and 'TR(L"Display",L"表示")' in src and 'TAB_COUNT 2' in src, 'two tabs: Bug Fix, Display')
check(len(re.findall(r'\{\d,KIND_(?:DSK|WIZ5|CRT|GOLD|CGA),', src)) == 25, '25 rows (13 fixes, 7 CRT, 5 CGA)')
# the Japanese translation feature is not part of this program or package
check(not re.search(r'KIND_JP|wizjp|DOSBox-X_JP|wjgen|japanese\.inc', src, re.I), 'source has no Japanese translation feature')
for b, name in ((exe, 'English'), (jexe, 'Japanese')):
    check(not any(w.encode('utf-16-le') in b for w in ('DOSBox-X_JP', 'WizJP', '日本語化')), '%s EXE has no Japanese translation feature' % name)
check(not (REL / 'Patches' / 'Japanese').exists() and not list(REL.rglob('*.wjr')) and not list(REL.rglob('*_ja.tsv')) and not list(REL.rglob('*.wjf')), 'no translation data, recipes or font in the package')
for f in ('WIZ1.DSK', 'WIZ5.COM', 'ASCII.KRN', 'WIZARD.EXE', 'WING32.DLL'): check(not list(REL.rglob(f)), f + ' is not distributed')
with tempfile.TemporaryDirectory() as td:
    t = Path(td); env = dict(os.environ, ASAN_OPTIONS='detect_leaks=0')
    for jp in ([], ['-DUPM_JP']):
        e = subprocess.run(['gcc', '-D__declspec(x)=', '-DUPM_ENGINE_ONLY', '-fshort-wchar', '-std=gnu11', '-O1', '-g', '-fsanitize=address,undefined', '-w'] + jp +
                           [str(P / 'tests' / 'engine_test.c'), '-o', str(t / 'engine_test')])
        r = subprocess.run([str(t / 'engine_test'), str(REL), str(t / ('w' + str(len(jp)))), str(P / 'tests' / 'fixtures')], stdout=subprocess.PIPE, text=True, env=env) if e.returncode == 0 else None
        if r: print('   ' + r.stdout.strip().replace('\n', '\n   '))
        check(r is not None and r.returncode == 0, 'engine test (CRT filter, CGA mode, sanitizers)%s' % (', Japanese UI build' if jp else ''))
    c = subprocess.run(['gcc', '-D__declspec(x)=', '-DUPM_ENGINE_ONLY', '-fshort-wchar', '-std=gnu11', '-O1', '-fsanitize=address,undefined', '-w',
                        str(P / 'tests' / 'test_rc5_byte_core.c'), '-o', str(t / 'rc5')])
    r = subprocess.run([str(t / 'rc5')], stdout=subprocess.PIPE, text=True, env=env) if c.returncode == 0 else None
    check(r is not None and r.returncode == 0, 'byte-patch core test (DSK/WIZ5/Gold)')
print('checks:', len(checks), 'passed:', sum(checks), 'failed:', len(checks) - sum(checks))
sys.exit(0 if all(checks) else 1)
