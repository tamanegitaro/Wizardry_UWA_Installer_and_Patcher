/* v1.0.4: installer-owned dialogs use the standard Windows look.
 * - Segoe UI 9pt, Windows UX layout metrics in dialog units (7 DLU margins,
 *   50x14 push buttons, 14 DLU edit, 10 DLU check boxes, right-aligned
 *   commit buttons), sunken WS_EX_CLIENTEDGE edit instead of a flat border.
 * - Created inside the ComCtl32 v6 activation context (uwa_std_begin/end),
 *   so controls and the progress bar are themed.
 * - The CD-missing notice is a plain MessageBoxW.
 * The original UWA main window is not touched.
 * v1.0.5: the Wizardry 1-5 CGA option is removed (svga_s3 CONF only).
 * English and Japanese EXEs are built from this source (UWA_LANG_JA).
 * Other behaviour is unchanged from v1.0.4. */
#ifndef UWA_UI_V0187_INCLUDED
#define UWA_UI_V0187_INCLUDED 1
__declspec(dllimport) LPWSTR GetCommandLineW(void);

typedef BOOL (*UWA_ENABLE_WINDOW)(HWND,BOOL);
typedef BOOL (*UWA_POST_MESSAGE)(HWND,UINT,WPARAM,LPARAM);
static BOOL uwa_v017_enable_window(HWND h,BOOL on){
    HMODULE m=GetModuleHandleW(L"USER32.dll");FARPROC fp=m?GetProcAddress(m,"EnableWindow"):(FARPROC)0;
    return fp?((UWA_ENABLE_WINDOW)fp)(h,on):FALSE;
}
static BOOL uwa_v017_post_message(HWND h,UINT msg,WPARAM w,LPARAM l){
    HMODULE m=GetModuleHandleW(L"USER32.dll");FARPROC fp=m?GetProcAddress(m,"PostMessageW"):(FARPROC)0;
    return fp?((UWA_POST_MESSAGE)fp)(h,msg,w,l):FALSE;
}
#define UWA_INSTALL_BUTTON 2401
#define UWA_INSTALL_CANCEL 2402
#define UWA_INSTALL_UPD 2403
#define UWA_INSTALL_DESKTOP 2405
#define UWA_INSTALL_START 2406
#define UWA_INSTALL_OPEN 2407
#define UWA_INSTALL_PROGRESS 2410
#define UWA_INSTALL_BROWSE 2412

/* Only a locally available, hash-verified Files\wgup.exe enables the
 * Gold 1.1b update checkbox. Automatic downloading has been removed. */
