/* v0.18.7r8: Gold launcher/CONF live at the selected shared UWA root.
 * System WinG installation and always-elevated Gold install are retained from
 * stable v0.18.7r3. This also cleans the verified local DLL left by r6.
 */
#ifndef UWA_GOLD_LAUNCHER_V0187R8_INCLUDED
#define UWA_GOLD_LAUNCHER_V0187R8_INCLUDED 1
static const wchar_t *g_uwa_gold_r8_launcher_name=L"Wizardry GOLD.exe";
static const wchar_t *g_uwa_gold_r8_conf_name=L"Wizardry GOLD.conf";
/* Hash of the currently distributed launcher (SilentExit, original Gold icon; same EXE as v1.0.5). */
static const char *g_uwa_gold_r8_launcher_sha="588098dd9ef037df4347336601a0826d00f4611824e9c192922b7ad1ef0966c3";
/* Unreleased v1.0.6 test build with a Pirata One "GOLD" icon, for cleanup only. */
static const char *g_uwa_gold_r8_prev_launcher_sha="c130d07f300c460cbd25c49a3846c5d0682a363c4c9cf9e137571eef8a974908";
/* Keep the old r7/r8 hash only for cleanup of a previous installation. */
static const char *g_uwa_gold_r8_legacy_launcher_sha="b94f1fede9e20fc0274a37d6785be53fc8520ab1ba6bb5dc8e1a81e67dbf6515";
static const char *g_uwa_gold_r8_conf_sha="a1621bdc071452cc8ec4a55c308320d2b29f49924721790ad988cd0b5cd0c787";

