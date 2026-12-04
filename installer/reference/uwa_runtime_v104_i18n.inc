/*
 * v1.0.4: identical to uwa_runtime_v103_cga_option.inc except that the four
 * places that display text pass it through uwa_tr() (progress status and the
 * three folder-picker titles). uwa_tr(s) is (s) in the English build.
 *
 * UWA installer v0.18.7r3 runtime/post-install layer.
 * Reference layout contract:
 * - DOSBox-X comes from Files\DOSBox-X.zip beside the installer.
 * - Per-game launchers/configs/maps come from Files\Runtime.
 * - Nothing is embedded in the installer EXE.
 * - Successful Wizardry 1..7 installs reproduce the supplied reference layout
 *   (using the user's newer DOSBox-X 2026.07.02 32-bit package).
 */
#ifndef UWA_RUNTIME_V0184_NO_CRT_INCLUDED
#define UWA_RUNTIME_V0184_NO_CRT_INCLUDED 1

__declspec(dllimport) DWORD32 GetModuleFileNameW(HMODULE,LPWSTR,DWORD32);
__declspec(dllimport) INT_PTR DialogBoxIndirectParamW(HINSTANCE,LPCVOID,HWND,DLGPROC,LPARAM);
__declspec(dllimport) BOOL EndDialog(HWND,INT_PTR);
__declspec(dllimport) BOOL CheckDlgButton(HWND,int,UINT);
__declspec(dllimport) UINT IsDlgButtonChecked(HWND,int);
__declspec(dllimport) HWND GetDlgItem(HWND,int);
__declspec(dllimport) BOOL SetWindowTextW(HWND,LPCWSTR);
__declspec(dllimport) BOOL UpdateWindow(HWND);
__declspec(dllimport) LRESULT SendMessageW(HWND,UINT,WPARAM,LPARAM);
__declspec(dllimport) void CoTaskMemFree(LPVOID);

/* OLE32, used only for native .lnk creation. */
typedef LONG32 HRESULT;
typedef struct { unsigned int Data1; unsigned short Data2,Data3; BYTE Data4[8]; } UWA_GUID;
__declspec(dllimport) HRESULT CoInitialize(LPVOID);
__declspec(dllimport) void CoUninitialize(void);
__declspec(dllimport) HRESULT CoCreateInstance(const UWA_GUID*,LPVOID,DWORD32,const UWA_GUID*,LPVOID*);

#define S_OK ((HRESULT)0)
#define SUCCEEDED_(hr) ((HRESULT)(hr)>=0)
#define CLSCTX_INPROC_SERVER 1u
#define BST_CHECKED 1u
#define IDOK 1
#define IDCANCEL 2
#define WS_POPUP 0x80000000u
#define WS_CHILD 0x40000000u
#define WS_VISIBLE 0x10000000u
#define WS_CAPTION 0x00c00000u
#define WS_SYSMENU 0x00080000u
#define WS_TABSTOP 0x00010000u
#define DS_MODALFRAME 0x00000080u
#define DS_SETFONT 0x00000040u
#define BS_AUTOCHECKBOX 0x00000003u
#define BS_DEFPUSHBUTTON 0x00000001u
#define SS_LEFT 0x00000000u
#define ES_READONLY 0x00000800u
#define ES_AUTOHSCROLL 0x00000080u
#define WS_BORDER 0x00800000u
#define CBS_DROPDOWNLIST 0x00000003u
#define CB_ADDSTRING 0x0143u
#define CB_GETCURSEL 0x0147u
#define CB_SETCURSEL 0x014eu
#define CB_GETLBTEXT 0x0148u
#define UWA_COMPLETE_SHORTCUT 2001
#define UWA_COMPLETE_OPENFOLDER 2002
#define UWA_COMPLETE_STARTMENU 2003
#define WS_DISABLED 0x08000000u

/* Shared installer options.  The CGA flag uses the fifth bit and must
 * survive --uwa-options transfer to elevated child processes. */
#define UWA_OPT_DESKTOP 1
#define UWA_OPT_STARTMENU 2
#define UWA_OPT_OPENFOLDER 4
#define UWA_OPT_GOLD_UPDATE 8
#define UWA_OPT_CGA 16
static int g_uwa_install_options=0;

static wchar_t g_uwa_gold_base_root[UWA_PATH_CAP]=L"C:\\Games\\UWA";
static wchar_t g_uwa_config_root[UWA_PATH_CAP]=L"C:\\Games\\UWA\\Config";
static wchar_t g_uwa_dosbox_root[UWA_PATH_CAP]=L"C:\\Games\\UWA\\DOSBox-X";
static const wchar_t *g_uwa_files_dir=L"Files";
static const wchar_t *g_uwa_dosbox_zip_name=L"DOSBox-X.zip";
static const char *g_uwa_dosbox_zip_sha="b14ceee1883799656ba95ff85345cf257a99bb6a18bcc60fb81be7005cd3a394";
static const char *g_uwa_dosbox_exe_sha="3397d5b249fce3d0a5eeacaf84d4b6d4452db87ae66a30be8774990ab0eb211f";

static const wchar_t *g_uwa_launcher_name[7]={
    L"Wizardry #1 Proving Grounds of the Mad Overlord.exe",
    L"Wizardry #2 Knight of Diamonds.exe",
    L"Wizardry #3 Legacy of Llylgamyn.exe",
    L"Wizardry #4 Return of Werdna.exe",
    L"Wizardry #5 Heart of the Maelstrom.exe",
    L"Wizardry #6 Bane of the Cosmicforge.exe",
    L"Wizardry #7 Crusaders of the Dark Savant.exe"
};
static const wchar_t *g_uwa_launcher_conf_name[7]={
    L"Wizardry #1 Proving Grounds of the Mad Overlord.conf",
    L"Wizardry #2 Knight of Diamonds.conf",
    L"Wizardry #3 Legacy of Llylgamyn.conf",
    L"Wizardry #4 Return of Werdna.conf",
    L"Wizardry #5 Heart of the Maelstrom.conf",
    L"Wizardry #6 Bane of the Cosmicforge.conf",
    L"Wizardry #7 Crusaders of the Dark Savant.conf"
};

