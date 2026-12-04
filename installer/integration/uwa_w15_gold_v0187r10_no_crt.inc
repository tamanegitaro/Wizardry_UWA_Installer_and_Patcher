/*
 * UWA installer v0.11 - Wizardry 1..5 + Wizardry Gold install core.
 * Wizardry 1..5 CD ownership is based on the user-supplied post-install
 * reference tree:
 *   WIZn.COM, WIZn.DSK, SAVEn.DSK, WIZARDRY n.PIF
 *   plus CLUE4.TXT and CLUE FOR WIZARDRY 4.LNK for Wizardry 4.
 * Gold remains present in the source but is intentionally not wired for v0.11.
 */
#ifndef UWA_W15_GOLD_CORE_INCLUDED
#define UWA_W15_GOLD_CORE_INCLUDED 1

static wchar_t g_uwa_w15_root[UWA_PATH_CAP] = L"C:\\Games\\UWA\\Drive\\WIZARD15";
static wchar_t g_uwa_gold_root[UWA_PATH_CAP] = L"C:\\Games\\UWA\\WIZGOLD";

#define UWA_W15_MAX_FILES 6

static wchar_t uwa_digit_w(int n){ return (wchar_t)(L'0'+n); }
static void uwa_w15_filename(wchar_t *out,int cap,const wchar_t *prefix,int game,const wchar_t *suffix){
    int n;
    wcopy(out,cap,prefix); n=wlen(out);
    if(n<cap-1){ out[n++]=uwa_digit_w(game); out[n]=0; }
    wappend(out,cap,suffix);
}
static int uwa_w15_names(int game,wchar_t names[UWA_W15_MAX_FILES][64]){
    int n=0;
    if(game<1||game>5)return 0;
    uwa_w15_filename(names[n++],64,L"WIZ",game,L".COM");
    uwa_w15_filename(names[n++],64,L"WIZ",game,L".DSK");
    uwa_w15_filename(names[n++],64,L"SAVE",game,L".DSK");
    wcopy(names[n],64,L"WIZARDRY ");wappend_char(names[n],64,uwa_digit_w(game));wappend(names[n++],64,L".PIF");
    if(game==4){
        wcopy(names[n++],64,L"CLUE4.TXT");
        wcopy(names[n++],64,L"CLUE FOR WIZARDRY 4.LNK");
    }
    return n;
}
static void uwa_w15_paths(wchar_t *srcdir,wchar_t *dstdir){
    uwa_join(srcdir,UWA_PATH_CAP,g_disc_root,L"WIZARD15");
    wcopy(dstdir,UWA_PATH_CAP,g_uwa_w15_root);
}
static BOOL uwa_w15_preflight(int game,wchar_t *missing,int missingcap){
    wchar_t src[UWA_PATH_CAP],dst[UWA_PATH_CAP],names[UWA_W15_MAX_FILES][64],p[UWA_PATH_CAP]; int i,count;
    uwa_w15_paths(src,dst);count=uwa_w15_names(game,names);if(!count)return FALSE;
    for(i=0;i<count;i++){
        uwa_join(p,UWA_PATH_CAP,src,names[i]);
        if(!uwa_path_exists_file(p)){ if(missing)wcopy(missing,missingcap,names[i]); return FALSE; }
    }
    return TRUE;
}
static BOOL uwa_w15_is_installed(int game){
    wchar_t src[UWA_PATH_CAP],dst[UWA_PATH_CAP],names[UWA_W15_MAX_FILES][64],p[UWA_PATH_CAP];
    uwa_w15_paths(src,dst);if(!uwa_w15_names(game,names))return FALSE;uwa_join(p,UWA_PATH_CAP,dst,names[0]);return uwa_path_exists_file(p);
}
static BOOL uwa_w15_copy_managed(int game){
    wchar_t src[UWA_PATH_CAP],dst[UWA_PATH_CAP],names[UWA_W15_MAX_FILES][64],sp[UWA_PATH_CAP],dp[UWA_PATH_CAP]; int i,count;
    uwa_w15_paths(src,dst);count=uwa_w15_names(game,names);if(!count)return FALSE;
    if(!uwa_ensure_dir_tree(dst)) return FALSE;
    for(i=0;i<count;i++){
        uwa_join(sp,UWA_PATH_CAP,src,names[i]); uwa_join(dp,UWA_PATH_CAP,dst,names[i]);
        if(!CopyFileW(sp,dp,FALSE)) return FALSE;
        SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);
    }
    return TRUE;
}
static BOOL uwa_w15_delete_managed(int game){
    wchar_t src[UWA_PATH_CAP],dst[UWA_PATH_CAP],names[UWA_W15_MAX_FILES][64],dp[UWA_PATH_CAP]; int i,count; BOOL ok=TRUE;
    uwa_w15_paths(src,dst);count=uwa_w15_names(game,names);if(!count)return FALSE;
    for(i=0;i<count;i++){
        uwa_join(dp,UWA_PATH_CAP,dst,names[i]);
        if(uwa_path_exists_file(dp)){SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(dp))ok=FALSE;}
    }
    RemoveDirectoryW(dst);
    return ok;
}
static BOOL uwa_confirm_w15_install(HWND owner,int game){
    wchar_t missing[64]; int answer;
    if(game<1||game>5) return FALSE;
    if(!uwa_w15_preflight(game,missing,64)){
        MessageBoxW(owner,L"One or more required Wizardry files were not found in the UWA CD WIZARD15 folder.",L"Installation Error",MB_OK|MB_ICONERROR); return FALSE;
    }
    if(uwa_w15_is_installed(game)){
        answer=MessageBoxW(owner,L"Overwriting the existing installation will replace the SAVE disk and can delete old characters. Continue?",
                           L"The Ultimate Wizardry Archives Installer",MB_YESNO|MB_ICONQUESTION);
        if(answer!=IDYES) return FALSE;
    }
    return TRUE;
}
static BOOL uwa_install_w15_after_confirm(HWND owner,int game){
    if(game<1||game>5||!uwa_w15_preflight(game,(wchar_t*)0,0)){
        MessageBoxW(owner,L"The required Wizardry files are no longer available on the UWA CD.",L"Installation Error",MB_OK|MB_ICONERROR); return FALSE;
    }
    if(!uwa_ensure_dir_tree(g_uwa_root)||!uwa_ensure_dir_tree(g_uwa_game_root)||!uwa_w15_copy_managed(game)){
        MessageBoxW(owner,L"The Wizardry game files could not be copied.",L"Installation Error",MB_OK|MB_ICONERROR); return FALSE;
    }
    return TRUE;
}
static BOOL uwa_uninstall_w15(HWND owner,int game){
    int answer;
    if(game<1||game>5) return FALSE;
    if(!uwa_w15_is_installed(game)){
        MessageBoxW(owner,L"This game does not appear to be installed.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONINFORMATION); return TRUE;
    }
    answer=MessageBoxW(owner,L"Uninstalling this game will delete its SAVE disk and old characters. Continue?",
                       L"The Ultimate Wizardry Archives Installer",MB_YESNO|MB_ICONQUESTION);
    if(answer!=IDYES) return FALSE;
    if(!uwa_w15_delete_managed(game)){
        MessageBoxW(owner,L"Some Wizardry files could not be removed.",L"Uninstall Error",MB_OK|MB_ICONERROR); return FALSE;
    }
    MessageBoxW(owner,L"Uninstallation Complete.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONINFORMATION);
    return TRUE;
}

/* ----------------------------- Wizardry Gold ----------------------------- */

static BOOL uwa_gold_preserve_user_file(const wchar_t *name);

static inline BOOL uwa_copy_tree_all(const wchar_t *src,const wchar_t *dst){
    wchar_t pat[UWA_PATH_CAP],sp[UWA_PATH_CAP],dp[UWA_PATH_CAP]; WIN32_FIND_DATAW fd; HANDLE h;
    if(!uwa_ensure_dir_tree(dst)) return FALSE;
    uwa_join(pat,UWA_PATH_CAP,src,L"*"); h=FindFirstFileW(pat,&fd); if(h==INVALID_HANDLE_VALUE) return FALSE;
    do {
        if(uwa_is_dot_name(fd.cFileName)) continue;
        uwa_join(sp,UWA_PATH_CAP,src,fd.cFileName); uwa_join(dp,UWA_PATH_CAP,dst,fd.cFileName);
        if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){ if(!uwa_copy_tree_all(sp,dp)){FindClose(h);return FALSE;} }
        else { if(!CopyFileW(sp,dp,FALSE)){FindClose(h);return FALSE;} SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL); }
    } while(FindNextFileW(h,&fd));
    FindClose(h); return TRUE;
}
/* Gold is unusual because users can create saves directly inside the installed
 * tree.  Reinstall must refresh CD-managed runtime files while preserving a
 * pre-existing save/runtime file of a protected name. */