static BOOL uwa_gold_r8_runtime_paths(wchar_t *srcexe,wchar_t *srcconf,
                                      wchar_t *dstexe,wchar_t *dstconf,wchar_t *localwing){
    wchar_t files[UWA_PATH_CAP],runtime[UWA_PATH_CAP],config[UWA_PATH_CAP];
    wchar_t dstconfig[UWA_PATH_CAP];
    if(!uwa_get_files_root(files,UWA_PATH_CAP))return FALSE;
    uwa_join(runtime,UWA_PATH_CAP,files,L"Runtime");
    uwa_join(config,UWA_PATH_CAP,runtime,L"Config");
    uwa_join(dstconfig,UWA_PATH_CAP,g_uwa_gold_base_root,L"Config");
    if(srcexe)uwa_join(srcexe,UWA_PATH_CAP,runtime,g_uwa_gold_r8_launcher_name);
    if(srcconf)uwa_join(srcconf,UWA_PATH_CAP,config,g_uwa_gold_r8_conf_name);
    if(dstexe)uwa_join(dstexe,UWA_PATH_CAP,g_uwa_gold_base_root,g_uwa_gold_r8_launcher_name);
    if(dstconf)uwa_join(dstconf,UWA_PATH_CAP,dstconfig,g_uwa_gold_r8_conf_name);
    if(localwing)uwa_join(localwing,UWA_PATH_CAP,g_uwa_gold_root,L"WING32.DLL");
    return TRUE;
}
static BOOL uwa_gold_r8_preflight_launcher(HWND owner){
    wchar_t s1[UWA_PATH_CAP],s2[UWA_PATH_CAP];
    if(!uwa_gold_r8_runtime_paths(s1,s2,0,0,0)||
       !uwa_runtime_hash_file_is(s1,g_uwa_gold_r8_launcher_sha)||
       !uwa_runtime_hash_file_is(s2,g_uwa_gold_r8_conf_sha)){
        MessageBoxW(owner,L"Wizardry Gold launcher or configuration is missing or does not match the verified package.\r\n\r\nKeep the complete Files folder beside this installer.",L"Wizardry Gold Launcher Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    return TRUE;
}
static BOOL uwa_gold_r8_remove_known_local_wing(HWND owner){
    wchar_t localwing[UWA_PATH_CAP];
    if(!uwa_gold_r8_runtime_paths(0,0,0,0,localwing))return FALSE;
    if(!uwa_path_exists_file(localwing))return TRUE;
    if(!uwa_runtime_hash_file_is(localwing,g_uwa_gold15_wing_sha)){
        /* Never destroy another WinG DLL placed by the owner. Its presence
         * may override the system WinG DLL, so report that condition. */
        MessageBoxW(owner,L"A different WING32.DLL exists in the Gold folder. It was preserved. Windows may load this local DLL instead of the newly installed system WinG DLL.",L"Wizardry Gold DLL Notice",MB_OK|MB_ICONINFORMATION);
        return TRUE;
    }
    SetFileAttributesW(localwing,FILE_ATTRIBUTE_NORMAL);
    if(!DeleteFileW(localwing)){
        MessageBoxW(owner,L"The old game-local WING32.DLL from v0.18.7r6 could not be removed. Close Wizardry Gold and try again.",L"Wizardry Gold DLL Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    return TRUE;
}
static BOOL uwa_gold_r8_install_launcher(HWND owner){
    wchar_t s1[UWA_PATH_CAP],s2[UWA_PATH_CAP],d1[UWA_PATH_CAP],d2[UWA_PATH_CAP],cfgdir[UWA_PATH_CAP];
    if(!uwa_gold_r8_preflight_launcher(owner))return FALSE;
    if(!uwa_gold_r8_runtime_paths(s1,s2,d1,d2,0))return FALSE;
    uwa_join(cfgdir,UWA_PATH_CAP,g_uwa_gold_base_root,L"Config");
    if(!uwa_ensure_dir_tree(g_uwa_gold_base_root)||!uwa_ensure_dir_tree(cfgdir)||
       !uwa_copy_managed_file(s1,d1)||!uwa_copy_managed_file(s2,d2)||
       !uwa_runtime_hash_file_is(d2,g_uwa_gold_r8_conf_sha)){
        MessageBoxW(owner,L"Wizardry Gold launcher or configuration could not be installed.",L"Wizardry Gold Launcher Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    /* UAC is unconditional at Gold INSTALL time, but launch-time elevation
     * remains conditional on a protected installation directory. */
    if(g_uwa_install_protected&&!uwa_set_launcher_admin_manifest(d1)){
        MessageBoxW(owner,L"The Wizardry Gold launcher could not be configured to request administrator permission. Installation is incomplete.",L"Wizardry Gold Launcher Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    /* Previous r7 placed launcher/CONF inside WIZGOLD. Remove unmodified
     * duplicates after installing the new root-level copies. */
    {
        wchar_t oldexe[UWA_PATH_CAP],oldcfg[UWA_PATH_CAP],olddir[UWA_PATH_CAP];
        uwa_join(oldexe,UWA_PATH_CAP,g_uwa_gold_root,L"Wizardry GOLD.exe");
        uwa_join(olddir,UWA_PATH_CAP,g_uwa_gold_root,L"Config");
        uwa_join(oldcfg,UWA_PATH_CAP,olddir,L"Wizardry GOLD.conf");
        if(uwa_path_exists_file(oldexe)&&(uwa_runtime_hash_file_is(oldexe,g_uwa_gold_r8_launcher_sha)||
            uwa_runtime_hash_file_is(oldexe,g_uwa_gold_r8_prev_launcher_sha)||
            uwa_runtime_hash_file_is(oldexe,g_uwa_gold_r8_legacy_launcher_sha))){
            SetFileAttributesW(oldexe,FILE_ATTRIBUTE_NORMAL);DeleteFileW(oldexe);
        }
        if(uwa_path_exists_file(oldcfg)&&uwa_runtime_hash_file_is(oldcfg,
            "e8d69ba2073b2166cbddfc087ff1568403147d31b4cb0e3731a0529237abef5b")){
            SetFileAttributesW(oldcfg,FILE_ATTRIBUTE_NORMAL);DeleteFileW(oldcfg);
        }
        RemoveDirectoryW(olddir);
    }
    return uwa_gold_r8_remove_known_local_wing(owner);
}
static BOOL uwa_gold_r8_remove_runtime(void){
    wchar_t d1[UWA_PATH_CAP],d2[UWA_PATH_CAP],oldlocal[UWA_PATH_CAP],cfgdir[UWA_PATH_CAP];
    BOOL ok=TRUE;
    if(!uwa_gold_r8_runtime_paths(0,0,d1,d2,oldlocal))return FALSE;
    if(uwa_path_exists_file(d1)){SetFileAttributesW(d1,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(d1))ok=FALSE;}
    if(uwa_path_exists_file(d2)&&uwa_runtime_hash_file_is(d2,g_uwa_gold_r8_conf_sha)){
        SetFileAttributesW(d2,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(d2))ok=FALSE;
    }
    /* An unmodified v0.18.7r6 local WinG DLL can be removed safely. */
    if(uwa_path_exists_file(oldlocal)&&uwa_runtime_hash_file_is(oldlocal,g_uwa_gold15_wing_sha)){
        SetFileAttributesW(oldlocal,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(oldlocal))ok=FALSE;
    }
    uwa_join(cfgdir,UWA_PATH_CAP,g_uwa_gold_base_root,L"Config");
    RemoveDirectoryW(cfgdir); /* Preserve other games' configs. */
    {
        wchar_t oldexe[UWA_PATH_CAP],oldcfg[UWA_PATH_CAP],olddir[UWA_PATH_CAP];
        uwa_join(oldexe,UWA_PATH_CAP,g_uwa_gold_root,L"Wizardry GOLD.exe");
        uwa_join(olddir,UWA_PATH_CAP,g_uwa_gold_root,L"Config");
        uwa_join(oldcfg,UWA_PATH_CAP,olddir,L"Wizardry GOLD.conf");
        if(uwa_path_exists_file(oldexe)&&(uwa_runtime_hash_file_is(oldexe,g_uwa_gold_r8_launcher_sha)||
            uwa_runtime_hash_file_is(oldexe,g_uwa_gold_r8_prev_launcher_sha)||
            uwa_runtime_hash_file_is(oldexe,g_uwa_gold_r8_legacy_launcher_sha))){
            SetFileAttributesW(oldexe,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(oldexe))ok=FALSE;
        }
        if(uwa_path_exists_file(oldcfg)&&uwa_runtime_hash_file_is(oldcfg,
            "e8d69ba2073b2166cbddfc087ff1568403147d31b4cb0e3731a0529237abef5b")){
            SetFileAttributesW(oldcfg,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(oldcfg))ok=FALSE;
        }
        RemoveDirectoryW(olddir);
    }
    return ok;
}
#endif