static BOOL uwa_write_bytes_new_or_replace(const wchar_t *path,const BYTE *data,DWORD32 n,BOOL overwrite){
    HANDLE h; DWORD32 wrote=0;
    if(!overwrite && uwa_path_exists_file(path)) return TRUE;
    h=CreateFileW(path,GENERIC_WRITE,0,(LPVOID)0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
    if(h==INVALID_HANDLE_VALUE)return FALSE;
    if(!WriteFile(h,data,n,&wrote,(LPVOID)0)||wrote!=n){CloseHandle(h);return FALSE;}
    FlushFileBuffers(h);CloseHandle(h);return TRUE;
}
static BOOL uwa_get_exe_dir(wchar_t *out,int cap){
    DWORD32 n=GetModuleFileNameW((HMODULE)0,out,(DWORD32)cap); int i;
    if(!n||n>=(DWORD32)cap)return FALSE;
    i=(int)n;while(i>0&&out[i-1]!=L'\\'&&out[i-1]!=L'/')i--;
    if(i<=0)return FALSE;out[i-1]=0;return TRUE;
}
static BOOL uwa_get_files_root(wchar_t *out,int cap){
    wchar_t base[UWA_PATH_CAP];
    if(!uwa_get_exe_dir(base,UWA_PATH_CAP))return FALSE;
    uwa_join(out,cap,base,g_uwa_files_dir);
    return TRUE;
}
/* Optional per-installation UI defaults live beside the installer, not in the
 * games directory.  The Win32 profile API is resolved dynamically to preserve
 * the established no-CRT/static-import build.  Missing/invalid settings use
 * the original defaults (desktop/start/open ON). */
typedef DWORD32 (*UWA_GET_PROFILE_STRINGW)(LPCWSTR,LPCWSTR,LPCWSTR,LPWSTR,DWORD32,LPCWSTR);
typedef struct { BOOL desktop,start_menu,open_folder; } UWA_COMPLETE_DEFAULTS;
static UWA_COMPLETE_DEFAULTS g_uwa_complete_defaults={TRUE,TRUE,TRUE};
static BOOL uwa_complete_ini_bool(UWA_GET_PROFILE_STRINGW read_value,const wchar_t *path,
                                  const wchar_t *key,BOOL default_value){
    wchar_t value[24];
    if(!read_value)return default_value;
    value[0]=0;
    read_value(L"InstallationComplete",key,default_value?L"true":L"false",value,24,path);
    if(weq_i_ascii(value,L"true"))return TRUE;
    if(weq_i_ascii(value,L"false"))return FALSE;
    return default_value;
}
static void uwa_complete_load_defaults(void){
    wchar_t files[UWA_PATH_CAP],path[UWA_PATH_CAP];HMODULE k;FARPROC fp;
    UWA_GET_PROFILE_STRINGW read_value;
    g_uwa_complete_defaults.desktop=TRUE;
    g_uwa_complete_defaults.start_menu=TRUE;
    g_uwa_complete_defaults.open_folder=TRUE;
    if(!uwa_get_files_root(files,UWA_PATH_CAP))return;
    uwa_join(path,UWA_PATH_CAP,files,L"InstallOptions.ini");
    if(!uwa_path_exists_file(path))return;
    k=GetModuleHandleW(L"KERNEL32.dll");
    fp=k?GetProcAddress(k,"GetPrivateProfileStringW"):(FARPROC)0;
    if(!fp)return;
    read_value=(UWA_GET_PROFILE_STRINGW)fp;
    g_uwa_complete_defaults.desktop=uwa_complete_ini_bool(read_value,path,L"CreateDesktopShortcut",TRUE);
    g_uwa_complete_defaults.start_menu=uwa_complete_ini_bool(read_value,path,L"CreateStartMenuShortcut",TRUE);
    g_uwa_complete_defaults.open_folder=uwa_complete_ini_bool(read_value,path,L"OpenInstallationFolder",TRUE);
}

static BOOL uwa_runtime_hash_file_is(const wchar_t *path,const char *hex){
    BYTE buf[65536],dig[32];UWA_SHA256 c;HANDLE h;DWORD32 got;
    h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,(LPVOID)0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
    if(h==INVALID_HANDLE_VALUE)return FALSE;
    uwa_sha_init(&c);
    for(;;){got=0;if(!ReadFile(h,buf,(DWORD32)sizeof(buf),&got,(LPVOID)0)){CloseHandle(h);return FALSE;}if(!got)break;uwa_sha_update(&c,buf,got);}
    CloseHandle(h);uwa_sha_final(&c,dig);return uwa_digest_is(dig,hex);
}

typedef struct {
    DWORD32 cb; LPWSTR lpReserved,lpDesktop,lpTitle; DWORD32 dwX,dwY,dwXSize,dwYSize,dwXCountChars,dwYCountChars,dwFillAttribute,dwFlags;
    WORD wShowWindow,cbReserved2; BYTE *lpReserved2; HANDLE hStdInput,hStdOutput,hStdError;
} UWA_RT_STARTUPINFOW;
typedef struct {HANDLE hProcess,hThread;DWORD32 dwProcessId,dwThreadId;} UWA_RT_PROCESS_INFORMATION;
typedef BOOL (*UWA_RT_CREATEPROCESSW)(LPCWSTR,LPWSTR,LPVOID,LPVOID,BOOL,DWORD32,LPVOID,LPCWSTR,UWA_RT_STARTUPINFOW*,UWA_RT_PROCESS_INFORMATION*);
typedef DWORD32 (*UWA_RT_WAITFORSINGLEOBJECT)(HANDLE,DWORD32);
typedef BOOL (*UWA_RT_GETEXITCODEPROCESS)(HANDLE,DWORD32*);
#define UWA_RT_CREATE_NO_WINDOW 0x08000000u
#define UWA_RT_WAIT_INFINITE 0xffffffffu
#define UWA_RT_WAIT_OBJECT_0 0u

static BOOL uwa_run_tar_extract(const wchar_t *zip,const wchar_t *outdir,const wchar_t *workdir){
    HMODULE k=GetModuleHandleW(L"KERNEL32.dll");FARPROC a,b,c;UWA_RT_STARTUPINFOW si;UWA_RT_PROCESS_INFORMATION pi;DWORD32 ec=0;wchar_t cmd[2048];int i;
    if(!k)return FALSE;
    a=GetProcAddress(k,"CreateProcessW");b=GetProcAddress(k,"WaitForSingleObject");c=GetProcAddress(k,"GetExitCodeProcess");
    if(!a||!b||!c)return FALSE;
    cmd[0]=0;wappend(cmd,2048,L"tar.exe -xf \"");wappend(cmd,2048,zip);wappend(cmd,2048,L"\" -C \"");wappend(cmd,2048,outdir);wappend(cmd,2048,L"\"");
    for(i=0;i<(int)sizeof(si);i++)((BYTE*)&si)[i]=0;for(i=0;i<(int)sizeof(pi);i++)((BYTE*)&pi)[i]=0;si.cb=(DWORD32)sizeof(si);
    if(!((UWA_RT_CREATEPROCESSW)a)((LPCWSTR)0,cmd,(LPVOID)0,(LPVOID)0,FALSE,UWA_RT_CREATE_NO_WINDOW,(LPVOID)0,workdir,&si,&pi))return FALSE;
    if(((UWA_RT_WAITFORSINGLEOBJECT)b)(pi.hProcess,UWA_RT_WAIT_INFINITE)!=UWA_RT_WAIT_OBJECT_0){CloseHandle(pi.hThread);CloseHandle(pi.hProcess);return FALSE;}
    if(!((UWA_RT_GETEXITCODEPROCESS)c)(pi.hProcess,&ec)){CloseHandle(pi.hThread);CloseHandle(pi.hProcess);return FALSE;}
    CloseHandle(pi.hThread);CloseHandle(pi.hProcess);return ec==0u;
}

/* v0.18.7r2: remove two old package-only names after validating the new
 * DOSBox-X executable.  Never delete a user-modified file. */
static void uwa_remove_old_dosbox_binary_names_v0187r2(void){
    wchar_t p[UWA_PATH_CAP];
    uwa_join(p,UWA_PATH_CAP,g_uwa_dosbox_root,L"dosbox-x.exe");
    if(uwa_path_exists_file(p) && uwa_runtime_hash_file_is(p,
      "98434c7e7c22a9ff200089d7fdb6315f3bb5298b30bfc17fe50492807a65eef1")){
        SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);DeleteFileW(p);
    }
    uwa_join(p,UWA_PATH_CAP,g_uwa_dosbox_root,L"inpoutx64.dll");
    if(uwa_path_exists_file(p) && uwa_runtime_hash_file_is(p,
      "5f27ed4d5cd58a1ee23deeb802e09e73f3a1d884ce2135f6e827f67b171269e7")){
        SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);DeleteFileW(p);
    }
}