static BOOL uwa_copy_tree_gold_preserving_users(const wchar_t *src,const wchar_t *dst){
    wchar_t pat[UWA_PATH_CAP],sp[UWA_PATH_CAP],dp[UWA_PATH_CAP]; WIN32_FIND_DATAW fd; HANDLE h;
    if(!uwa_ensure_dir_tree(dst)) return FALSE;
    uwa_join(pat,UWA_PATH_CAP,src,L"*"); h=FindFirstFileW(pat,&fd); if(h==INVALID_HANDLE_VALUE) return FALSE;
    do {
        if(uwa_is_dot_name(fd.cFileName)) continue;
        uwa_join(sp,UWA_PATH_CAP,src,fd.cFileName); uwa_join(dp,UWA_PATH_CAP,dst,fd.cFileName);
        if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){
            if(!uwa_copy_tree_gold_preserving_users(sp,dp)){FindClose(h);return FALSE;}
        } else {
            if(uwa_path_exists_file(dp)&&uwa_gold_preserve_user_file(fd.cFileName)) continue;
            if(!CopyFileW(sp,dp,FALSE)){FindClose(h);return FALSE;}
            SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);
        }
    } while(FindNextFileW(h,&fd));
    FindClose(h); return TRUE;
}
static BOOL uwa_merge_and_remove_tree(const wchar_t *src,const wchar_t *dst){
    wchar_t pat[UWA_PATH_CAP],sp[UWA_PATH_CAP],dp[UWA_PATH_CAP]; WIN32_FIND_DATAW fd; HANDLE h;
    if(!uwa_path_exists_dir(src)) return TRUE;
    if(!uwa_ensure_dir_tree(dst)) return FALSE;
    uwa_join(pat,UWA_PATH_CAP,src,L"*"); h=FindFirstFileW(pat,&fd); if(h==INVALID_HANDLE_VALUE) return FALSE;
    do {
        if(uwa_is_dot_name(fd.cFileName)) continue;
        uwa_join(sp,UWA_PATH_CAP,src,fd.cFileName); uwa_join(dp,UWA_PATH_CAP,dst,fd.cFileName);
        if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){
            if(!uwa_merge_and_remove_tree(sp,dp)){FindClose(h);return FALSE;}
        } else {
            if(uwa_path_exists_file(dp)&&uwa_gold_preserve_user_file(fd.cFileName)){
                SetFileAttributesW(sp,FILE_ATTRIBUTE_NORMAL);
                if(!DeleteFileW(sp)){FindClose(h);return FALSE;}
                continue;
            }
            if(uwa_path_exists_file(dp)){SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(dp)){FindClose(h);return FALSE;}}
            if(!CopyFileW(sp,dp,FALSE)){FindClose(h);return FALSE;}
            SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);
            SetFileAttributesW(sp,FILE_ATTRIBUTE_NORMAL);
            if(!DeleteFileW(sp)){FindClose(h);return FALSE;}
        }
    } while(FindNextFileW(h,&fd));
    FindClose(h); return RemoveDirectoryW(src) || !uwa_path_exists_dir(src);
}
static BOOL uwa_write_gold_cddata(void){
    static const BYTE ini[] =
      "[CDDRIVE]\r\n"
      "DRIVENAME=D:\\WIZGOLD\r\n"
      "[INITS]\r\n"
      "TEXTMODE= B\r\n"
      "[INSTALL]\r\n"
      "TYPE=C\r\n"
      "[DELFILE]\r\n"
      "DONE=B\r\n";
    wchar_t p[UWA_PATH_CAP]; HANDLE h; DWORD32 wrote=0; unsigned n=(unsigned)(sizeof(ini)-1);
    uwa_join(p,UWA_PATH_CAP,g_uwa_gold_root,L"CDDATA.INI");
    h=CreateFileW(p,GENERIC_WRITE,0,(LPVOID)0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
    if(h==INVALID_HANDLE_VALUE) return FALSE;
    if(!WriteFile(h,ini,n,&wrote,(LPVOID)0)||wrote!=n){CloseHandle(h);return FALSE;}
    FlushFileBuffers(h); CloseHandle(h); return TRUE;
}
static BOOL uwa_gold_transform_layout(void){
    wchar_t base[UWA_PATH_CAP],sfx16[UWA_PATH_CAP],sfx[UWA_PATH_CAP],res[UWA_PATH_CAP];
    uwa_join(base,UWA_PATH_CAP,g_uwa_gold_root,L"BASEDATA");
    if(!uwa_merge_and_remove_tree(base,g_uwa_gold_root)) return FALSE;
    uwa_join(res,UWA_PATH_CAP,g_uwa_gold_root,L"RES");
    uwa_join(sfx16,UWA_PATH_CAP,res,L"SFX16"); uwa_join(sfx,UWA_PATH_CAP,res,L"SFX");
    if(!uwa_merge_and_remove_tree(sfx16,sfx)) return FALSE;
    return uwa_write_gold_cddata();
}
static BOOL uwa_gold_wizard_is_verified_11b(void){
    /* Known post-1.1b WIZARD.EXE from the verified UWA-derived/Steam payload. */
    static const char post[]="1c5680d4074856adb5e524fd147c38f0e335c6314e87a62ffea159e9dd2f6933";
    wchar_t p[UWA_PATH_CAP]; BYTE buf[65536],dig[32]; UWA_SHA256 c; HANDLE h; DWORD32 got;
    uwa_join(p,UWA_PATH_CAP,g_uwa_gold_root,L"WIZARD.EXE");
    h=CreateFileW(p,GENERIC_READ,FILE_SHARE_READ,(LPVOID)0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
    if(h==INVALID_HANDLE_VALUE)return FALSE;
    uwa_sha_init(&c);
    for(;;){got=0;if(!ReadFile(h,buf,sizeof(buf),&got,(LPVOID)0)){CloseHandle(h);return FALSE;}if(!got)break;uwa_sha_update(&c,buf,got);}
    CloseHandle(h);uwa_sha_final(&c,dig);return uwa_digest_is(dig,post);
}

/* WGUP strategy in v0.9:
 *  - The official patch is NOT embedded.
 *  - If copied/transformed WIZARD.EXE already has the verified 1.1b SHA-256,
 *    do not touch it and do not need WGUP.
 *  - Otherwise integration must call the separate WGUP acquisition/extraction
 *    routine before declaring Gold installation complete. We intentionally do
 *    not execute legacy WGUP.EXE on Windows 11.
 */
#define UWA_GOLD_NEEDS_WGUP 2
#define UWA_GOLD_OK 1
#define UWA_GOLD_FAIL 0
static int uwa_prepare_gold_files(HWND owner){
    wchar_t src[UWA_PATH_CAP];
    uwa_join(src,UWA_PATH_CAP,g_disc_root,L"WIZGOLD");
    if(!uwa_path_exists_dir(src)){
        MessageBoxW(owner,L"The WIZGOLD directory was not found on the UWA CD.",L"Installation Error",MB_OK|MB_ICONERROR);return UWA_GOLD_FAIL;
    }
    if(!uwa_ensure_dir_tree(g_uwa_gold_root)||!uwa_copy_tree_gold_preserving_users(src,g_uwa_gold_root)||!uwa_gold_transform_layout()){
        MessageBoxW(owner,L"Wizardry Gold files could not be prepared.",L"Installation Error",MB_OK|MB_ICONERROR);return UWA_GOLD_FAIL;
    }
    return uwa_gold_wizard_is_verified_11b()?UWA_GOLD_OK:UWA_GOLD_NEEDS_WGUP;
}


static BOOL uwa_wprefix_i(const wchar_t *s,const wchar_t *p){int i=0;if(!s||!p)return FALSE;while(p[i]){if(!s[i]||upper_ascii(s[i])!=upper_ascii(p[i]))return FALSE;i++;}return TRUE;}
static BOOL uwa_wsuffix_i(const wchar_t *s,const wchar_t *suffix){int ns,nt,i;if(!s||!suffix)return FALSE;ns=wlen(s);nt=wlen(suffix);if(nt>ns)return FALSE;for(i=0;i<nt;i++)if(upper_ascii(s[ns-nt+i])!=upper_ascii(suffix[i]))return FALSE;return TRUE;}
static BOOL uwa_gold_preserve_user_file(const wchar_t *name){
    if(uwa_wprefix_i(name,L"SAVE"))return TRUE;
    if(uwa_wsuffix_i(name,L".SGM"))return TRUE;
    if(weq_i_ascii(name,L"PCFILE.DBS"))return TRUE;
    if(weq_i_ascii(name,L"WING32.DLL"))return TRUE;
    if(weq_i_ascii(name,L".UWA_WING32"))return TRUE;
    return FALSE;
}
static BOOL uwa_gold_remove_mapped_tree(const wchar_t *src,const wchar_t *dst){
    wchar_t pat[UWA_PATH_CAP],sp[UWA_PATH_CAP],dp[UWA_PATH_CAP];WIN32_FIND_DATAW fd;HANDLE h;BOOL ok=TRUE;
    if(!uwa_path_exists_dir(src))return TRUE;
    uwa_join(pat,UWA_PATH_CAP,src,L"*");h=FindFirstFileW(pat,&fd);if(h==INVALID_HANDLE_VALUE)return FALSE;
    do{
        if(uwa_is_dot_name(fd.cFileName))continue;
        uwa_join(sp,UWA_PATH_CAP,src,fd.cFileName);uwa_join(dp,UWA_PATH_CAP,dst,fd.cFileName);
        if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){if(!uwa_gold_remove_mapped_tree(sp,dp))ok=FALSE;RemoveDirectoryW(dp);}
        else if(!uwa_gold_preserve_user_file(fd.cFileName)&&uwa_path_exists_file(dp)){SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(dp))ok=FALSE;}
    }while(FindNextFileW(h,&fd));
    FindClose(h);return ok;
}
static BOOL uwa_gold_remove_normal_tree_skip_special(const wchar_t *src,const wchar_t *dst,int depth){
    wchar_t pat[UWA_PATH_CAP],sp[UWA_PATH_CAP],dp[UWA_PATH_CAP];WIN32_FIND_DATAW fd;HANDLE h;BOOL ok=TRUE;
    if(!uwa_path_exists_dir(src))return TRUE;
    uwa_join(pat,UWA_PATH_CAP,src,L"*");h=FindFirstFileW(pat,&fd);if(h==INVALID_HANDLE_VALUE)return FALSE;
    do{
        if(uwa_is_dot_name(fd.cFileName))continue;
        if(depth==0&&weq_i_ascii(fd.cFileName,L"BASEDATA"))continue;
        if(depth==1&&weq_i_ascii(fd.cFileName,L"SFX16")){int sl=wlen(src);if(sl>=3&&upper_ascii(src[sl-3])==L'R'&&upper_ascii(src[sl-2])==L'E'&&upper_ascii(src[sl-1])==L'S')continue;}
        uwa_join(sp,UWA_PATH_CAP,src,fd.cFileName);uwa_join(dp,UWA_PATH_CAP,dst,fd.cFileName);
        if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){if(!uwa_gold_remove_normal_tree_skip_special(sp,dp,depth+1))ok=FALSE;RemoveDirectoryW(dp);}
        else if(!uwa_gold_preserve_user_file(fd.cFileName)&&uwa_path_exists_file(dp)){SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(dp))ok=FALSE;}
    }while(FindNextFileW(h,&fd));
    FindClose(h);return ok;
}
static BOOL uwa_uninstall_gold(HWND owner){
    wchar_t src[UWA_PATH_CAP],base[UWA_PATH_CAP],res[UWA_PATH_CAP],sfx16[UWA_PATH_CAP],dstres[UWA_PATH_CAP],dstsfx[UWA_PATH_CAP],cddata[UWA_PATH_CAP],wing[UWA_PATH_CAP],wingmark[UWA_PATH_CAP];int answer;BOOL ok=TRUE;
    if(!uwa_path_exists_dir(g_uwa_gold_root)){MessageBoxW(owner,L"Wizardry Gold does not appear to be installed.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONINFORMATION);return TRUE;}
    answer=MessageBoxW(owner,L"Uninstall Wizardry Gold?\r\n\r\nSaved games and files not managed by this installer will be kept.",L"The Ultimate Wizardry Archives Installer",MB_YESNO|MB_ICONQUESTION);if(answer!=IDYES)return FALSE;
    uwa_join(src,UWA_PATH_CAP,g_disc_root,L"WIZGOLD");
    if(!uwa_path_exists_dir(src)){MessageBoxW(owner,L"The WIZGOLD directory is not available on the UWA CD, so a safe managed-file uninstall cannot be performed.",L"Uninstall Error",MB_OK|MB_ICONERROR);return FALSE;}
    if(!uwa_gold_remove_normal_tree_skip_special(src,g_uwa_gold_root,0))ok=FALSE;
    uwa_join(base,UWA_PATH_CAP,src,L"BASEDATA");if(!uwa_gold_remove_mapped_tree(base,g_uwa_gold_root))ok=FALSE;
    uwa_join(res,UWA_PATH_CAP,src,L"RES");uwa_join(sfx16,UWA_PATH_CAP,res,L"SFX16");uwa_join(dstres,UWA_PATH_CAP,g_uwa_gold_root,L"RES");uwa_join(dstsfx,UWA_PATH_CAP,dstres,L"SFX");if(!uwa_gold_remove_mapped_tree(sfx16,dstsfx))ok=FALSE;
    uwa_join(cddata,UWA_PATH_CAP,g_uwa_gold_root,L"CDDATA.INI");if(uwa_path_exists_file(cddata)){SetFileAttributesW(cddata,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(cddata))ok=FALSE;}
    /* WING32 is removed only when our marker proves this installer supplied it. */
    uwa_join(wingmark,UWA_PATH_CAP,g_uwa_gold_root,L".UWA_WING32");uwa_join(wing,UWA_PATH_CAP,g_uwa_gold_root,L"WING32.DLL");
    if(uwa_path_exists_file(wingmark)){if(uwa_path_exists_file(wing)){SetFileAttributesW(wing,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(wing))ok=FALSE;}SetFileAttributesW(wingmark,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(wingmark))ok=FALSE;}
    RemoveDirectoryW(dstsfx);RemoveDirectoryW(dstres);RemoveDirectoryW(g_uwa_gold_root);
    if(!ok){MessageBoxW(owner,L"Some installer-managed Wizardry Gold files could not be removed. Saved games and unrelated files were not intentionally touched.",L"Uninstall Error",MB_OK|MB_ICONERROR);return FALSE;}
    MessageBoxW(owner,L"Uninstallation Complete. Saved games and unrelated files were preserved.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONINFORMATION);return TRUE;
}

#endif