static const char *g_uwa_gold_wgup_sha="13a86216ecd8a50043d108cb6e025da129f6d013eae729cd3d7a4a22bd6f7eda";
static BOOL uwa_v017_update_available(void){
    wchar_t root[UWA_PATH_CAP],p[UWA_PATH_CAP];
    if(!uwa_get_files_root(root,UWA_PATH_CAP))return FALSE;
    uwa_join(p,UWA_PATH_CAP,root,L"wgup.exe");
    return uwa_path_exists_file(p)&&uwa_runtime_hash_file_is(p,g_uwa_gold_wgup_sha);
}
/* Safe child arguments: the full folder is quoted, no shell interpreter. */
static int uwa_v017_hex_digit(wchar_t c){
    c=upper_ascii(c);if(c>=L'0'&&c<=L'9')return c-L'0';
    if(c>=L'A'&&c<=L'F')return c-L'A'+10;return -1;
}
static int uwa_v017_parse_gold_child_flags(void){
    const wchar_t *cmd=GetCommandLineW();const wchar_t *tag=L"--uwa-options=";int i,j,hi,lo;
    if(!cmd)return 0;
    for(i=0;cmd[i];i++){
        for(j=0;tag[j]&&cmd[i+j]==tag[j];j++);
        if(!tag[j]){
            if(!cmd[i+j]||!cmd[i+j+1])return 0;
            hi=uwa_v017_hex_digit(cmd[i+j]);lo=uwa_v017_hex_digit(cmd[i+j+1]);
            return (hi>=0&&lo>=0)?((hi<<4)|lo)&15:0;
        }
    }
    return 0;
}
/* Return 0 for normal GUI, game ID 1..8 for an elevated child. */
static int uwa_v0187r3_parse_child(BOOL *uninstall,wchar_t *root){
    const wchar_t *cmd=GetCommandLineW();const wchar_t *tag;wchar_t raw[UWA_PATH_CAP];
    int i,j,k,game=0;
    if(!cmd||!uninstall||!root)return 0;
    *uninstall=FALSE;
    for(i=0;cmd[i];i++){
        tag=L"--uwa-install=";
        for(j=0;tag[j]&&cmd[i+j]==tag[j];j++);
        if(!tag[j]&&cmd[i+j]>=L'1'&&cmd[i+j]<=L'8'){game=cmd[i+j]-L'0';break;}
        tag=L"--uwa-uninstall=";
        for(j=0;tag[j]&&cmd[i+j]==tag[j];j++);
        if(!tag[j]&&cmd[i+j]>=L'1'&&cmd[i+j]<=L'8'){game=cmd[i+j]-L'0';*uninstall=TRUE;break;}
    }
    if(!game)return 0;
    tag=L"--uwa-root=\"";raw[0]=0;
    for(i=0;cmd[i];i++){
        for(j=0;tag[j]&&cmd[i+j]==tag[j];j++);
        if(!tag[j]){
            i+=j;
            for(k=0;cmd[i]&&cmd[i]!=L'"'&&k<UWA_PATH_CAP-1;k++,i++)raw[k]=cmd[i];
            raw[k]=0;
            if(cmd[i]!=L'"')return -1;
            return uwa_normalize_install_path(raw,root)?game:-1;
        }
    }
    return -1;
}
static BOOL uwa_v0187r3_child_protected(void){
    const wchar_t *cmd=GetCommandLineW(),*tag=L"--uwa-protected=";int i,j;
    if(!cmd)return FALSE;
    for(i=0;cmd[i];i++){
        for(j=0;tag[j]&&cmd[i+j]==tag[j];j++);
        if(!tag[j])return cmd[i+j]==L'1';
    }
    return FALSE;
}
typedef struct {
    DWORD32 cbSize,fMask;HWND hwnd;LPCWSTR lpVerb,lpFile,lpParameters,lpDirectory;
    int nShow;HINSTANCE hInstApp;LPVOID lpIDList;LPCWSTR lpClass;
    HANDLE hkeyClass;DWORD32 dwHotKey;HANDLE hIcon,hProcess;
} UWA_SHELLEXECUTEINFOW;
typedef BOOL (*UWA_SHELLEXECUTEEXW)(UWA_SHELLEXECUTEINFOW*);
typedef DWORD32 (*UWA_WAITFORONE)(HANDLE,DWORD32);
typedef BOOL (*UWA_GETEXITCODE)(HANDLE,DWORD32*);
static BOOL uwa_v0187r3_runas(HWND owner,int game,BOOL uninstall,int flags,const wchar_t *root){
    wchar_t self[UWA_PATH_CAP],work[UWA_PATH_CAP],params[UWA_PATH_CAP+100];
    HMODULE sh,k;FARPROC fp,fpwait,fpexit;UWA_SHELLEXECUTEINFOW info;
    BYTE *bytes=(BYTE*)&info;ULONG_PTR i;DWORD32 exitcode=7;
    BOOL result=FALSE;static const wchar_t digits[]=L"0123456789ABCDEF";
    if(!root||!GetModuleFileNameW((HMODULE)0,self,UWA_PATH_CAP)||!uwa_get_exe_dir(work,UWA_PATH_CAP))return FALSE;
    wcopy(params,UWA_PATH_CAP+100,uninstall?L"--uwa-uninstall=":L"--uwa-install=");
    wappend_char(params,UWA_PATH_CAP+100,(wchar_t)(L'0'+game));
    wappend(params,UWA_PATH_CAP+100,L" --uwa-options=");
    wappend_char(params,UWA_PATH_CAP+100,digits[(flags>>4)&15]);
    wappend_char(params,UWA_PATH_CAP+100,digits[flags&15]);
    wappend(params,UWA_PATH_CAP+100,L" --uwa-protected=");
    wappend_char(params,UWA_PATH_CAP+100,g_uwa_install_protected?L'1':L'0');
    wappend(params,UWA_PATH_CAP+100,L" --uwa-root=\"");
    wappend(params,UWA_PATH_CAP+100,root);wappend_char(params,UWA_PATH_CAP+100,L'"');
    sh=LoadLibraryExW(L"SHELL32.dll",(HANDLE)0,0);if(!sh)return FALSE;
    k=GetModuleHandleW(L"KERNEL32.dll");
    fp=GetProcAddress(sh,"ShellExecuteExW");
    fpwait=k?GetProcAddress(k,"WaitForSingleObject"):(FARPROC)0;
    fpexit=k?GetProcAddress(k,"GetExitCodeProcess"):(FARPROC)0;
    if(!fp||!fpwait||!fpexit){FreeLibrary(sh);return FALSE;}
    for(i=0;i<sizeof(info);i++)bytes[i]=0;
    info.cbSize=(DWORD32)sizeof(info);info.fMask=0x40u;
    info.hwnd=owner;info.lpVerb=L"runas";info.lpFile=self;
    info.lpParameters=params;info.lpDirectory=work;info.nShow=SW_SHOWNORMAL;
    if(((UWA_SHELLEXECUTEEXW)fp)(&info)&&info.hProcess){
        if(((UWA_WAITFORONE)fpwait)(info.hProcess,0xffffffffu)==0u&&
           ((UWA_GETEXITCODE)fpexit)(info.hProcess,&exitcode)&&exitcode==0u)result=TRUE;
        CloseHandle(info.hProcess);
    }
    FreeLibrary(sh);return result;
}