static BOOL uwa_ensure_dosbox_runtime(HWND owner){
    wchar_t files[UWA_PATH_CAP],zip[UWA_PATH_CAP],exe[UWA_PATH_CAP];
    if(!uwa_get_files_root(files,UWA_PATH_CAP))return FALSE;
    uwa_join(zip,UWA_PATH_CAP,files,g_uwa_dosbox_zip_name);
    if(!uwa_path_exists_file(zip)){
        MessageBoxW(owner,L"Files\\DOSBox-X.zip was not found.\r\n\r\nKeep the Files folder beside this installer.",L"DOSBox-X Package Required",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    if(!uwa_runtime_hash_file_is(zip,g_uwa_dosbox_zip_sha)){
        MessageBoxW(owner,L"Files\\DOSBox-X.zip does not match the verified DOSBox-X package.\r\n\r\nNo DOSBox-X files were changed.",L"DOSBox-X Package Verification Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    if(!uwa_ensure_dir_tree(g_uwa_root)||!uwa_ensure_dir_tree(g_uwa_dosbox_root))return FALSE;
    if(!uwa_run_tar_extract(zip,g_uwa_dosbox_root,g_uwa_dosbox_root)){
        MessageBoxW(owner,L"Windows tar.exe could not extract Files\\DOSBox-X.zip.",L"DOSBox-X Extraction Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    uwa_join(exe,UWA_PATH_CAP,g_uwa_dosbox_root,L"dosbox.exe");
    if(!uwa_path_exists_file(exe)||!uwa_runtime_hash_file_is(exe,g_uwa_dosbox_exe_sha)){
        MessageBoxW(owner,L"DOSBox-X extraction completed, but dosbox.exe failed verification.",L"DOSBox-X Verification Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    uwa_remove_old_dosbox_binary_names_v0187r2();
    return TRUE;
}
static void uwa_game_runtime_names(int game,wchar_t *dosconf,int dcap,wchar_t *map,int mcap){
    int n;
    wcopy(dosconf,dcap,L"Wizardry");n=wlen(dosconf);if(n<dcap-1){dosconf[n++]=(wchar_t)(L'0'+game);dosconf[n]=0;}wappend(dosconf,dcap,L"_dosbox-x.conf");
    wcopy(map,mcap,L"Wizardry");n=wlen(map);if(n<mcap-1){map[n++]=(wchar_t)(L'0'+game);map[n]=0;}wappend(map,mcap,L"_mapper-dosbox-x.map");
}
static BOOL uwa_game_runtime_source_paths(int game,wchar_t *launcher,wchar_t *launchconf,wchar_t *dosconf,wchar_t *map){
    wchar_t files[UWA_PATH_CAP],runtime[UWA_PATH_CAP],cfgsrc[UWA_PATH_CAP],dn[64],mn[64];
    if(game<1||game>7||!uwa_get_files_root(files,UWA_PATH_CAP))return FALSE;
    uwa_join(runtime,UWA_PATH_CAP,files,L"Runtime");
    uwa_join(cfgsrc,UWA_PATH_CAP,runtime,L"Config");
    uwa_join(launcher,UWA_PATH_CAP,runtime,g_uwa_launcher_name[game-1]);
    uwa_join(launchconf,UWA_PATH_CAP,cfgsrc,g_uwa_launcher_conf_name[game-1]);
    uwa_game_runtime_names(game,dn,64,mn,64);
    uwa_join(dosconf,UWA_PATH_CAP,cfgsrc,dn);
    uwa_join(map,UWA_PATH_CAP,cfgsrc,mn);
    return TRUE;
}
/* The shipped normal DOSBox-X CONF files remain svga_s3.  Optional CGA
 * variants are exact one-line derivatives under Config\CGA.  Choosing OFF
 * always installs the normal source, including on a reinstall. */
static BOOL uwa_cga_conf_source(int game,wchar_t *out){
    wchar_t files[UWA_PATH_CAP],runtime[UWA_PATH_CAP],cfg[UWA_PATH_CAP];
    wchar_t cga[UWA_PATH_CAP],dn[64],mn[64];
    if(game<1||game>5||!uwa_get_files_root(files,UWA_PATH_CAP))return FALSE;
    uwa_join(runtime,UWA_PATH_CAP,files,L"Runtime");
    uwa_join(cfg,UWA_PATH_CAP,runtime,L"Config");
    uwa_join(cga,UWA_PATH_CAP,cfg,L"CGA");
    uwa_game_runtime_names(game,dn,64,mn,64);
    uwa_join(out,UWA_PATH_CAP,cga,dn);
    return TRUE;
}
static BOOL uwa_preflight_cga_conf(HWND owner,int game){
    wchar_t source[UWA_PATH_CAP];
    if(!uwa_cga_conf_source(game,source)||!uwa_path_exists_file(source)){
        MessageBoxW(owner,
            L"The optional CGA configuration file is missing from Files\\Runtime\\Config\\CGA.\r\n\r\n"
            L"Keep the complete Files folder beside this installer.",
            L"CGA Configuration Required",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    return TRUE;
}
static BOOL uwa_preflight_game_runtime_support(HWND owner,int game){
    wchar_t a[UWA_PATH_CAP],b[UWA_PATH_CAP],c[UWA_PATH_CAP],d[UWA_PATH_CAP];
    if(!uwa_game_runtime_source_paths(game,a,b,c,d)||!uwa_path_exists_file(a)||!uwa_path_exists_file(b)||!uwa_path_exists_file(c)||!uwa_path_exists_file(d)){
        MessageBoxW(owner,L"One or more required files are missing from Files\\Runtime.\r\n\r\nKeep the complete Files folder beside this installer.",L"Runtime Files Required",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    return TRUE;
}
static BOOL uwa_copy_managed_file(const wchar_t *src,const wchar_t *dst){
    if(!CopyFileW(src,dst,FALSE))return FALSE;
    SetFileAttributesW(dst,FILE_ATTRIBUTE_NORMAL);
    return TRUE;
}
/* The supplied .NET launchers stay byte-identical in Files\\Runtime.
 * For a destination requiring elevation, only the installed launcher copy
 * receives a requireAdministrator RT_MANIFEST. This also protects direct EXE
 * launches, not just Explorer shortcuts. */
static BOOL g_uwa_install_protected=FALSE;
static BOOL uwa_set_launcher_admin_manifest(const wchar_t *exe){
    static const char xml[]=
      "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
      "<assembly xmlns=\"urn:schemas-microsoft-com:asm.v1\" manifestVersion=\"1.0\">"
      "<assemblyIdentity version=\"1.0.0.0\" name=\"MyApplication.app\"/>"
      "<trustInfo xmlns=\"urn:schemas-microsoft-com:asm.v2\"><security>"
      "<requestedPrivileges xmlns=\"urn:schemas-microsoft-com:asm.v3\">"
      "<requestedExecutionLevel level=\"requireAdministrator\" uiAccess=\"false\"/>"
      "</requestedPrivileges></security></trustInfo></assembly>";
    typedef HANDLE (*BEGIN_RES)(LPCWSTR,BOOL);
    typedef BOOL (*UPDATE_RES)(HANDLE,LPCWSTR,LPCWSTR,WORD,LPVOID,DWORD32);
    typedef BOOL (*END_RES)(HANDLE,BOOL);
    HMODULE k=GetModuleHandleW(L"KERNEL32.dll");FARPROC b,u,e;HANDLE h;BOOL ok;
    if(!k)return FALSE;
    b=GetProcAddress(k,"BeginUpdateResourceW");u=GetProcAddress(k,"UpdateResourceW");e=GetProcAddress(k,"EndUpdateResourceW");
    if(!b||!u||!e)return FALSE;
    h=((BEGIN_RES)b)(exe,FALSE);if(!h)return FALSE;
    ok=((UPDATE_RES)u)(h,MAKEINTRESOURCEW(24),MAKEINTRESOURCEW(1),0,(LPVOID)xml,(DWORD32)(sizeof(xml)-1));
    if(!((END_RES)e)(h,ok?FALSE:TRUE))ok=FALSE;
    return ok;
}
static BOOL uwa_copy_game_runtime_files(HWND owner,int game){
    wchar_t sl[UWA_PATH_CAP],sc[UWA_PATH_CAP],sd[UWA_PATH_CAP],sm[UWA_PATH_CAP];
    wchar_t dl[UWA_PATH_CAP],dc[UWA_PATH_CAP],dd[UWA_PATH_CAP],dm[UWA_PATH_CAP],dn[64],mn[64],legacy[UWA_PATH_CAP],legacyname[64];
    if(!uwa_preflight_game_runtime_support(owner,game))return FALSE;
    if(!uwa_ensure_dir_tree(g_uwa_root)||!uwa_ensure_dir_tree(g_uwa_config_root))return FALSE;
    if(!uwa_game_runtime_source_paths(game,sl,sc,sd,sm))return FALSE;
    if(game<=5&&(g_uwa_install_options&UWA_OPT_CGA)){
        if(!uwa_preflight_cga_conf(owner,game)||!uwa_cga_conf_source(game,sd))return FALSE;
    }
    uwa_join(dl,UWA_PATH_CAP,g_uwa_root,g_uwa_launcher_name[game-1]);
    uwa_join(dc,UWA_PATH_CAP,g_uwa_config_root,g_uwa_launcher_conf_name[game-1]);
    uwa_game_runtime_names(game,dn,64,mn,64);
    uwa_join(dd,UWA_PATH_CAP,g_uwa_config_root,dn);uwa_join(dm,UWA_PATH_CAP,g_uwa_config_root,mn);
    if(!uwa_copy_managed_file(sl,dl)||!uwa_copy_managed_file(sc,dc)||!uwa_copy_managed_file(sd,dd)||!uwa_copy_managed_file(sm,dm)){
        MessageBoxW(owner,L"The per-game launcher/configuration files could not be copied from Files\\Runtime.",L"Installation Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    if(g_uwa_install_protected&&!uwa_set_launcher_admin_manifest(dl)){
        MessageBoxW(owner,L"The launcher could not be marked to request administrator permission. Installation is incomplete.",L"Launcher Error",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    legacyname[0]=0;wappend(legacyname,64,L"Wizardry ");wappend_char(legacyname,64,(wchar_t)(L'0'+game));wappend(legacyname,64,L".cmd");
    uwa_join(legacy,UWA_PATH_CAP,g_uwa_root,legacyname);
    if(uwa_path_exists_file(legacy)){SetFileAttributesW(legacy,FILE_ATTRIBUTE_NORMAL);DeleteFileW(legacy);}
    return TRUE;
}
static void uwa_remove_game_runtime_files(int game){
    wchar_t p[UWA_PATH_CAP],dn[64],mn[64],legacy[64];
    if(game<1||game>7)return;
    uwa_join(p,UWA_PATH_CAP,g_uwa_root,g_uwa_launcher_name[game-1]);if(uwa_path_exists_file(p)){SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);DeleteFileW(p);}
    uwa_join(p,UWA_PATH_CAP,g_uwa_config_root,g_uwa_launcher_conf_name[game-1]);if(uwa_path_exists_file(p)){SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);DeleteFileW(p);}
    uwa_game_runtime_names(game,dn,64,mn,64);
    uwa_join(p,UWA_PATH_CAP,g_uwa_config_root,dn);if(uwa_path_exists_file(p)){SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);DeleteFileW(p);}
    uwa_join(p,UWA_PATH_CAP,g_uwa_config_root,mn);if(uwa_path_exists_file(p)){SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);DeleteFileW(p);}
    legacy[0]=0;wappend(legacy,64,L"Wizardry ");wappend_char(legacy,64,(wchar_t)(L'0'+game));wappend(legacy,64,L".cmd");
    uwa_join(p,UWA_PATH_CAP,g_uwa_root,legacy);if(uwa_path_exists_file(p)){SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);DeleteFileW(p);}
}

/* IShellLinkW minimal ABI. */
typedef struct UWA_IShellLinkW UWA_IShellLinkW; typedef struct UWA_IPersistFile UWA_IPersistFile;
typedef struct {
    HRESULT(*QueryInterface)(UWA_IShellLinkW*,const UWA_GUID*,LPVOID*); ULONG_PTR(*AddRef)(UWA_IShellLinkW*); ULONG_PTR(*Release)(UWA_IShellLinkW*);
    LPVOID GetPath,GetIDList,SetIDList,GetDescription;
    HRESULT(*SetDescription)(UWA_IShellLinkW*,LPCWSTR);
    LPVOID GetWorkingDirectory;
    HRESULT(*SetWorkingDirectory)(UWA_IShellLinkW*,LPCWSTR);
    LPVOID GetArguments;
    HRESULT(*SetArguments)(UWA_IShellLinkW*,LPCWSTR);
    LPVOID GetHotkey,SetHotkey,GetShowCmd,SetShowCmd,GetIconLocation,SetIconLocation,SetRelativePath,Resolve;
    HRESULT(*SetPath)(UWA_IShellLinkW*,LPCWSTR);
} UWA_IShellLinkWVtbl;
struct UWA_IShellLinkW { UWA_IShellLinkWVtbl *lpVtbl; };
typedef struct {HRESULT(*QueryInterface)(UWA_IPersistFile*,const UWA_GUID*,LPVOID*);ULONG_PTR(*AddRef)(UWA_IPersistFile*);ULONG_PTR(*Release)(UWA_IPersistFile*);LPVOID GetClassID,IsDirty,Load;HRESULT(*Save)(UWA_IPersistFile*,LPCWSTR,BOOL);LPVOID SaveCompleted,GetCurFile;} UWA_IPersistFileVtbl;
struct UWA_IPersistFile { UWA_IPersistFileVtbl *lpVtbl; };
static const UWA_GUID UWA_CLSID_ShellLink={0x00021401,0,0,{0xc0,0,0,0,0,0,0,0x46}};
static const UWA_GUID UWA_IID_IShellLinkW={0x000214f9,0,0,{0xc0,0,0,0,0,0,0,0x46}};
static const UWA_GUID UWA_IID_IPersistFile={0x0000010b,0,0,{0xc0,0,0,0,0,0,0,0x46}};
typedef HRESULT(*PFN_SHGETFOLDERPATHW)(HWND,int,HANDLE,DWORD32,LPWSTR);
/* v0.17.2: resolve only the current user's shell folders.  CSIDL 0x0010 is
 * DesktopDirectory and 0x0002 is Programs (Start Menu\Programs).  Using the
 * per-user Programs folder avoids requiring elevation for Wizardry 1-7. */
static BOOL uwa_get_shell_folder(int csidl,wchar_t *out,int cap){HMODULE sh;FARPROC fp;HRESULT hr;if(!out||cap<=0)return FALSE;sh=LoadLibraryExW(L"SHELL32.dll",(HANDLE)0,0);if(!sh)return FALSE;fp=GetProcAddress(sh,"SHGetFolderPathW");if(!fp){FreeLibrary(sh);return FALSE;}hr=((PFN_SHGETFOLDERPATHW)fp)((HWND)0,csidl,(HANDLE)0,0,out);FreeLibrary(sh);if(!SUCCEEDED_(hr))return FALSE;out[cap-1]=0;return TRUE;}
static BOOL uwa_get_desktop(wchar_t *out,int cap){return uwa_get_shell_folder(0x0010,out,cap);}
static BOOL uwa_get_start_menu_programs(wchar_t *out,int cap){return uwa_get_shell_folder(0x0002,out,cap);}
static BOOL uwa_make_link(const wchar_t *target,const wchar_t *workdir,const wchar_t *linkpath,const wchar_t *desc){
    UWA_IShellLinkW *sl=(UWA_IShellLinkW*)0;UWA_IPersistFile *pf=(UWA_IPersistFile*)0;HRESULT hr,ci;BOOL ok=FALSE;
    ci=CoInitialize((LPVOID)0);hr=CoCreateInstance(&UWA_CLSID_ShellLink,(LPVOID)0,CLSCTX_INPROC_SERVER,&UWA_IID_IShellLinkW,(LPVOID*)&sl);
    if(SUCCEEDED_(hr)&&sl){
        if(SUCCEEDED_(sl->lpVtbl->SetPath(sl,target))&&SUCCEEDED_(sl->lpVtbl->SetWorkingDirectory(sl,workdir))&&SUCCEEDED_(sl->lpVtbl->SetDescription(sl,desc))&&SUCCEEDED_(sl->lpVtbl->QueryInterface(sl,&UWA_IID_IPersistFile,(LPVOID*)&pf))&&pf){
            if(SUCCEEDED_(pf->lpVtbl->Save(pf,linkpath,TRUE)))ok=TRUE;
        }
    }
    if(pf)pf->lpVtbl->Release(pf);if(sl)sl->lpVtbl->Release(sl);if(SUCCEEDED_(ci))CoUninitialize();
    if(ok&&g_uwa_install_protected){
        HANDLE f=CreateFileW(linkpath,GENERIC_READ|GENERIC_WRITE,0,(LPVOID)0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
        BYTE hdr[24];DWORD32 got=0,wrote=0;
        if(f==INVALID_HANDLE_VALUE)return FALSE;
        /* Shell Link header starts with 0x4C and LinkFlags is at byte 0x14. */
        ok=ReadFile(f,hdr,24,&got,(LPVOID)0)&&got==24&&hdr[0]==0x4cu&&hdr[1]==0;
        if(ok){
            DWORD32 flags=((DWORD32)hdr[20])|((DWORD32)hdr[21]<<8)|((DWORD32)hdr[22]<<16)|((DWORD32)hdr[23]<<24);
            flags|=0x2000u; /* SLDF_RUNAS_USER */
            hdr[20]=(BYTE)flags;hdr[21]=(BYTE)(flags>>8);hdr[22]=(BYTE)(flags>>16);hdr[23]=(BYTE)(flags>>24);
            ok=SetFilePointer(f,0,(LONG32*)0,FILE_BEGIN)!=INVALID_SET_FILE_POINTER&&WriteFile(f,hdr,24,&wrote,(LPVOID)0)&&wrote==24;
        }
        CloseHandle(f);
    }
    return ok;
}
/* v0.17.2: desktop and Start-menu shortcuts share the exact same title,
 * target, working directory, and description.  Only the containing shell
 * folder differs. */
static BOOL uwa_shortcut_name(int game,wchar_t *name,int cap){
    int n;
    if(!name||cap<=0)return FALSE;
    if(game==8){wcopy(name,cap,L"Wizardry Gold.lnk");return TRUE;}
    if(game<1||game>7)return FALSE;
    wcopy(name,cap,g_uwa_launcher_name[game-1]);
    n=wlen(name);if(n<4)return FALSE;
    name[n-3]=L'l';name[n-2]=L'n';name[n-1]=L'k';
    return TRUE;
}
static BOOL uwa_create_shortcut_in_folder(int game,const wchar_t *folder){
    wchar_t target[UWA_PATH_CAP],link[UWA_PATH_CAP],name[128];
    if(!folder||!uwa_shortcut_name(game,name,128))return FALSE;
    if(game==8)uwa_join(target,UWA_PATH_CAP,g_uwa_gold_base_root,L"Wizardry GOLD.exe");
    else uwa_join(target,UWA_PATH_CAP,g_uwa_root,g_uwa_launcher_name[game-1]);
    uwa_join(link,UWA_PATH_CAP,folder,name);
    return uwa_make_link(target,game==8?g_uwa_gold_base_root:g_uwa_root,link,L"The Ultimate Wizardry Archives");
}
/* v0.18.7: group all eight titles under the requested Explorer folder.
 * Only the exact installer-managed .lnk name is modified. */
static const wchar_t *g_uwa_shortcut_group=L"Ultimate Wizardry Archives";
static BOOL uwa_shortcut_group_folder(BOOL desktop,wchar_t *out){
    wchar_t root[UWA_PATH_CAP];
    if(!(desktop?uwa_get_desktop(root,UWA_PATH_CAP):uwa_get_start_menu_programs(root,UWA_PATH_CAP)))return FALSE;
    uwa_join(out,UWA_PATH_CAP,root,g_uwa_shortcut_group);
    return TRUE;
}
static BOOL uwa_remove_shortcut_in_folder(int game,const wchar_t *folder){
    wchar_t link[UWA_PATH_CAP],name[128];
    if(!folder||!uwa_shortcut_name(game,name,128))return FALSE;
    uwa_join(link,UWA_PATH_CAP,folder,name);
    if(!uwa_path_exists_file(link))return TRUE;
    SetFileAttributesW(link,FILE_ATTRIBUTE_NORMAL);
    return DeleteFileW(link);
}
static BOOL uwa_remove_shortcut_location(int game,BOOL desktop){
    wchar_t root[UWA_PATH_CAP],grouped[UWA_PATH_CAP];BOOL old_ok,new_ok;
    if(!(desktop?uwa_get_desktop(root,UWA_PATH_CAP):uwa_get_start_menu_programs(root,UWA_PATH_CAP)))return FALSE;
    uwa_join(grouped,UWA_PATH_CAP,root,g_uwa_shortcut_group);
    /* Backward compatibility: also remove the flat v0.18.6 shortcut. */
    old_ok=uwa_remove_shortcut_in_folder(game,root);
    new_ok=uwa_remove_shortcut_in_folder(game,grouped);
    /* Never delete this directory if it contains other shortcuts/files. */
    RemoveDirectoryW(grouped);
    return old_ok&&new_ok;
}
static BOOL uwa_create_shortcut_location(int game,BOOL desktop){
    wchar_t grouped[UWA_PATH_CAP];
    if(!uwa_shortcut_group_folder(desktop,grouped))return FALSE;
    if(!uwa_ensure_dir_tree(grouped))return FALSE;
    if(!uwa_create_shortcut_in_folder(game,grouped))return FALSE;
    /* Clean only this title's old flat link after new link is created. */
    {
        wchar_t old_folder[UWA_PATH_CAP];
        if((desktop?uwa_get_desktop(old_folder,UWA_PATH_CAP):uwa_get_start_menu_programs(old_folder,UWA_PATH_CAP)))
            uwa_remove_shortcut_in_folder(game,old_folder);
    }
    return TRUE;
}
static BOOL uwa_create_desktop_shortcut(int game){return uwa_create_shortcut_location(game,TRUE);}
static BOOL uwa_create_start_menu_shortcut(int game){return uwa_create_shortcut_location(game,FALSE);}
static BOOL uwa_remove_desktop_shortcut(int game){return uwa_remove_shortcut_location(game,TRUE);}
static BOOL uwa_remove_start_menu_shortcut(int game){return uwa_remove_shortcut_location(game,FALSE);}

/* Runtime-built modal dialog: text + three checked checkboxes + OK. */
static BYTE *uwa_align4(BYTE *p){ULONG_PTR v=(ULONG_PTR)p;v=(v+3u)&~(ULONG_PTR)3u;return(BYTE*)v;}
static WORD *uwa_putw(WORD *p,WORD v){*p++=v;return p;} static WORD *uwa_putws(WORD *p,const wchar_t*s){while(*s)*p++=*s++;*p++=0;return p;}
static BYTE *uwa_add_item(BYTE *p,DWORD32 style,short x,short y,short cx,short cy,WORD id,WORD atom,const wchar_t *title){WORD *w;p=uwa_align4(p);w=(WORD*)p;*((DWORD32*)w)=style;w+=2;*((DWORD32*)w)=0;w+=2;w=uwa_putw(w,(WORD)x);w=uwa_putw(w,(WORD)y);w=uwa_putw(w,(WORD)cx);w=uwa_putw(w,(WORD)cy);w=uwa_putw(w,id);w=uwa_putw(w,0xffff);w=uwa_putw(w,atom);w=uwa_putws(w,title);w=uwa_putw(w,0);return(BYTE*)w;}
static BYTE *uwa_add_item_class(BYTE *p,DWORD32 style,short x,short y,short cx,short cy,WORD id,const wchar_t *class_name){
    WORD *w;p=uwa_align4(p);w=(WORD*)p;
    *((DWORD32*)w)=style;w+=2;*((DWORD32*)w)=0;w+=2;
    w=uwa_putw(w,(WORD)x);w=uwa_putw(w,(WORD)y);w=uwa_putw(w,(WORD)cx);w=uwa_putw(w,(WORD)cy);
    w=uwa_putw(w,id);w=uwa_putws(w,class_name);w=uwa_putws(w,L"");w=uwa_putw(w,0);
    return (BYTE*)w;
}



/* v0.18.7r3: each title has a selected full installation folder instead
 * of a drive. Always use a single root for game, emulator and configuration. */
#define UWA_PROGRESS_STATUS 2311
#define UWA_PROGRESS_PATH 2312
#define UWA_PROGRESS_METER 2313

static void uwa_set_game_root(const wchar_t *root){
    wcopy(g_uwa_root,UWA_PATH_CAP,root);
    uwa_join(g_uwa_game_root,UWA_PATH_CAP,root,L"Drive");
    uwa_join(g_uwa_w15_root,UWA_PATH_CAP,g_uwa_game_root,L"WIZARD15");
    uwa_join(g_uwa_config_root,UWA_PATH_CAP,root,L"Config");
    uwa_join(g_uwa_dosbox_root,UWA_PATH_CAP,root,L"DOSBox-X");
}
/* For Gold, the selected destination is the same common UWA root as 1-7.
 * Game files stay isolated in the WIZGOLD subfolder. */
static void uwa_set_gold_root(const wchar_t *root){
    wcopy(g_uwa_gold_base_root,UWA_PATH_CAP,root);
    uwa_join(g_uwa_gold_root,UWA_PATH_CAP,root,L"WIZGOLD");
}
static void uwa_default_install_path(int game,wchar_t *out){
    (void)game;wcopy(out,UWA_PATH_CAP,L"C:\\Games\\UWA");
}
/* This installer uses classic MAX_PATH compatible game/shortcut APIs and the
 * stock config/launcher binaries, so reject unbounded or ambiguous paths. */
static BOOL uwa_normalize_install_path(const wchar_t *src,wchar_t *out){
    int i,n;
    if(!src)return FALSE;
    n=wlen(src);
    if(n<4||n>170||!((src[0]>=L'A'&&src[0]<=L'Z')||(src[0]>=L'a'&&src[0]<=L'z'))||src[1]!=L':'||(src[2]!=L'\\'&&src[2]!=L'/'))return FALSE;
    for(i=0;i<n;i++){
        wchar_t c=src[i];
        if(c<L' '||c==L'"'||c==L'<'||c==L'>'||c==L'|'||c==L'?'||c==L'*')return FALSE;
        out[i]=(c==L'/')?L'\\':c;
    }
    out[n]=0;
    while(n>3&&out[n-1]==L'\\')out[--n]=0;
    if(n<4)return FALSE; /* Never install directly to a drive root. */
    for(i=3;i<n;i++){
        if(out[i]==L'\\'&&out[i+1]==L'\\')return FALSE;
        if((i==3||out[i-1]==L'\\')&&out[i]==L'.'&&
           (out[i+1]==L'\\'||out[i+1]==0||(out[i+1]==L'.'&&(out[i+2]==L'\\'||out[i+2]==0))))return FALSE;
    }
    /* Avoid placing installer-managed files directly in system directories. */
    if(weq_i_ascii(out,L"C:\\Windows")||weq_i_ascii(out,L"C:\\Program Files")||weq_i_ascii(out,L"C:\\Program Files (x86)"))return FALSE;
    {
        /* Do not allow UWA content directly inside the Windows tree. */
        const wchar_t *sys=L"C:\\Windows\\";
        int j=0;while(sys[j]&&out[j]&&upper_ascii(sys[j])==upper_ascii(out[j]))j++;
        if(!sys[j])return FALSE;
    }
    return TRUE;
}
/* Vista+ native Explorer-style folder picker (address/breadcrumb bar and
 * New Folder). Uses the COM Common Item Dialog; falls back to XP-era
 * SHBrowseForFolder only when IFileOpenDialog cannot be constructed. */
static const UWA_GUID UWA_CLSID_FileOpenDialog={0xdc1c5a9cu,0xe88au,0x4ddeu,{0xa5,0xa1,0x60,0xf8,0x2a,0x20,0xae,0xf7}};
static const UWA_GUID UWA_IID_IFileOpenDialog={0xd57c7288u,0xd4adu,0x4768u,{0xbe,0x02,0x9d,0x96,0x95,0x32,0xd9,0x60}};
static const UWA_GUID UWA_IID_IShellItem={0x43826d1eu,0xe718u,0x42eeu,{0xbc,0x55,0xa1,0xe2,0x61,0xc3,0x7b,0xfe}};
#define UWA_FOS_PICKFOLDERS 0x0020u
#define UWA_FOS_FORCEFILESYSTEM 0x0040u
#define UWA_FOS_NOCHANGEDIR 0x0008u
#define UWA_FOS_PATHMUSTEXIST 0x0800u
#define UWA_SIGDN_FILESYSPATH 0x80058000u
/*  1 = selected, 0 = cancelled/invalid selection, -1 = old OS / COM unavailable. */
static int uwa_explorer_pick_folder(HWND owner,const wchar_t *initial,wchar_t *selected){
    HRESULT init,hr;void *dlg=(void*)0,*item=(void*)0,*folder=(void*)0;
    void **vt;DWORD32 opt=0;LPWSTR result_path=(LPWSTR)0;
    wchar_t current[UWA_PATH_CAP];int n,has_com=FALSE,return_value=-1;
    HMODULE shell;FARPROC make_shellitem;
    init=CoInitialize((LPVOID)0);
    has_com=(init==0||init==1);
    if(init<0&&init!=(HRESULT)0x80010106u)return -1; /* RPC_E_CHANGED_MODE */
    hr=CoCreateInstance(&UWA_CLSID_FileOpenDialog,(LPVOID)0,CLSCTX_INPROC_SERVER,&UWA_IID_IFileOpenDialog,&dlg);
    if(hr<0||!dlg)goto done;
    return_value=0; /* Do not open the old chooser after user cancellation. */
    vt=*(void***)dlg;
    hr=((HRESULT(*)(void*,DWORD32*))vt[10])(dlg,&opt); /* GetOptions */
    if(hr<0)goto done;
    opt|=UWA_FOS_PICKFOLDERS|UWA_FOS_FORCEFILESYSTEM|UWA_FOS_NOCHANGEDIR|UWA_FOS_PATHMUSTEXIST;
    opt&=~(DWORD32)0x1000u; /* remove file-only requirement */
    if(((HRESULT(*)(void*,DWORD32))vt[9])(dlg,opt)<0)goto done; /* SetOptions */
    ((HRESULT(*)(void*,LPCWSTR))vt[17])(dlg,uwa_tr(L"Select Wizardry installation folder"));
    ((HRESULT(*)(void*,LPCWSTR))vt[18])(dlg,uwa_tr(L"Select Folder"));
    if(initial&&initial[0]){
        wcopy(current,UWA_PATH_CAP,initial);
        /* Default C:\\Games\\UWA may not exist before first install.
         * Start inside the closest existing ancestor, without creating it. */
        while(!uwa_path_exists_dir(current)){
            n=wlen(current);
            while(n>3&&current[n-1]!=L'\\')n--;
            if(n<=3){if(n>=3)current[3]=0;break;}
            current[n-1]=0;
        }
        shell=LoadLibraryExW(L"SHELL32.dll",(HANDLE)0,0);
        make_shellitem=shell?GetProcAddress(shell,"SHCreateItemFromParsingName"):(FARPROC)0;
        if(make_shellitem&&uwa_path_exists_dir(current)&&
           ((HRESULT(*)(LPCWSTR,void*,const UWA_GUID*,void**))make_shellitem)(current,(void*)0,&UWA_IID_IShellItem,&folder)>=0&&folder){
            ((HRESULT(*)(void*,void*))vt[12])(dlg,folder); /* SetFolder */
            ((ULONG_PTR(*)(void*))(*(void***)folder)[2])(folder); /* Release */
            folder=(void*)0;
        }
        if(shell)FreeLibrary(shell);
    }
    hr=((HRESULT(*)(void*,HWND))vt[3])(dlg,owner); /* IModalWindow::Show */
    if(hr<0)goto done;
    hr=((HRESULT(*)(void*,void**))vt[20])(dlg,&item); /* GetResult */
    if(hr<0||!item)goto done;
    hr=((HRESULT(*)(void*,DWORD32,LPWSTR*))(*(void***)item)[5])(item,UWA_SIGDN_FILESYSPATH,&result_path);
    if(hr>=0&&result_path){
        if(uwa_normalize_install_path(result_path,selected))return_value=1;
        else MessageBoxW(owner,L"Choose a local folder below the drive root, with a path shorter than 171 characters. System directories and network paths are not supported.",L"Invalid Installation Folder",MB_OK|MB_ICONERROR);
    }
done:
    if(result_path){HMODULE ole=GetModuleHandleW(L"ole32.dll");FARPROC f=ole?GetProcAddress(ole,"CoTaskMemFree"):(FARPROC)0;
        if(f)((void(*)(LPVOID))f)(result_path);
    }
    if(item)((ULONG_PTR(*)(void*))(*(void***)item)[2])(item);
    if(folder)((ULONG_PTR(*)(void*))(*(void***)folder)[2])(folder);
    if(dlg)((ULONG_PTR(*)(void*))(*(void***)dlg)[2])(dlg);
    if(has_com)CoUninitialize();
    return return_value;
}

/* SHBrowseForFolderW is deliberately used via dynamic Shell32 linkage to
 * preserve the existing no-CRT build. Make New Folder is supported. */
typedef int (*UWA_BROWSE_CALLBACK)(HWND,UINT,LPARAM,LPARAM);
typedef struct {
    HWND hwndOwner;LPVOID pidlRoot;LPWSTR pszDisplayName;LPCWSTR lpszTitle;
    UINT ulFlags;UWA_BROWSE_CALLBACK lpfn;LPARAM lParam;int iImage;
} UWA_BROWSEINFOW;
typedef LPVOID (*UWA_SHBROWSEFORFOLDERW)(UWA_BROWSEINFOW*);
typedef BOOL (*UWA_SHGETPATHFROMIDLISTW)(LPCVOID,LPWSTR);
static int uwa_browse_callback(HWND h,UINT msg,LPARAM lp,LPARAM data){
    (void)lp;
    if(msg==1&&data)SendMessageW(h,0x0467u,1,data); /* BFFM_INITIALIZED / BFFM_SETSELECTIONW */
    return 0;
}
static BOOL uwa_browse_install_folder(HWND owner,const wchar_t *initial,wchar_t *selected){
    int explorer=uwa_explorer_pick_folder(owner,initial,selected);
    if(explorer>=0)return explorer==1;
    /* Explorer dialog unavailable (e.g. Windows XP): classic fallback. */
    HMODULE sh=LoadLibraryExW(L"SHELL32.dll",(HANDLE)0,0);FARPROC f1,f2;
    UWA_BROWSEINFOW bi;LPVOID pidl;wchar_t display[260],tmp[260];BOOL ok=FALSE;
    if(!sh)return FALSE;
    f1=GetProcAddress(sh,"SHBrowseForFolderW");f2=GetProcAddress(sh,"SHGetPathFromIDListW");
    if(!f1||!f2){FreeLibrary(sh);return FALSE;}
    display[0]=0;tmp[0]=0;
    bi.hwndOwner=owner;bi.pidlRoot=(LPVOID)0;bi.pszDisplayName=display;
    bi.lpszTitle=uwa_tr(L"Select a folder for the Wizardry installation.");
    bi.ulFlags=0x0001u|0x0010u|0x0040u; /* RETURNONLYFSDIRS | EDITBOX | NEWDIALOGSTYLE */
    bi.lpfn=uwa_browse_callback;bi.lParam=(LPARAM)initial;bi.iImage=0;
    pidl=((UWA_SHBROWSEFORFOLDERW)f1)(&bi);
    if(pidl){
        if(((UWA_SHGETPATHFROMIDLISTW)f2)(pidl,tmp)&&uwa_normalize_install_path(tmp,selected))ok=TRUE;
        else MessageBoxW(owner,L"Choose a local folder below the drive root, with a path shorter than 171 characters. System directories and network paths are not supported.",L"Invalid Installation Folder",MB_OK|MB_ICONERROR);
        {
            HMODULE ole=GetModuleHandleW(L"OLE32.dll");FARPROC freepidl=ole?GetProcAddress(ole,"CoTaskMemFree"):(FARPROC)0;
            if(freepidl)((void(*)(LPVOID))freepidl)(pidl);
        }
    }
    FreeLibrary(sh);return ok;
}
/* Returns 0 for writable, 1 if administrator permissions may help, -1 for
 * other filesystem errors. Deleting the probe on close leaves no file behind. */
typedef DWORD32 (*UWA_LAST_ERROR_FN)(void);
static UWA_LAST_ERROR_FN uwa_last_error_fn(void){
    HMODULE k=GetModuleHandleW(L"KERNEL32.dll");FARPROC f=k?GetProcAddress(k,"GetLastError"):(FARPROC)0;
    return (UWA_LAST_ERROR_FN)f;
}
static int uwa_probe_existing_write(const wchar_t *path){
    wchar_t test[UWA_PATH_CAP];HANDLE h;DWORD32 e;
    UWA_LAST_ERROR_FN last_error=uwa_last_error_fn();
    uwa_join(test,UWA_PATH_CAP,path,L".UWA_INSTALL_WRITE_PROBE.tmp");
    h=CreateFileW(test,GENERIC_WRITE,0,(LPVOID)0,1u,0x80u|0x04000000u,(HANDLE)0);
    if(h!=INVALID_HANDLE_VALUE){CloseHandle(h);return 0;}
    e=last_error?last_error():0u;return (e==5u||e==1314u)?1:-1;
}
static int uwa_probe_install_write(const wchar_t *path,BOOL create){
    wchar_t parent[UWA_PATH_CAP];int n,probe;
    if(uwa_path_exists_dir(path))return uwa_probe_existing_write(path);
    if(!create)return -1;
    if(uwa_ensure_dir_tree(path))return uwa_probe_existing_write(path);
    /* The recursive mkdir helper checks file attributes after a failed
     * CreateDirectoryW and can overwrite GetLastError. Instead, probe the
     * nearest existing ancestor's real write rights. */
    wcopy(parent,UWA_PATH_CAP,path);
    n=wlen(parent);
    while(n>3){
        while(n>3&&parent[n-1]!=L'\\')n--;
        if(n<=3)break;
        parent[n-1]=0;n--;
        if(uwa_path_exists_dir(parent)){
            probe=uwa_probe_existing_write(parent);
            return probe==1?1:-1;
        }
    }
    return -1;
}

static HWND g_uwa_progress_hwnd=(HWND)0;
/* Win32 Common Controls progress bar: msctls_progress32, range 0-100. */
#define UWA_PBM_SETPOS 0x0402u
#define UWA_PBM_SETRANGE32 0x0406u
static int g_uwa_progress_pct=0;
static void uwa_progress_set(int pct,const wchar_t *status){
    HWND c;
    if(pct<0)pct=0;
    if(pct>100)pct=100;
    g_uwa_progress_pct=pct;
    if(!g_uwa_progress_hwnd)return;
    c=GetDlgItem(g_uwa_progress_hwnd,UWA_PROGRESS_STATUS);
    if(c&&status){SetWindowTextW(c,uwa_tr(status));UpdateWindow(c);}
    c=GetDlgItem(g_uwa_progress_hwnd,UWA_PROGRESS_METER);
    if(c){SendMessageW(c,UWA_PBM_SETPOS,(WPARAM)pct,0);UpdateWindow(c);}
}
/* Synchronously draw the 100% state, including children; do not sleep or
 * hold the UI after drawing. The next action may start immediately. */
typedef BOOL (*UWA_REDRAWWINDOW)(HWND,const RECT*,HANDLE,UINT);
typedef BOOL (*UWA_GDIFLUSH)(void);
static void uwa_progress_flush(void){
    HMODULE user32,gdi32;FARPROC redraw,flush;
    if(!g_uwa_progress_hwnd)return;
    user32=GetModuleHandleW(L"USER32.dll");
    redraw=user32?GetProcAddress(user32,"RedrawWindow"):(FARPROC)0;
    if(redraw){
        /* RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW */
        ((UWA_REDRAWWINDOW)redraw)(g_uwa_progress_hwnd,(const RECT*)0,(HANDLE)0,0x0181u);
    }else{
        HWND c=GetDlgItem(g_uwa_progress_hwnd,UWA_PROGRESS_METER);
        InvalidateRect(g_uwa_progress_hwnd,(const RECT*)0,TRUE);
        UpdateWindow(g_uwa_progress_hwnd);
        if(c){InvalidateRect(c,(const RECT*)0,TRUE);UpdateWindow(c);}
    }
    /* Flush queued GDI commands; intentionally no Sleep or artificial delay. */
    gdi32=GetModuleHandleW(L"GDI32.dll");
    flush=gdi32?GetProcAddress(gdi32,"GdiFlush"):(FARPROC)0;
    if(flush)((UWA_GDIFLUSH)flush)();
}

/* User-selectable installation options are collected before any copy begins.
 * Add future patch types in the v0.18.7 dialog layer, not a completion dialog. */
static void uwa_apply_selected_shortcuts(HWND owner,int game){
    if(g_uwa_install_options&UWA_OPT_DESKTOP){
        if(!uwa_create_desktop_shortcut(game))MessageBoxW(owner,L"The desktop shortcut could not be created.",L"Shortcut Error",MB_OK|MB_ICONERROR);
    }else if(!uwa_remove_desktop_shortcut(game)){
        MessageBoxW(owner,L"An existing desktop shortcut could not be removed.",L"Shortcut Warning",MB_OK|MB_ICONINFORMATION);
    }
    if(g_uwa_install_options&UWA_OPT_STARTMENU){
        if(!uwa_create_start_menu_shortcut(game))MessageBoxW(owner,L"The Start menu shortcut could not be created.",L"Shortcut Error",MB_OK|MB_ICONERROR);
    }else if(!uwa_remove_start_menu_shortcut(game)){
        MessageBoxW(owner,L"An existing Start menu shortcut could not be removed.",L"Shortcut Warning",MB_OK|MB_ICONINFORMATION);
    }
}
static void uwa_after_install_selected(HWND owner,int game){
    uwa_progress_set(98,L"Creating selected shortcuts...");
    uwa_apply_selected_shortcuts(owner,game);
    if(g_uwa_install_options&UWA_OPT_OPENFOLDER){
        const wchar_t *folder=(game==8)?g_uwa_gold_base_root:g_uwa_root;
        shell_execute_open(owner,folder,(LPCWSTR)0,folder);
    }
}

/* ---------------- v0.17: shared DOSBox-X lifetime ----------------
 * DOSBox-X is shared by Wizardry 1..7.  Keep it while any game has
 * installation evidence.  When the final game is uninstalled, remove only
 * the 154 paths that came from Files\\DOSBox-X.zip; user-added files are not
 * enumerated or deleted.  Directories are removed only when empty. */
#include "uwa_dosbox_manifest_v0187r2.inc"

static BOOL uwa_game_has_install_evidence_v017(int game){
    wchar_t p[UWA_PATH_CAP],dn[64],mn[64];
    if(game<1||game>7)return FALSE;
    /* Runtime-side evidence.  This is deliberately conservative so a partial
     * game installation does not cause the shared DOSBox-X to be removed. */
    uwa_join(p,UWA_PATH_CAP,g_uwa_root,g_uwa_launcher_name[game-1]);if(uwa_path_exists_file(p))return TRUE;
    uwa_join(p,UWA_PATH_CAP,g_uwa_config_root,g_uwa_launcher_conf_name[game-1]);if(uwa_path_exists_file(p))return TRUE;
    uwa_game_runtime_names(game,dn,64,mn,64);
    uwa_join(p,UWA_PATH_CAP,g_uwa_config_root,dn);if(uwa_path_exists_file(p))return TRUE;
    uwa_join(p,UWA_PATH_CAP,g_uwa_config_root,mn);if(uwa_path_exists_file(p))return TRUE;
    if(game<=5){
        wchar_t names[UWA_W15_MAX_FILES][64];int i,count=uwa_w15_names(game,names);
        for(i=0;i<count;i++){uwa_join(p,UWA_PATH_CAP,g_uwa_w15_root,names[i]);if(uwa_path_exists_file(p))return TRUE;}
    }else{
        const wchar_t *dir=(game==6)?L"BANE":L"DSAVANT";
        const wchar_t *bat=(game==6)?L"PLAYBANE.BAT":L"WIZARDRY.BAT";
        wchar_t gd[UWA_PATH_CAP],w15[UWA_PATH_CAP],pif[32];
        uwa_join(gd,UWA_PATH_CAP,g_uwa_game_root,dir);
        uwa_join(p,UWA_PATH_CAP,gd,bat);if(uwa_path_exists_file(p))return TRUE;
        uwa_join(p,UWA_PATH_CAP,gd,L"SCENARIO.HDR");if(uwa_path_exists_file(p))return TRUE;
        uwa_join(w15,UWA_PATH_CAP,g_uwa_game_root,L"WIZARD15");
        wcopy(pif,32,L"WIZARDRY ");wappend_char(pif,32,(wchar_t)(L'0'+game));wappend(pif,32,L".PIF");
        uwa_join(p,UWA_PATH_CAP,w15,pif);if(uwa_path_exists_file(p))return TRUE;
    }
    return FALSE;
}
static int uwa_count_installed_games_v017(void){int g,n=0;for(g=1;g<=7;g++)if(uwa_game_has_install_evidence_v017(g))n++;return n;}

static void uwa_runtime_remove_empty_dirs_v017(const wchar_t *dir){
    wchar_t pat[UWA_PATH_CAP],child[UWA_PATH_CAP];WIN32_FIND_DATAW fd;HANDLE h;
    if(!uwa_path_exists_dir(dir))return;
    uwa_join(pat,UWA_PATH_CAP,dir,L"*");h=FindFirstFileW(pat,&fd);
    if(h!=INVALID_HANDLE_VALUE){
        do{
            if(uwa_is_dot_name(fd.cFileName))continue;
            if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){
                uwa_join(child,UWA_PATH_CAP,dir,fd.cFileName);
                uwa_runtime_remove_empty_dirs_v017(child);
            }
        }while(FindNextFileW(h,&fd));
        FindClose(h);
    }
    RemoveDirectoryW(dir); /* only succeeds when actually empty */
}

static BOOL uwa_uninstall_dosbox_runtime_v017(DWORD32 *removed,DWORD32 *failed){
    int i;wchar_t p[UWA_PATH_CAP];DWORD32 r=0,f=0;
    for(i=0;i<UWA_DOSBOX_MANAGED_V0187R2_COUNT;i++){
        uwa_join(p,UWA_PATH_CAP,g_uwa_dosbox_root,g_uwa_dosbox_managed_v0187r2[i]);
        if(uwa_path_exists_file(p)){
            SetFileAttributesW(p,FILE_ATTRIBUTE_NORMAL);
            if(DeleteFileW(p))r++;else f++;
        }
    }
    uwa_runtime_remove_empty_dirs_v017(g_uwa_dosbox_root);
    if(removed)*removed=r;if(failed)*failed=f;return f==0;
}

#endif
