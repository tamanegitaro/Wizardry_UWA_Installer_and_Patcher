/*
 * Wizardry Gold install v0.18.2: no reference-comparison UI or success gating.
 * The Gold TSV is retained solely for the manifest-owned safe uninstaller.
 * Original layout behavior carried forward from the v0.13 installer.
 *
 *
 * Goal: preserve v0.18.7r3 Gold's always-elevated install and WinG system
 * directory copy, while installing the new launcher and CONF added by r6.
 *
 * CD mapping:
 *   WIZGOLD\BASEDATA\*          -> C:\Games\UWA\WIZGOLD\*
 *   WIZGOLD\HELP\*              -> C:\Games\UWA\WIZGOLD\HELP\*
 *   WIZGOLD\RES\*               -> C:\Games\UWA\WIZGOLD\RES\*
 *   C:\Games\UWA\WIZGOLD\RES\MEDIA\SFX16 -> C:\Games\UWA\WIZGOLD\RES\MEDIA\SFX (overwrite),
 *                                    then remove SFX16
 *   generate exact 93-byte CDDATA.INI
 *
 * WING32.DLL uses the original v0.18.7r3 WinG system-directory installation
 * behavior. Official WGUP 1.1b integrity checks are retained.
 */
#ifndef UWA_GOLD_REFERENCE_NO_CRT_INCLUDED
#define UWA_GOLD_REFERENCE_NO_CRT_INCLUDED 1

#define UWA_GOLD_REF_EXPECTED_FILES 2547u
#define UWA_GOLD_REF_MANIFEST_MAX 262144u
static BYTE g_uwa_gold_ref_manifest[UWA_GOLD_REF_MANIFEST_MAX];

/* Implemented by the WinG and launcher includes after this module. */
static BOOL uwa_gold15_preflight_wing32(HWND owner);
static BOOL uwa_gold15_install_wing32(HWND owner);
static BOOL uwa_gold_r8_preflight_launcher(HWND owner);
static BOOL uwa_gold_r8_install_launcher(HWND owner);


static BOOL uwa_gold_ref_hash_file_is(const wchar_t *path,const char *hex){
    BYTE buf[65536],dig[32];UWA_SHA256 c;HANDLE h;DWORD32 got;
    h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,(LPVOID)0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
    if(h==INVALID_HANDLE_VALUE)return FALSE;
    uwa_sha_init(&c);
    for(;;){got=0;if(!ReadFile(h,buf,sizeof(buf),&got,(LPVOID)0)){CloseHandle(h);return FALSE;}if(!got)break;uwa_sha_update(&c,buf,got);}
    CloseHandle(h);uwa_sha_final(&c,dig);return uwa_digest_is(dig,hex);
}

static BOOL uwa_gold_ref_remove_tree_force(const wchar_t *dir){
    wchar_t pat[UWA_PATH_CAP],p[UWA_PATH_CAP];WIN32_FIND_DATAW fd;HANDLE h;BOOL ok=TRUE;
    if(!uwa_path_exists_dir(dir))return TRUE;
    uwa_join(pat,UWA_PATH_CAP,dir,L"*");h=FindFirstFileW(pat,&fd);
    if(h!=INVALID_HANDLE_VALUE){
        do{if(uwa_is_dot_name(fd.cFileName))continue;uwa_join(p,UWA_PATH_CAP,dir,fd.cFileName);
            if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){if(!uwa_gold_ref_remove_tree_force(p))ok=FALSE;}
            else{SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(p))ok=FALSE;}
        }while(FindNextFileW(h,&fd));FindClose(h);
    }
    if(!RemoveDirectoryW(dir)&&uwa_path_exists_dir(dir))ok=FALSE;return ok;
}

/* The full reference hash comparison is no longer part of the install UI.
 * Manifest lookup remains required by the safe uninstall code. */
static BOOL uwa_gold_ref_manifest_path(wchar_t *out,int cap){
    wchar_t files[UWA_PATH_CAP],gold[UWA_PATH_CAP];
    if(!uwa_get_files_root(files,UWA_PATH_CAP))return FALSE;
    uwa_join(gold,UWA_PATH_CAP,files,L"Gold");
    uwa_join(out,cap,gold,L"WIZGOLD_REFERENCE_SHA256.tsv");
    return uwa_path_exists_file(out);
}