#define UWA_WS_EX_CLIENTEDGE 0x00000200u
#define UWA_SS_ENDELLIPSIS 0x00004000u
#define UWA_WM_NEXTDLGCTL 0x0028u
#define UWA_DS_CENTER 0x00000800u
#define UWA_STD_DLG_STYLE (WS_POPUP|WS_CAPTION|WS_SYSMENU|DS_MODALFRAME|DS_SETFONT|UWA_DS_CENTER)
static BYTE *uwa_std_add_item_ex(BYTE *p,DWORD32 style,DWORD32 ex,short x,short y,short cx,short cy,WORD id,WORD atom,const wchar_t *title){
    BYTE *start=uwa_align4(p);p=uwa_add_item(p,style,x,y,cx,cy,id,atom,title);
    *((DWORD32*)(start+4))=ex;return p;
}
/* Standard dialog header: title + Segoe UI 9pt. */
static WORD *uwa_std_dialog_header(WORD *w,WORD count,short cx,short cy,const wchar_t *title){
    *((DWORD32*)w)=UWA_STD_DLG_STYLE;w+=2;*((DWORD32*)w)=0;w+=2;
    w=uwa_putw(w,count);w=uwa_putw(w,0);w=uwa_putw(w,0);
    w=uwa_putw(w,(WORD)cx);w=uwa_putw(w,(WORD)cy);
    w=uwa_putw(w,0);w=uwa_putw(w,0);w=uwa_putws(w,uwa_tr(title));
    w=uwa_putw(w,9);w=uwa_putws(w,UWA_DLG_FONT);
    return w;
}
/* Focus the default command button (Enter would otherwise press Browse). */
static void uwa_std_focus(HWND dlg,int id){
    HWND c=GetDlgItem(dlg,id);
    if(c)SendMessageW(dlg,UWA_WM_NEXTDLGCTL,(WPARAM)c,1);
}
/* Register the native progress class before creating our runtime dialog. */
typedef struct { DWORD32 dwSize,dwICC; } UWA_INITCOMMONCONTROLSEX;
typedef BOOL (*UWA_INITCOMMONCONTROLSEX_FN)(const UWA_INITCOMMONCONTROLSEX*);
static BOOL uwa_v0187r1_init_progress_class(void){
    static BOOL initialized=FALSE;
    HMODULE m;FARPROC fn;UWA_INITCOMMONCONTROLSEX icc;
    if(initialized)return TRUE;
    m=LoadLibraryExW(L"comctl32.dll",(HANDLE)0,0);
    if(!m)return FALSE;
    fn=GetProcAddress(m,"InitCommonControlsEx");
    if(!fn)return FALSE;
    icc.dwSize=(DWORD32)sizeof(icc);icc.dwICC=0x20u; /* ICC_PROGRESS_CLASS */
    if(!((UWA_INITCOMMONCONTROLSEX_FN)fn)(&icc))return FALSE;
    initialized=TRUE;
    return TRUE;
}
static int g_uwa_v017_game=0;
static BOOL g_uwa_v017_child=FALSE;
static BOOL g_uwa_v017_installing=FALSE;
static BOOL g_uwa_v0187r1_finished=FALSE;
static BOOL g_uwa_v0187r1_success=FALSE;
static BOOL g_uwa_v017_update_ready=FALSE;
static BOOL (*g_uwa_v017_work)(HWND)=0;

