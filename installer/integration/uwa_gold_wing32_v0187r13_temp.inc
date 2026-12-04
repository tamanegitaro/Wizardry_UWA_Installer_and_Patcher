/*
 * UWA installer v0.18.7r13 - Gold system WinG with Windows TEMP rollback.
 *
 * Steam installscript behavior reproduced from the user-supplied VDF:
 *   32-bit Windows -> %WINDIR%\System32\WING32.DLL
 *   64-bit Windows -> %WINDIR%\SysWOW64\WING32.DLL
 *
 * The VDF itself is NOT distributed.  The supplied redistributable WING32.DLL
 * is kept as Files\WING32.DLL and accepted only at the locked SHA-256 below.
 *
 * WinG is a shared system DLL, and Gold uninstall intentionally preserves it.
 * Do not create persistent WING32.state or WING32.previous.dll files.
 * When replacing an existing different DLL, use a temporary backup in the
 * per-run Windows TEMP directory for same-run rollback, then remove it.
 * Existing state/previous.dll created by older releases are left untouched:
 * previous.dll may contain the only remaining copy of a pre-existing DLL.
 *
 * Gold game-file uninstall is driven exclusively by the known-good reference
 * manifest.  Only those file paths are deleted.  Directories are deliberately
 * left in place, so saves and user-added files/folders survive.
 */
#ifndef UWA_GOLD_WING32_V015_INCLUDED
#define UWA_GOLD_WING32_V015_INCLUDED 1

static const char *g_uwa_gold15_wing_sha = "bb1f552e2525e784b61d2fe0ca23f3402adec05aa5f92f4c1dfbea3966a84cbb";
static BOOL uwa_gold15_wing_source(wchar_t *source){
    wchar_t files[UWA_PATH_CAP];
    if(!source||!uwa_get_files_root(files,UWA_PATH_CAP))return FALSE;
    uwa_join(source,UWA_PATH_CAP,files,L"WING32.DLL");
    return TRUE;
}

typedef UINT (*UWA_G15_GETSYSTEMWOW64DIRECTORYW)(LPWSTR,UINT);
typedef UINT (*UWA_G15_GETSYSTEMDIRECTORYW)(LPWSTR,UINT);

static BOOL uwa_gold15_get_wing_target(wchar_t *out,int cap,BOOL *is64){
    HMODULE k=GetModuleHandleW(L"KERNEL32.dll");FARPROC a,b;UINT n=0;
    if(!out||cap<32||!k)return FALSE;out[0]=0;if(is64)*is64=FALSE;
    a=GetProcAddress(k,"GetSystemWow64DirectoryW");
    if(a){
        n=((UWA_G15_GETSYSTEMWOW64DIRECTORYW)a)(out,(UINT)cap);
        if(n>0u&&n<(UINT)cap){if(is64)*is64=TRUE;uwa_join(out,cap,out,L"WING32.DLL");return TRUE;}
        out[0]=0;
    }
    b=GetProcAddress(k,"GetSystemDirectoryW");
    if(!b)return FALSE;
    n=((UWA_G15_GETSYSTEMDIRECTORYW)b)(out,(UINT)cap);
    if(n==0u||n>=(UINT)cap){out[0]=0;return FALSE;}
    uwa_join(out,cap,out,L"WING32.DLL");return TRUE;
}

