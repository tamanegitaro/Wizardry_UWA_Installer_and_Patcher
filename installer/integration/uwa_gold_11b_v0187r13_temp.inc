/* UWA Installer v0.18.7r13 - Wizardry Gold 1.1b offline-only TEMP update.
 * Files\wgup.exe is the sole supported updater source. No URL config,
 * network download, or execution of the legacy updater is performed.
 * The extracted WIZARD.EXE must match the locked 1.1b SHA-256 digest.
 */
#ifndef UWA_GOLD_11B_NO_CRT_INCLUDED
#define UWA_GOLD_11B_NO_CRT_INCLUDED 1

static const char *g_uwa_gold_11b_sha="1c5680d4074856adb5e524fd147c38f0e335c6314e87a62ffea159e9dd2f6933";
static BOOL g_uwa_gold14_patch_ready=FALSE;
static BOOL g_uwa_gold14_allow_old=FALSE;
static BOOL g_uwa_gold14_temp_owned=FALSE;
static wchar_t g_uwa_gold14_temp_dir[UWA_PATH_CAP]={0};
static BOOL g_uwa_gold14_old_committed=FALSE;

static BOOL uwa_gold13_hash_file_is(const wchar_t *path,const char *hex){
    BYTE buf[65536],dig[32];UWA_SHA256 c;HANDLE h;DWORD32 got;
    h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,(LPVOID)0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
    if(h==INVALID_HANDLE_VALUE)return FALSE;
    uwa_sha_init(&c);
    for(;;){got=0;if(!ReadFile(h,buf,(DWORD32)sizeof(buf),&got,(LPVOID)0)){CloseHandle(h);return FALSE;}if(!got)break;uwa_sha_update(&c,buf,got);}
    CloseHandle(h);uwa_sha_final(&c,dig);return uwa_digest_is(dig,hex);
}
static BOOL uwa_gold13_is_11b(const wchar_t *path){return uwa_gold13_hash_file_is(path,g_uwa_gold_11b_sha);}

static BOOL uwa_gold14_remove_tree_force(const wchar_t *dir){
    wchar_t pat[UWA_PATH_CAP],p[UWA_PATH_CAP];WIN32_FIND_DATAW fd;HANDLE h;BOOL ok=TRUE;
    if(!uwa_path_exists_dir(dir))return TRUE;
    uwa_join(pat,UWA_PATH_CAP,dir,L"*");h=FindFirstFileW(pat,&fd);
    if(h!=INVALID_HANDLE_VALUE){
        do{
            if(uwa_is_dot_name(fd.cFileName))continue;
            uwa_join(p,UWA_PATH_CAP,dir,fd.cFileName);
            if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){if(!uwa_gold14_remove_tree_force(p))ok=FALSE;}
            else{SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(p))ok=FALSE;}
        }while(FindNextFileW(h,&fd));
        FindClose(h);
    }
    if(!RemoveDirectoryW(dir)&&uwa_path_exists_dir(dir))ok=FALSE;
    return ok;
}

/* The original Files directory only provides immutable inputs.  All working
 * files are under a per-run unique directory below the Windows TEMP path. */
static BOOL uwa_gold14_files_paths(wchar_t *files,wchar_t *wgup,wchar_t *temp,wchar_t *patched,wchar_t *backup){
    if(!uwa_get_files_root(files,UWA_PATH_CAP))return FALSE;
    uwa_join(wgup,UWA_PATH_CAP,files,L"wgup.exe");
    if(!g_uwa_gold14_temp_owned||!g_uwa_gold14_temp_dir[0])return FALSE;
    wcopy(temp,UWA_PATH_CAP,g_uwa_gold14_temp_dir);
    uwa_join(patched,UWA_PATH_CAP,temp,L"WIZARD.EXE");
    uwa_join(backup,UWA_PATH_CAP,temp,L"WIZARD.OLD");
    return TRUE;
}

static void uwa_gold14_cleanup_prepared(void){
    if(g_uwa_gold14_temp_owned&&g_uwa_gold14_temp_dir[0]){
        if(!uwa_gold14_remove_tree_force(g_uwa_gold14_temp_dir)){
            wchar_t msg[UWA_PATH_CAP+180];
            wcopy(msg,UWA_PATH_CAP+180,L"Wizardry Gold temporary files could not be completely removed:\r\n");
            wappend(msg,UWA_PATH_CAP+180,g_uwa_gold14_temp_dir);
            MessageBoxW((HWND)0,msg,L"Wizardry Gold Temporary Files",MB_OK|MB_ICONINFORMATION);
        }
    }
    g_uwa_gold14_temp_dir[0]=0;
    g_uwa_gold14_patch_ready=FALSE;g_uwa_gold14_allow_old=FALSE;g_uwa_gold14_temp_owned=FALSE;
}

static BOOL uwa_gold14_prompt_old_or_cancel(HWND owner,const wchar_t *reason){
    wchar_t msg[1024];int r;msg[0]=0;
    if(reason&&reason[0]){wappend(msg,1024,reason);wappend(msg,1024,L"\r\n\r\n");}
    wappend(msg,1024,L"The Wizardry Gold 1.1b update file is not available.\r\n\r\nInstall Wizardry Gold anyway with the older WIZARD.EXE?\r\n\r\nYes: continue with the old version\r\nNo: cancel the installation");
    r=MessageBoxW(owner,msg,L"Wizardry Gold 1.1b Update",MB_YESNO|MB_ICONQUESTION);
    if(r==IDYES){g_uwa_gold14_allow_old=TRUE;return TRUE;}
    return FALSE;
}