static BOOL uwa_gold_ref_remove_known_old_runtime(void){
    wchar_t wing[UWA_PATH_CAP],mark[UWA_PATH_CAP],oldbase[UWA_PATH_CAP],oldmedia[UWA_PATH_CAP],oldsfx16[UWA_PATH_CAP];
    uwa_join(wing,UWA_PATH_CAP,g_uwa_gold_root,L"WING32.DLL");uwa_join(mark,UWA_PATH_CAP,g_uwa_gold_root,L".UWA_WING32");
    if(uwa_path_exists_file(mark)&&uwa_path_exists_file(wing)&&uwa_gold_ref_hash_file_is(wing,"ac080855463ab8350a26c444e62e66cdad65aa251517b0bbe9ff218fc2a4c819")){
        SetFileAttributesW(wing,FILE_ATTRIBUTE_NORMAL);DeleteFileW(wing);
        SetFileAttributesW(mark,FILE_ATTRIBUTE_NORMAL);DeleteFileW(mark);
    }
    /* Remove source-layout directories left only by older experimental builds. */
    uwa_join(oldbase,UWA_PATH_CAP,g_uwa_gold_root,L"BASEDATA");if(uwa_path_exists_dir(oldbase))uwa_gold_ref_remove_tree_force(oldbase);
    uwa_join(oldmedia,UWA_PATH_CAP,g_uwa_gold_root,L"RES\\MEDIA");uwa_join(oldsfx16,UWA_PATH_CAP,oldmedia,L"SFX16");if(uwa_path_exists_dir(oldsfx16))uwa_gold_ref_remove_tree_force(oldsfx16);
    return TRUE;
}

static BOOL uwa_gold_copy_root_except_basedata(const wchar_t *src,const wchar_t *dst){
    wchar_t pat[UWA_PATH_CAP],sp[UWA_PATH_CAP],dp[UWA_PATH_CAP];WIN32_FIND_DATAW fd;HANDLE h;
    if(!uwa_ensure_dir_tree(dst))return FALSE;
    uwa_join(pat,UWA_PATH_CAP,src,L"*");h=FindFirstFileW(pat,&fd);if(h==INVALID_HANDLE_VALUE)return FALSE;
    do{
        if(uwa_is_dot_name(fd.cFileName))continue;
        if(weq_i_ascii(fd.cFileName,L"BASEDATA"))continue;
        uwa_join(sp,UWA_PATH_CAP,src,fd.cFileName);uwa_join(dp,UWA_PATH_CAP,dst,fd.cFileName);
        if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){
            if(!uwa_copy_tree_gold_preserving_users(sp,dp)){FindClose(h);return FALSE;}
        }else{
            if(uwa_path_exists_file(dp)&&uwa_gold_preserve_user_file(fd.cFileName))continue;
            if(!CopyFileW(sp,dp,FALSE)){FindClose(h);return FALSE;}
            SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);
        }
    }while(FindNextFileW(h,&fd));
    FindClose(h);return TRUE;
}

/* Match Wizardry 1–7: standard Windows Yes/No confirmation adapts to DPI.
 * Gold preserves SAVE*, *.SGM and PCFILE.DBS while managed files refresh.
 * Unlike 1–5, there is no general warning that its save disk is replaced. */
static int uwa_gold_reinstall_confirmation(HWND owner){
    return MessageBoxW(owner,
        L"Wizardry Gold is already installed. Reinstall the managed game files?\r\n\r\n"
        L"Save files and unrelated files will be preserved.",
        L"The Ultimate Wizardry Archives Installer",MB_YESNO|MB_ICONQUESTION);
}