static BOOL uwa_gold15_preflight_wing32(HWND owner){
    wchar_t source[UWA_PATH_CAP],target[UWA_PATH_CAP];BOOL os64=FALSE;
    if(!uwa_gold15_wing_source(source)||!uwa_path_exists_file(source)||!uwa_gold_ref_hash_file_is(source,g_uwa_gold15_wing_sha)){
        MessageBoxW(owner,L"Files\\WING32.DLL is missing or does not match the verified redistributable WinG runtime. No Wizardry Gold files were changed.",L"Wizardry Gold WinG Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    if(!uwa_gold15_get_wing_target(target,UWA_PATH_CAP,&os64)){
        MessageBoxW(owner,L"The Windows system directory for WING32.DLL could not be determined. No Wizardry Gold files were changed.",L"Wizardry Gold WinG Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    (void)os64;return TRUE;
}

/* WinG rollback is separate from the updater's TEMP workdir: an install
 * cannot accidentally destroy its rollback copy while cleaning WGUP files. */
static BOOL uwa_gold15_make_rollback_path(wchar_t *dir,wchar_t *out){
    if(!uwa_temp_make_owned_dir(dir,UWA_PATH_CAP))return FALSE;
    uwa_join(out,UWA_PATH_CAP,dir,L"WING32.previous.dll");
    return TRUE;
}
static void uwa_gold15_remove_rollback(const wchar_t *dir,const wchar_t *file){
    if(uwa_path_exists_file(file)){
        SetFileAttributesW(file,FILE_ATTRIBUTE_NORMAL);DeleteFileW(file);
    }
    RemoveDirectoryW(dir); /* empty-only; never recursive in system rollback */
}

static BOOL uwa_gold15_install_wing32(HWND owner){
    wchar_t source[UWA_PATH_CAP],target[UWA_PATH_CAP],rollback[UWA_PATH_CAP],rollback_dir[UWA_PATH_CAP];
    BOOL os64=FALSE,exists,restored;
    if(!uwa_gold15_wing_source(source)||!uwa_gold15_get_wing_target(target,UWA_PATH_CAP,&os64))return FALSE;
    if(!uwa_path_exists_file(source)||!uwa_gold_ref_hash_file_is(source,g_uwa_gold15_wing_sha))return FALSE;
    (void)os64;exists=uwa_path_exists_file(target);
    if(exists&&uwa_gold_ref_hash_file_is(target,g_uwa_gold15_wing_sha))return TRUE;
    if(!exists){
        if(CopyFileW(source,target,TRUE)&&uwa_gold_ref_hash_file_is(target,g_uwa_gold15_wing_sha))return TRUE;
        /* Only a DLL verified as ours can be removed after a failed copy. */
        if(uwa_path_exists_file(target)&&uwa_gold_ref_hash_file_is(target,g_uwa_gold15_wing_sha)){
            SetFileAttributesW(target,FILE_ATTRIBUTE_NORMAL);DeleteFileW(target);
        }
        MessageBoxW(owner,L"WING32.DLL could not be installed in the Windows system directory. Run the installer as Administrator and try again.",L"Wizardry Gold WinG Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    if(!uwa_gold15_make_rollback_path(rollback_dir,rollback)){
        MessageBoxW(owner,L"The existing system WING32.DLL could not be backed up safely, so it was not overwritten.",L"Wizardry Gold WinG Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    if(!CopyFileW(target,rollback,FALSE)){
        uwa_gold15_remove_rollback(rollback_dir,rollback);
        MessageBoxW(owner,L"The existing system WING32.DLL could not be backed up safely, so it was not overwritten.",L"Wizardry Gold WinG Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    SetFileAttributesW(target,FILE_ATTRIBUTE_NORMAL);
    if(!CopyFileW(source,target,FALSE)||!uwa_gold_ref_hash_file_is(target,g_uwa_gold15_wing_sha)){
        /* Do not discard the only rollback copy if restoration fails. */
        SetFileAttributesW(target,FILE_ATTRIBUTE_NORMAL);
        restored=CopyFileW(rollback,target,FALSE);
        if(restored){
            uwa_gold15_remove_rollback(rollback_dir,rollback);
            MessageBoxW(owner,L"WING32.DLL could not be installed. The previous system DLL was restored.",L"Wizardry Gold WinG Error",MB_OK|MB_ICONERROR);
        }else{
            wchar_t msg[UWA_PATH_CAP+300];wcopy(msg,UWA_PATH_CAP+300,L"WING32.DLL installation and automatic restoration failed. The original system DLL was preserved at:\r\n");
            wappend(msg,UWA_PATH_CAP+300,rollback);
            MessageBoxW(owner,msg,L"Wizardry Gold WinG Recovery Error",MB_OK|MB_ICONERROR);
        }
        return FALSE;
    }
    /* Uninstall deliberately leaves the shared DLL installed. A persistent
     * previous.dll is therefore not useful; remove this same-run backup. */
    if(!DeleteFileW(rollback)){
        wchar_t msg[UWA_PATH_CAP+260];wcopy(msg,UWA_PATH_CAP+260,L"WinG was installed successfully, but its temporary previous-DLL copy could not be removed:\r\n");
        wappend(msg,UWA_PATH_CAP+260,rollback);
        MessageBoxW(owner,msg,L"Wizardry Gold WinG Cleanup Warning",MB_OK|MB_ICONINFORMATION);
    }else if(!RemoveDirectoryW(rollback_dir)){
        wchar_t msg[UWA_PATH_CAP+260];
        wcopy(msg,UWA_PATH_CAP+260,L"The WinG backup was deleted, but its temporary folder remains:\r\n");
        wappend(msg,UWA_PATH_CAP+260,rollback_dir);
        MessageBoxW(owner,msg,L"Wizardry Gold WinG Cleanup Warning",MB_OK|MB_ICONINFORMATION);
    }
    return TRUE;
}

/* Delete only the paths present in the reference manifest.  No directory is
 * removed, and no recursive delete is performed. */
static BOOL uwa_gold15_delete_managed_files(DWORD32 *removed,DWORD32 *failed){
    wchar_t manifest[UWA_PATH_CAP],full[UWA_PATH_CAP],relw[UWA_PATH_CAP];HANDLE h;DWORD32 size,got=0,pos=0,line_start,line_end,tab,i,ri;
    if(removed)*removed=0;if(failed)*failed=0;
    if(!uwa_gold_ref_manifest_path(manifest,UWA_PATH_CAP))return FALSE;
    h=CreateFileW(manifest,GENERIC_READ,FILE_SHARE_READ,(LPVOID)0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);if(h==INVALID_HANDLE_VALUE)return FALSE;
    size=GetFileSize(h,(DWORD32*)0);if(size==0xffffffffu||size==0u||size>UWA_GOLD_REF_MANIFEST_MAX){CloseHandle(h);return FALSE;}
    if(!ReadFile(h,g_uwa_gold_ref_manifest,size,&got,(LPVOID)0)||got!=size){CloseHandle(h);return FALSE;}CloseHandle(h);
    while(pos<size){
        while(pos<size&&(g_uwa_gold_ref_manifest[pos]=='\r'||g_uwa_gold_ref_manifest[pos]=='\n'))pos++;if(pos>=size)break;
        line_start=pos;line_end=pos;while(line_end<size&&g_uwa_gold_ref_manifest[line_end]!='\r'&&g_uwa_gold_ref_manifest[line_end]!='\n')line_end++;
        tab=line_start;while(tab<line_end&&g_uwa_gold_ref_manifest[tab]!='\t')tab++;
        if(tab-line_start==64u&&tab<line_end){
            ri=0;for(i=tab+1;i<line_end&&ri<(DWORD32)(UWA_PATH_CAP-1);i++){BYTE c=g_uwa_gold_ref_manifest[i];relw[ri++]=(c=='/')?L'\\':(wchar_t)c;}relw[ri]=0;
            uwa_join(full,UWA_PATH_CAP,g_uwa_gold_root,relw);
            if(uwa_path_exists_file(full)){
                SetFileAttributesW(full,FILE_ATTRIBUTE_NORMAL);
                if(DeleteFileW(full)){if(removed)(*removed)++;}else if(failed)(*failed)++;
            }
        }
        pos=line_end;
    }
    return TRUE;
}


/* v0.16: remove directories only when they become empty. No file is deleted by
 * this helper; it merely walks child directories bottom-up and asks Windows to
 * remove them. RemoveDirectoryW naturally fails when a user/save file remains. */
static void uwa_gold16_remove_empty_dirs(const wchar_t *dir){
    wchar_t pat[UWA_PATH_CAP],child[UWA_PATH_CAP];WIN32_FIND_DATAW fd;HANDLE h;
    if(!uwa_path_exists_dir(dir))return;
    uwa_join(pat,UWA_PATH_CAP,dir,L"*");h=FindFirstFileW(pat,&fd);
    if(h!=INVALID_HANDLE_VALUE){
        do{
            if(uwa_is_dot_name(fd.cFileName))continue;
            if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){
                uwa_join(child,UWA_PATH_CAP,dir,fd.cFileName);
                uwa_gold16_remove_empty_dirs(child);
            }
        }while(FindNextFileW(h,&fd));
        FindClose(h);
    }
    RemoveDirectoryW(dir); /* succeeds only when truly empty */
}

static BOOL uwa_gold_r8_remove_runtime(void);
static BOOL uwa_uninstall_gold_v015(HWND owner){
    int answer;DWORD32 removed=0,failed=0;
    if(!uwa_path_exists_dir(g_uwa_gold_root)){
        MessageBoxW(owner,L"Wizardry Gold does not appear to be installed in the selected WIZGOLD folder.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONINFORMATION);return TRUE;
    }
    answer=MessageBoxW(owner,L"Uninstall Wizardry Gold?\r\n\r\nOnly files managed by this installer will be deleted. Save data and files added later are preserved. WING32.DLL in the Windows system directory is intentionally kept for other games. Directories are removed only when they become empty.",L"The Ultimate Wizardry Archives Installer",MB_YESNO|MB_ICONQUESTION);
    if(answer!=IDYES)return FALSE;
    if(!uwa_gold15_delete_managed_files(&removed,&failed)){
        MessageBoxW(owner,L"Files\\Gold\\WIZGOLD_REFERENCE_SHA256.tsv is unavailable or invalid, so a safe managed-file uninstall was not performed.",L"Wizardry Gold Uninstall Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    /* Original v0.18.7r3 policy: do not remove or restore the shared system
     * WinG DLL. Only the added Gold launcher/CONF and any verified
     * application-local DLL left by v0.18.7r6 are removed. */
    if(!uwa_gold_r8_remove_runtime())failed++;
    uwa_gold16_remove_empty_dirs(g_uwa_gold_root);
    if(failed){
        MessageBoxW(owner,L"Wizardry Gold uninstall finished with warnings. Some installer-managed files could not be removed. Save data, added files, WING32.DLL, and non-empty directories were left untouched.",L"Wizardry Gold Uninstall",MB_OK|MB_ICONINFORMATION);return FALSE;
    }
    MessageBoxW(owner,L"Wizardry Gold uninstall is complete. Installer-managed files were removed, WING32.DLL was kept, and only empty directories were removed. Save data and added files were preserved.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONINFORMATION);return TRUE;
}

#endif