/* Extract the read-only Files\wgup.exe into a unique Windows TEMP folder.
 * ZIP workdir is also TEMP, so neither the media nor its Files directory is
 * used as a working directory.  Never remove another run's temporary files. */
static BOOL uwa_gold14_prepare_archive(HWND owner,const wchar_t *wgup,const wchar_t *files){
    wchar_t f[UWA_PATH_CAP],w[UWA_PATH_CAP],temp[UWA_PATH_CAP],patched[UWA_PATH_CAP],backup[UWA_PATH_CAP],zipcopy[UWA_PATH_CAP];
    (void)owner;(void)files;
    if(!uwa_temp_make_owned_dir(g_uwa_gold14_temp_dir,UWA_PATH_CAP))return FALSE;
    g_uwa_gold14_temp_owned=TRUE;
    if(!uwa_gold14_files_paths(f,w,temp,patched,backup)){
        uwa_gold14_cleanup_prepared();return FALSE;
    }
    uwa_join(zipcopy,UWA_PATH_CAP,temp,L"WGUP.zip");
    if(!CopyFileW(wgup,zipcopy,TRUE)||!uwa_run_tar_extract(zipcopy,temp,temp)||!uwa_path_exists_file(patched)||!uwa_gold13_is_11b(patched)){
        uwa_gold14_cleanup_prepared();return FALSE;
    }
    g_uwa_gold14_patch_ready=TRUE;return TRUE;
}

/* Validate the local archive before any Gold files are copied. If absent or
 * invalid, the user may keep the CD version or cancel; no download occurs. */
static BOOL uwa_gold14_preflight_update(HWND owner,const wchar_t *source_wizard){
    wchar_t files[UWA_PATH_CAP],wgup[UWA_PATH_CAP],temp[UWA_PATH_CAP],patched[UWA_PATH_CAP],backup[UWA_PATH_CAP];
    uwa_gold14_cleanup_prepared();g_uwa_gold14_old_committed=FALSE;
    if(source_wizard&&uwa_path_exists_file(source_wizard)&&uwa_gold13_is_11b(source_wizard))return TRUE;
    if(!uwa_get_files_root(files,UWA_PATH_CAP))return FALSE;
    uwa_join(wgup,UWA_PATH_CAP,files,L"wgup.exe");
    if(!uwa_path_exists_file(wgup))
        return uwa_gold14_prompt_old_or_cancel(owner,L"Files\\wgup.exe was not found. Automatic downloading is no longer supported.");
    if(uwa_gold14_prepare_archive(owner,wgup,files))return TRUE;
    return uwa_gold14_prompt_old_or_cancel(owner,L"Files\\wgup.exe could not be prepared or verified. Check Windows TEMP folder access and update archive integrity.");
}

/* Commit the pre-verified WIZARD.EXE after all CD files have been copied. */
static BOOL uwa_gold_update_to_11b(HWND owner){
    wchar_t files[UWA_PATH_CAP],wgup[UWA_PATH_CAP],temp[UWA_PATH_CAP],patched[UWA_PATH_CAP],backup[UWA_PATH_CAP],wizard[UWA_PATH_CAP];BOOL ok=FALSE;
    uwa_join(wizard,UWA_PATH_CAP,g_uwa_gold_root,L"WIZARD.EXE");
    if(!uwa_path_exists_file(wizard)){
        {wchar_t e[1200];e[0]=0;wappend(e,1200,g_uwa_gold_root);wappend(e,1200,L"\\WIZARD.EXE was not found after the CD files were copied.");MessageBoxW(owner,e,L"Wizardry Gold 1.1b Update Error",MB_OK|MB_ICONERROR);}uwa_gold14_cleanup_prepared();return FALSE;
    }
    if(uwa_gold13_is_11b(wizard)){uwa_gold14_cleanup_prepared();return TRUE;}
    if(g_uwa_gold14_allow_old){g_uwa_gold14_old_committed=TRUE;uwa_gold14_cleanup_prepared();return TRUE;}
    if(!g_uwa_gold14_patch_ready||!uwa_gold14_files_paths(files,wgup,temp,patched,backup)||!uwa_path_exists_file(patched)||!uwa_gold13_is_11b(patched)){
        MessageBoxW(owner,L"The verified Wizardry Gold 1.1b replacement was not prepared. The existing WIZARD.EXE was left unchanged.",L"Wizardry Gold 1.1b Update Error",MB_OK|MB_ICONERROR);uwa_gold14_cleanup_prepared();return FALSE;
    }
    if(!CopyFileW(wizard,backup,TRUE)){
        MessageBoxW(owner,L"The original WIZARD.EXE could not be backed up before the 1.1b update.",L"Wizardry Gold 1.1b Update Error",MB_OK|MB_ICONERROR);uwa_gold14_cleanup_prepared();return FALSE;
    }
    SetFileAttributesW(wizard,FILE_ATTRIBUTE_NORMAL);
    if(!CopyFileW(patched,wizard,FALSE)||!uwa_gold13_is_11b(wizard)){
        SetFileAttributesW(wizard,FILE_ATTRIBUTE_NORMAL);DeleteFileW(wizard);CopyFileW(backup,wizard,FALSE);SetFileAttributesW(wizard,FILE_ATTRIBUTE_NORMAL);
        MessageBoxW(owner,L"The 1.1b WIZARD.EXE could not be installed or failed verification. The original WIZARD.EXE was restored.",L"Wizardry Gold 1.1b Update Error",MB_OK|MB_ICONERROR);uwa_gold14_cleanup_prepared();return FALSE;
    }
    ok=TRUE;uwa_gold14_cleanup_prepared();return ok;
}

#endif
