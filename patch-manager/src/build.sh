#!/bin/sh
# Offline Windows x64 SDK-free build, Linux clang + lld-link. No Wine required.
set -eu
cd "$(dirname "$0")"
mkdir -p ../build
python3 generate_imports.py
CFLAGS="-target x86_64-pc-windows-msvc -Wall -Wextra -Wno-misleading-indentation -Wno-missing-field-initializers -O2 -std=c11 -funwind-tables -ffreestanding -fno-builtin -fno-stack-protector -finput-charset=UTF-8"
clang $CFLAGS -c patch_manager.c -o ../build/patch_manager.obj
clang $CFLAGS -DUPM_JP -c patch_manager.c -o ../build/patch_manager_jp.obj   # Japanese UI
clang -target x86_64-pc-windows-msvc -c chkstk.s -o ../build/chkstk.obj
llvm-rc /fo ../build/app.res app.rc   # manifest (Common Controls 6 visual styles, PerMonitorV2) + version info
llvm-rc /D UPM_JP /fo ../build/app_jp.res app.rc
cd ../build
LIBS="kernel32.lib user32.lib gdi32.lib shell32.lib ole32.lib comctl32.lib"
lld-link /nologo /Brepro /subsystem:windows /entry:wWinMainCRTStartup /nodefaultlib /machine:x64 /out:../UWA_Patch_Manager_v1.0.4.exe patch_manager.obj chkstk.obj app.res $LIBS
lld-link /nologo /Brepro /subsystem:windows /entry:wWinMainCRTStartup /nodefaultlib /machine:x64 /out:../UWA_Patch_Manager_v1.0.4_JP.exe patch_manager_jp.obj chkstk.obj app_jp.res $LIBS