static void uwa_v017_lock_ui(HWND h){
    int ids[]={UWA_INSTALL_BUTTON,UWA_INSTALL_CANCEL,UWA_INSTALL_DESKTOP,
        UWA_INSTALL_START,UWA_INSTALL_OPEN,UWA_INSTALL_UPD,UWA_INSTALL_BROWSE};int i;
    for(i=0;i<(int)(sizeof(ids)/sizeof(ids[0]));i++){
        HWND c=GetDlgItem(h,ids[i]);if(c)uwa_v017_enable_window(c,FALSE);
    }
}
static int uwa_v017_read_flags(HWND h){
    int flags=0;
    if(IsDlgButtonChecked(h,UWA_INSTALL_DESKTOP)==BST_CHECKED)flags|=UWA_OPT_DESKTOP;
    if(IsDlgButtonChecked(h,UWA_INSTALL_START)==BST_CHECKED)flags|=UWA_OPT_STARTMENU;
    if(IsDlgButtonChecked(h,UWA_INSTALL_OPEN)==BST_CHECKED)flags|=UWA_OPT_OPENFOLDER;
    if(g_uwa_v017_game==8&&g_uwa_v017_update_ready&&IsDlgButtonChecked(h,UWA_INSTALL_UPD)==BST_CHECKED)
        flags|=UWA_OPT_GOLD_UPDATE;
    return flags;
}
static INT_PTR uwa_v017_install_proc(HWND h,UINT m,WPARAM w,LPARAM l){
    (void)l;
    if(m==WM_INITDIALOG){
        int flags;HWND meter;uwa_apply_original_icon(h);g_uwa_progress_hwnd=h;uwa_complete_load_defaults();
        g_uwa_progress_pct=0;meter=GetDlgItem(h,UWA_PROGRESS_METER);
        if(meter){SendMessageW(meter,UWA_PBM_SETRANGE32,0,100);SendMessageW(meter,UWA_PBM_SETPOS,0,0);}
        if(g_uwa_v017_child)flags=g_uwa_install_options;
        else{
            flags=(g_uwa_complete_defaults.desktop?UWA_OPT_DESKTOP:0)|
                  (g_uwa_complete_defaults.start_menu?UWA_OPT_STARTMENU:0)|
                  (g_uwa_complete_defaults.open_folder?UWA_OPT_OPENFOLDER:0)|
                  (g_uwa_v017_update_ready?UWA_OPT_GOLD_UPDATE:0);
        }
        CheckDlgButton(h,UWA_INSTALL_DESKTOP,(flags&UWA_OPT_DESKTOP)?BST_CHECKED:0);
        CheckDlgButton(h,UWA_INSTALL_START,(flags&UWA_OPT_STARTMENU)?BST_CHECKED:0);
        CheckDlgButton(h,UWA_INSTALL_OPEN,(flags&UWA_OPT_OPENFOLDER)?BST_CHECKED:0);
        if(g_uwa_v017_game==8){
            CheckDlgButton(h,UWA_INSTALL_UPD,((flags&UWA_OPT_GOLD_UPDATE)&&g_uwa_v017_update_ready)?BST_CHECKED:0);
            uwa_v017_enable_window(GetDlgItem(h,UWA_INSTALL_UPD),g_uwa_v017_update_ready&&!g_uwa_v017_child);
        }
        uwa_progress_set(0,g_uwa_v017_child?L"Starting elevated installation...":L"Choose options, then click Install.");
        if(g_uwa_v017_child){uwa_v017_lock_ui(h);uwa_v017_post_message(h,WM_COMMAND,(WPARAM)UWA_INSTALL_BUTTON,0);return TRUE;}
        uwa_std_focus(h,UWA_INSTALL_BUTTON);
        return FALSE;
    }
    if(m==WM_COMMAND&&HIWORD(w)==BN_CLICKED){
        UINT id=LOWORD(w);
        if(id==UWA_INSTALL_BROWSE&&!g_uwa_v017_installing&&!g_uwa_v0187r1_finished&&!g_uwa_v017_child){
            wchar_t selected[UWA_PATH_CAP],start[UWA_PATH_CAP];
            start[0]=0;GetWindowTextW(GetDlgItem(h,UWA_PROGRESS_PATH),start,UWA_PATH_CAP);
            if(uwa_browse_install_folder(h,start,selected))SetWindowTextW(GetDlgItem(h,UWA_PROGRESS_PATH),selected);
            return TRUE;
        }
        if(id==UWA_INSTALL_BUTTON&&!g_uwa_v017_installing){
            BOOL ok;
            if(g_uwa_v0187r1_finished){
                g_uwa_progress_hwnd=(HWND)0;
                EndDialog(h,g_uwa_v0187r1_success?1:0);
                return TRUE;
            }
            if(!g_uwa_v017_child){
                wchar_t raw[UWA_PATH_CAP],selected[UWA_PATH_CAP];int perm;
                raw[0]=0;GetWindowTextW(GetDlgItem(h,UWA_PROGRESS_PATH),raw,UWA_PATH_CAP);
                if(!uwa_normalize_install_path(raw,selected)){
                    MessageBoxW(h,L"Choose a local installation folder using Browse. The folder must not be a drive root or system directory.",L"Invalid Installation Folder",MB_OK|MB_ICONERROR);return TRUE;
                }
                if(g_uwa_v017_game==8)uwa_set_gold_root(selected);
                else uwa_set_game_root(selected);
                if(g_uwa_v017_game<=5){if(!uwa_confirm_w15_install(h,g_uwa_v017_game))return TRUE;}
                else if(g_uwa_v017_game<=7){if(!uwa_confirm_w67_install(h,g_uwa_v017_game))return TRUE;}
                perm=uwa_probe_install_write(selected,TRUE);
                if(perm<0){MessageBoxW(h,L"The installation folder could not be created or accessed. Please select another folder.",L"Folder Error",MB_OK|MB_ICONERROR);return TRUE;}
                g_uwa_install_protected=(perm==1);
            }
            g_uwa_install_options=uwa_v017_read_flags(h);
            g_uwa_v017_installing=TRUE;uwa_v017_lock_ui(h);
            uwa_progress_set(1,L"Starting installation...");
            ok=g_uwa_v017_work&&g_uwa_v017_work(h);
            if(ok)uwa_progress_set(100,L"Installation complete.");
            else uwa_progress_set(g_uwa_progress_pct,L"Installation was cancelled or failed. Close to return.");
            uwa_progress_flush();
            g_uwa_v017_installing=FALSE;
            g_uwa_v0187r1_finished=TRUE;g_uwa_v0187r1_success=ok;
            /* Only the elevated worker window may close after success.
             * The initiating user's Install Wizardry dialog always remains
             * open with 100% progress and a Close button. */
            if(g_uwa_v017_child&&ok){g_uwa_progress_hwnd=(HWND)0;EndDialog(h,1);return TRUE;}
            SetWindowTextW(GetDlgItem(h,UWA_INSTALL_BUTTON),uwa_tr(L"Close"));
            uwa_v017_enable_window(GetDlgItem(h,UWA_INSTALL_BUTTON),TRUE);
            /* Cancel becomes inactive; the single Close button handles both outcomes. */
            return TRUE;
        }
        if(id==UWA_INSTALL_CANCEL&&!g_uwa_v017_installing&&!g_uwa_v0187r1_finished){
            g_uwa_progress_hwnd=(HWND)0;EndDialog(h,0);return TRUE;
        }
    }
    if(m==WM_CLOSE&&!g_uwa_v017_installing){
        BOOL success=g_uwa_v0187r1_finished&&g_uwa_v0187r1_success;
        g_uwa_progress_hwnd=(HWND)0;EndDialog(h,success?1:0);return TRUE;
    }
    if(m==WM_CLOSE)return TRUE;
    return FALSE;
}
static BOOL uwa_v017_install_dialog(HWND owner,int game,const wchar_t *path,BOOL child,BOOL(*work)(HWND)){
    BYTE buf[3600];BYTE *p=buf;WORD *w=(WORD*)p;
    BOOL gold=(game==8),optional=gold;
    WORD count=(WORD)(optional?11:10);
    /* Layout in dialog units (Windows UX guideline metrics). */
    const short W=300,M=7,BW=UWA_STD_BW,BH=14,GAP=4;
    short extra=optional?14:0;
    short status_y=(short)(89+extra),meter_y=(short)(status_y+11),button_y=(short)(meter_y+21);
    short H=(short)(button_y+BH+M);
    INT_PTR result;ULONG_PTR cookie;
    g_uwa_v017_game=game;g_uwa_v017_child=child;g_uwa_v017_installing=FALSE;
    g_uwa_v0187r1_finished=FALSE;g_uwa_v0187r1_success=FALSE;
    cookie=uwa_std_begin(); /* themed ComCtl32 v6 for this dialog only */
    if(!uwa_v0187r1_init_progress_class()){
        MessageBoxW(owner,L"Windows Common Controls could not initialize the progress bar.",L"Installer Error",MB_OK|MB_ICONERROR);uwa_std_end(cookie);return FALSE;
    }
    g_uwa_v017_work=work;
    g_uwa_v017_update_ready=gold?uwa_v017_update_available():FALSE;
    w=uwa_std_dialog_header(w,count,W,H,L"Install Wizardry");p=(BYTE*)w;
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|SS_LEFT,M,7,W-2*M,8,2411,0x0082,uwa_tr(L"Installation folder:"));
    /* Do not make the read-only folder path a tab stop: the dialog manager
     * would otherwise focus it and select all text in blue on open. */
    p=uwa_std_add_item_ex(p,WS_CHILD|WS_VISIBLE|ES_READONLY|ES_AUTOHSCROLL,UWA_WS_EX_CLIENTEDGE,
        M,18,W-2*M-BW-GAP,BH,UWA_PROGRESS_PATH,0x0081,path?path:L"");
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP|(child?WS_DISABLED:0),W-M-BW,18,BW,BH,UWA_INSTALL_BROWSE,0x0080,uwa_tr(L"Browse..."));
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_AUTOCHECKBOX,M,40,W-2*M,10,UWA_INSTALL_DESKTOP,0x0080,uwa_tr(L"Create a desktop shortcut"));
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_AUTOCHECKBOX,M,54,W-2*M,10,UWA_INSTALL_START,0x0080,uwa_tr(L"Create a Start menu shortcut"));
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_AUTOCHECKBOX,M,68,W-2*M,10,UWA_INSTALL_OPEN,0x0080,uwa_tr(L"Open the installation folder when finished"));
    if(gold){
        p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_AUTOCHECKBOX|
            (g_uwa_v017_update_ready?0:WS_DISABLED),M,82,W-2*M,10,UWA_INSTALL_UPD,0x0080,uwa_tr(L"Update Wizardry Gold to version 1.1b"));
    }
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|SS_LEFT|UWA_SS_ENDELLIPSIS,M,status_y,W-2*M,8,UWA_PROGRESS_STATUS,0x0082,uwa_tr(L"Choose options, then click Install."));
    p=uwa_add_item_class(p,WS_CHILD|WS_VISIBLE,M,meter_y,W-2*M,10,UWA_PROGRESS_METER,L"msctls_progress32");
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON,W-M-BW-GAP-BW,button_y,BW,BH,UWA_INSTALL_BUTTON,0x0080,uwa_tr(L"Install"));
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP,W-M-BW,button_y,BW,BH,UWA_INSTALL_CANCEL,0x0080,uwa_tr(L"Cancel"));
    /* count includes the standard dialog atoms above; future patches add rows
     * and increment this count instead of creating a post-install wizard. */
    result=DialogBoxIndirectParamW(g_self,buf,owner,uwa_v017_install_proc,0);
    uwa_std_end(cookie);
    g_uwa_progress_hwnd=(HWND)0;
    return result==1;
}