static BOOL uwa_install_gold_reference(HWND owner){
    wchar_t cdgold[UWA_PATH_CAP],base[UWA_PATH_CAP],source_wizard[UWA_PATH_CAP],dstres[UWA_PATH_CAP],media[UWA_PATH_CAP],sfx16[UWA_PATH_CAP],sfx[UWA_PATH_CAP],wizard[UWA_PATH_CAP];
    int answer;
    uwa_progress_set(5,L"Checking Wizardry Gold source files...");
    uwa_join(cdgold,UWA_PATH_CAP,g_disc_root,L"WIZGOLD");uwa_join(base,UWA_PATH_CAP,cdgold,L"BASEDATA");
    if(!uwa_path_exists_dir(cdgold)||!uwa_path_exists_dir(base)){
        MessageBoxW(owner,L"The expected UWA CD Wizardry Gold folders were not found. No Gold files were changed.",L"Wizardry Gold Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    if(uwa_path_exists_dir(g_uwa_gold_root)){
        answer=uwa_gold_reinstall_confirmation(owner);
        if(answer!=IDYES)return FALSE;
    }
    /* The UWA disc normally stores WIZARD.EXE in BASEDATA.  Fall back to the
     * WIZGOLD root for other pressings.  Resolve this before any C:\Games\UWA\WIZGOLD
     * writes so a failed updater download can still cancel cleanly. */
    uwa_join(source_wizard,UWA_PATH_CAP,base,L"WIZARD.EXE");
    if(!uwa_path_exists_file(source_wizard))uwa_join(source_wizard,UWA_PATH_CAP,cdgold,L"WIZARD.EXE");
    if(!uwa_path_exists_file(source_wizard)){
        MessageBoxW(owner,L"WIZARD.EXE was not found in the Wizardry Gold files on the UWA CD. No Gold files were changed.",L"Wizardry Gold Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    uwa_progress_set(12,L"Checking system WinG, Gold launcher, and 1.1b updater...");
    if(!uwa_gold15_preflight_wing32(owner)||!uwa_gold_r8_preflight_launcher(owner))return FALSE;
    if(g_uwa_install_options&UWA_OPT_GOLD_UPDATE){
        if(!uwa_gold14_preflight_update(owner,source_wizard))return FALSE;
    }else{
        /* Explicitly keep CD version. No updater download or extraction. */
        uwa_gold14_cleanup_prepared();
        g_uwa_gold14_old_committed=FALSE;
        g_uwa_gold14_allow_old=TRUE;
    }
    uwa_progress_set(20,L"Creating the Wizardry Gold installation folder...");
    if(!uwa_ensure_dir_tree(g_uwa_gold_root)){
        uwa_gold14_cleanup_prepared();{wchar_t e[1200];e[0]=0;wappend(e,1200,g_uwa_gold_root);wappend(e,1200,L" could not be created.");MessageBoxW(owner,e,L"Wizardry Gold Installation Error",MB_OK|MB_ICONERROR);}return FALSE;
    }
    uwa_progress_set(32,L"Copying BASEDATA files from the UWA CD...");
    if(!uwa_copy_tree_gold_preserving_users(base,g_uwa_gold_root)){
        uwa_gold14_cleanup_prepared();MessageBoxW(owner,L"The contents of WIZGOLD\\BASEDATA could not be copied to the selected WIZGOLD folder.",L"Wizardry Gold Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    uwa_progress_set(55,L"Copying the remaining Wizardry Gold CD files...");
    if(!uwa_gold_copy_root_except_basedata(cdgold,g_uwa_gold_root)){
        uwa_gold14_cleanup_prepared();MessageBoxW(owner,L"The remaining Wizardry Gold CD files could not be copied.",L"Wizardry Gold Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    uwa_progress_set(70,L"Merging 16-bit sound-effect files...");
    uwa_join(dstres,UWA_PATH_CAP,g_uwa_gold_root,L"RES");uwa_join(media,UWA_PATH_CAP,dstres,L"MEDIA");uwa_join(sfx16,UWA_PATH_CAP,media,L"SFX16");uwa_join(sfx,UWA_PATH_CAP,media,L"SFX");
    if(uwa_path_exists_dir(sfx16)&&!uwa_merge_and_remove_tree(sfx16,sfx)){
        uwa_gold14_cleanup_prepared();MessageBoxW(owner,L"The Wizardry Gold 16-bit sound effects could not be installed.",L"Wizardry Gold Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    uwa_progress_set(76,L"Creating CDDATA.INI...");
    if(!uwa_write_gold_cddata()){
        uwa_gold14_cleanup_prepared();MessageBoxW(owner,L"CDDATA.INI could not be created.",L"Wizardry Gold Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    uwa_gold_ref_remove_known_old_runtime();
    uwa_join(wizard,UWA_PATH_CAP,g_uwa_gold_root,L"WIZARD.EXE");
    uwa_progress_set(82,(g_uwa_install_options&UWA_OPT_GOLD_UPDATE)?L"Updating WIZARD.EXE to version 1.1b...":L"Keeping the original WIZARD.EXE...");
    if(!uwa_gold_update_to_11b(owner))return FALSE;
    uwa_progress_set(92,L"Installing WING32.DLL into Windows...");
    if(!uwa_gold15_install_wing32(owner))return FALSE;
    uwa_progress_set(96,L"Installing Wizardry Gold launcher and configuration...");
    if(!uwa_gold_r8_install_launcher(owner))return FALSE;
    /* A save file or unrelated addition must never turn a successfully
     * installed Gold into a false failure.  The optional older EXE is allowed
     * only if the user explicitly accepted the updater-unavailable prompt.
     * Hash validation of the normal 1.1b path remains mandatory. */
    if(g_uwa_gold14_old_committed)return TRUE;
    return uwa_gold_ref_hash_file_is(wizard,
        "1c5680d4074856adb5e524fd147c38f0e335c6314e87a62ffea159e9dd2f6933");
}

#endif
