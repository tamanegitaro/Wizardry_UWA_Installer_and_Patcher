#!/bin/sh
# UWA Installer v1.0.6 - English and Japanese EXEs from the same source.
#   build/UWA_Installer_v1.0.6-base.exe     English
#   build/UWA_Installer_v1.0.6_JP-base.exe  Japanese (-DUWA_LANG_JA)
#
# Requirements: clang, lld-link, llvm-dlltool (LLVM 18 used for the release build), python3.
# No Windows SDK is needed: the import libraries are generated from importlibs/*.def
# (they only list Windows API names; they contain no Microsoft code).
set -eu
cd "$(dirname "$0")"
mkdir -p build

for def in importlibs/*.def; do
    name=$(basename "$def" .def)
    llvm-dlltool -m i386:x86-64 -d "$def" -l "build/$name.lib"
done
clang -target x86_64-pc-windows-msvc -c src/chkstk_x64.s -o build/chkstk_x64.obj

CFLAGS="-target x86_64-pc-windows-msvc -O2 -ffreestanding -fno-stack-protector -fno-builtin"
LINK="/nologo /Brepro /subsystem:windows /entry:wWinMainCRTStartup /nodefaultlib /machine:x64"
LIBS="chkstk_x64.obj kernel32.lib user32.lib gdi32.lib ole32.lib winmm.lib"

# Generated sources: resources and the Japanese string table (the generator
# stops the build if a displayed English string has no translation).
python3 -I tools/gen_rsrc_v1.0.6.py src/version_v1.0.6.s
python3 -I tools/gen_rsrc_v1.0.6.py --ja src/version_v1.0.6_JP.s
python3 -I tools/gen_lang_ja_v1.0.6.py integration/uwa_lang_ja_v105.inc

clang $CFLAGS -c uwa_installer_v1.0.6.c -o build/uwa_installer_v1.0.6.obj
clang $CFLAGS -DUWA_LANG_JA -c uwa_installer_v1.0.6.c -o build/uwa_installer_v1.0.6_JP.obj
clang -target x86_64-pc-windows-msvc -c src/version_v1.0.6.s -o build/version_v1.0.6.obj
clang -target x86_64-pc-windows-msvc -c src/version_v1.0.6_JP.s -o build/version_v1.0.6_JP.obj
cd build
lld-link $LINK /out:UWA_Installer_v1.0.6-base.exe uwa_installer_v1.0.6.obj version_v1.0.6.obj $LIBS
lld-link $LINK /out:UWA_Installer_v1.0.6_JP-base.exe uwa_installer_v1.0.6_JP.obj version_v1.0.6_JP.obj $LIBS
echo "Built:"
sha256sum UWA_Installer_v1.0.6-base.exe UWA_Installer_v1.0.6_JP-base.exe