static BOOL uwa_v017_game_work(HWND owner){
    int game=g_uwa_v017_game;
    uwa_progress_set(8,L"Checking runtime files...");
    uwa_progress_set(18,L"Installing DOSBox-X runtime...");
    if(!uwa_ensure_dosbox_runtime(owner))return FALSE;
    uwa_progress_set(48,game<=5?L"Copying Wizardry game files from the UWA CD...":L"Copying Wizardry game files and applying verified patches...");
    if(game<=5){if(!uwa_install_w15_after_confirm(owner,game))return FALSE;}
    else if(!uwa_install_w67_after_confirm(owner,game))return FALSE;
    uwa_progress_set(82,L"Installing launcher and configuration files...");
    if(!uwa_copy_game_runtime_files(owner,game))return FALSE;
    if(!g_uwa_v017_child)uwa_after_install_selected(owner,game);
    return TRUE;
}
static BOOL uwa_v0187r3_game_parent_work(HWND owner){
    BOOL ok;
    if(!g_uwa_install_protected)return uwa_v017_game_work(owner);
    uwa_progress_set(15,L"Waiting for administrator permission...");
    ok=uwa_v0187r3_runas(owner,g_uwa_v017_game,FALSE,g_uwa_install_options,g_uwa_root);
    if(!ok){MessageBoxW(owner,L"Administrator installation was cancelled or failed.",L"Installation Error",MB_OK|MB_ICONERROR);return FALSE;}
    uwa_after_install_selected(owner,g_uwa_v017_game);
    return TRUE;
}
static BOOL uwa_v016_install_game(HWND owner,int game){
    if(game<1||game>7)return FALSE;
    uwa_set_game_root(L"C:\\Games\\UWA");g_uwa_install_protected=FALSE;
    if(!uwa_preflight_game_runtime_support(owner,game))return FALSE;
    return uwa_v017_install_dialog(owner,game,g_uwa_root,FALSE,uwa_v0187r3_game_parent_work);
}
/* Uninstall uses a folder picker instead of the removed drive selector. */
#define UWA_UNINSTALL_PATH 2501
#define UWA_UNINSTALL_BROWSE 2502
static wchar_t g_uwa_uninstall_selected[UWA_PATH_CAP];
static INT_PTR uwa_v0187r3_uninstall_path_proc(HWND h,UINT m,WPARAM w,LPARAM l){
    (void)l;
    if(m==WM_INITDIALOG){uwa_apply_original_icon(h);SetWindowTextW(GetDlgItem(h,UWA_UNINSTALL_PATH),g_uwa_uninstall_selected);uwa_std_focus(h,IDOK);return FALSE;}
    if(m==WM_COMMAND&&HIWORD(w)==BN_CLICKED){
        UINT id=LOWORD(w);
        if(id==UWA_UNINSTALL_BROWSE){
            wchar_t chosen[UWA_PATH_CAP];
            if(uwa_browse_install_folder(h,g_uwa_uninstall_selected,chosen)){
                wcopy(g_uwa_uninstall_selected,UWA_PATH_CAP,chosen);
                SetWindowTextW(GetDlgItem(h,UWA_UNINSTALL_PATH),chosen);
            }
            return TRUE;
        }
        if(id==IDOK){
            wchar_t checked[UWA_PATH_CAP];
            if(!uwa_normalize_install_path(g_uwa_uninstall_selected,checked)||!uwa_path_exists_dir(checked)){
                MessageBoxW(h,L"Select an existing installation folder using Browse.",L"Folder Not Found",MB_OK|MB_ICONERROR);return TRUE;
            }
            EndDialog(h,1);return TRUE;
        }
        if(id==IDCANCEL){EndDialog(h,0);return TRUE;}
    }
    if(m==WM_CLOSE){EndDialog(h,0);return TRUE;}
    return FALSE;
}
static BOOL uwa_v0187r3_choose_uninstall_folder(HWND owner,int game,wchar_t *chosen){
    BYTE buf[1400];BYTE *p=buf;WORD *w=(WORD*)p;INT_PTR r;ULONG_PTR cookie;
    const short W=300,M=7,BW=UWA_STD_BW,BH=14,GAP=4,BY=43;
    uwa_default_install_path(game,g_uwa_uninstall_selected);
    w=uwa_std_dialog_header(w,5,W,BY+BH+M,L"Uninstall Wizardry");p=(BYTE*)w;
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|SS_LEFT,M,7,W-2*M,8,2500,0x0082,uwa_tr(L"Select the existing installation folder:"));
    p=uwa_std_add_item_ex(p,WS_CHILD|WS_VISIBLE|ES_READONLY|ES_AUTOHSCROLL,UWA_WS_EX_CLIENTEDGE,
        M,18,W-2*M-BW-GAP,BH,UWA_UNINSTALL_PATH,0x0081,L"");
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP,W-M-BW,18,BW,BH,UWA_UNINSTALL_BROWSE,0x0080,uwa_tr(L"Browse..."));
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON,W-M-BW-GAP-BW,BY,BW,BH,IDOK,0x0080,uwa_tr(L"Uninstall"));
    p=uwa_add_item(p,WS_CHILD|WS_VISIBLE|WS_TABSTOP,W-M-BW,BY,BW,BH,IDCANCEL,0x0080,uwa_tr(L"Cancel"));
    cookie=uwa_std_begin();
    r=DialogBoxIndirectParamW(g_self,buf,owner,uwa_v0187r3_uninstall_path_proc,0);
    uwa_std_end(cookie);
    if(r!=1)return FALSE;
    wcopy(chosen,UWA_PATH_CAP,g_uwa_uninstall_selected);return TRUE;
}
static BOOL uwa_v0187r3_uninstall_game_core(HWND owner,int game){
    BOOL ok;
    if(game<=5){ok=uwa_uninstall_w15(owner,game);if(ok)uwa_remove_game_runtime_files(game);}
    else {ok=uwa_uninstall_w67(owner,game);if(ok)uwa_remove_game_runtime_files(game);}
    if(!ok)return FALSE;
    if(uwa_count_installed_games_v017()==0){
        DWORD32 removed=0,failed=0;
        if(!uwa_uninstall_dosbox_runtime_v017(&removed,&failed))
            MessageBoxW(owner,L"The last Wizardry 1-7 game was removed, but one or more managed DOSBox-X files could not be deleted. User-added files were preserved.",L"Uninstall Warning",MB_OK|MB_ICONINFORMATION);
    }
    RemoveDirectoryW(g_uwa_config_root);RemoveDirectoryW(g_uwa_w15_root);
    RemoveDirectoryW(g_uwa_game_root);RemoveDirectoryW(g_uwa_root);
    return TRUE;
}
static BOOL uwa_v016_uninstall_game(HWND owner,int game){
    wchar_t selected[UWA_PATH_CAP];int probe;BOOL ok;
    if(game<1||game>7||!uwa_v0187r3_choose_uninstall_folder(owner,game,selected))return FALSE;
    uwa_set_game_root(selected);probe=uwa_probe_install_write(selected,FALSE);
    if(probe<0){MessageBoxW(owner,L"The folder could not be accessed.",L"Uninstall Error",MB_OK|MB_ICONERROR);return FALSE;}
    ok=(probe==1)?uwa_v0187r3_runas(owner,game,TRUE,0,selected):uwa_v0187r3_uninstall_game_core(owner,game);
    if(ok){
        BOOL desktop_ok=uwa_remove_desktop_shortcut(game),start_ok=uwa_remove_start_menu_shortcut(game);
        if(!desktop_ok||!start_ok)MessageBoxW(owner,L"One or more shortcuts could not be removed.",L"Shortcut Warning",MB_OK|MB_ICONINFORMATION);
    }
    return ok;
}
static BOOL uwa_v017_gold_work(HWND owner){
    BOOL ok;
    uwa_progress_set(2,L"Starting Wizardry Gold installation...");
    ok=uwa_install_gold_reference(owner);
    if(!ok)return FALSE;
    return TRUE;
}
static BOOL uwa_v017_request_gold_work(HWND owner){
    /* Gold requires elevation even for a writable destination because WinG
     * must be installed into the Windows system directory (r3 behavior). */
    uwa_progress_set(15,L"Waiting for administrator permission to install WinG...");
    if(!uwa_v0187r3_runas(owner,8,FALSE,g_uwa_install_options,g_uwa_gold_base_root)){
        MessageBoxW(owner,L"Wizardry Gold installation was cancelled or failed. Check the elevated installer for details.",L"Wizardry Gold Installation",MB_OK|MB_ICONERROR);
        return FALSE;
    }
    uwa_after_install_selected(owner,8);return TRUE;
}
static BOOL uwa_v016_request_gold_install(HWND owner){
    uwa_set_gold_root(L"C:\\Games\\UWA");g_uwa_install_protected=FALSE;
    return uwa_v017_install_dialog(owner,8,g_uwa_gold_base_root,FALSE,uwa_v017_request_gold_work);
}
static BOOL uwa_v016_uninstall_gold(HWND owner){
    wchar_t selected[UWA_PATH_CAP];int probe;BOOL ok;
    if(!uwa_v0187r3_choose_uninstall_folder(owner,8,selected))return FALSE;
    uwa_set_gold_root(selected);
    probe=uwa_probe_install_write(uwa_path_exists_dir(g_uwa_gold_root)?g_uwa_gold_root:selected,FALSE);
    if(probe<0){MessageBoxW(owner,L"The folder could not be accessed.",L"Uninstall Error",MB_OK|MB_ICONERROR);return FALSE;}
    ok=(probe==1)?uwa_v0187r3_runas(owner,8,TRUE,0,selected):uwa_uninstall_gold_v015(owner);
    if(ok){
        BOOL desktop_ok=uwa_remove_desktop_shortcut(8),start_ok=uwa_remove_start_menu_shortcut(8);
        if(!desktop_ok||!start_ok)MessageBoxW(owner,L"One or more shortcuts could not be removed.",L"Shortcut Warning",MB_OK|MB_ICONINFORMATION);
    }
    return ok;
}
/* Called only from a UAC-elevated child process; never creates shortcuts in
 * the administrator account's user profile. */
static BOOL uwa_v0187r3_install_child(int game,int flags,const wchar_t *root){
    g_uwa_install_options=flags&15;
    /* Parent evaluated destination ACL before UAC. Elevated write checks
     * must not clear the request to mark the launcher requireAdministrator. */
    if(uwa_probe_install_write(root,TRUE)<0)return FALSE;
    g_uwa_install_protected=uwa_v0187r3_child_protected();
    if(game==8){uwa_set_gold_root(root);return uwa_v017_install_dialog((HWND)0,8,g_uwa_gold_base_root,TRUE,uwa_v017_gold_work);}
    uwa_set_game_root(root);
    if(!uwa_preflight_game_runtime_support((HWND)0,game))return FALSE;
    return uwa_v017_install_dialog((HWND)0,game,g_uwa_root,TRUE,uwa_v017_game_work);
}
static BOOL uwa_v0187r3_uninstall_child(int game,const wchar_t *root){
    if(game==8){uwa_set_gold_root(root);return uwa_uninstall_gold_v015((HWND)0);}
    uwa_set_game_root(root);return uwa_v0187r3_uninstall_game_core((HWND)0,game);
}

/* v1.0.4: the missing-disc notice is a standard Windows message box.
 * (The old custom dialog worked around clipping under the former -5
 * DPI context; the process now runs Per-Monitor V2, and MessageBoxW is
 * routed through the themed ComCtl32 v6 context.) */
static void uwa_show_missing_cd_dialog(void){
    MessageBoxW((HWND)0,
        L"The Ultimate Wizardry Archives CD-ROM was not detected.\r\n\r\n"
        L"Insert the original UWA disc, then run this installer again.",
        L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONERROR);
}

#endif
