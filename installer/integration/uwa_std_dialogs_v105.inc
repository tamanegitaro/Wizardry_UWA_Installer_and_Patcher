/* v1.0.5 (from v1.0.4): standard (visual-styles) look for the installer's own
 * dialogs, plus English/Japanese UI text selected at build time.
 *
 * The EXE carries a Common Controls v6 manifest as RT_MANIFEST id 2
 * (ISOLATIONAWARE_MANIFEST_RESOURCE_ID). The loader does not apply id 2 to
 * the process, so the original UWA main window created from the CD SETUP.EXE
 * template keeps its original look. Only code wrapped in
 * uwa_std_begin()/uwa_std_end() -- the install/uninstall dialogs and every
 * MessageBoxW -- runs with ComCtl32 v6 and therefore uses themed buttons,
 * check boxes, edit boxes and progress bars.
 *
 * If the context cannot be created (very old Windows, damaged resource) the
 * wrappers silently fall back to the previous classic appearance.
 */
#ifndef UWA_STD_DIALOGS_V105_INCLUDED
#define UWA_STD_DIALOGS_V105_INCLUDED 1

__declspec(dllimport) DWORD32 GetModuleFileNameW(HMODULE,LPWSTR,DWORD32);

typedef struct {
    DWORD32 cbSize,dwFlags;LPCWSTR lpSource;
    WORD wProcessorArchitecture,wLangId;
    LPCWSTR lpAssemblyDirectory,lpResourceName,lpApplicationName;
    HMODULE hModule;
} UWA_ACTCTXW;
typedef HANDLE (*UWA_CREATEACTCTXW)(const UWA_ACTCTXW*);
typedef BOOL (*UWA_ACTIVATEACTCTX)(HANDLE,ULONG_PTR*);
typedef BOOL (*UWA_DEACTIVATEACTCTX)(DWORD32,ULONG_PTR);

#define UWA_ACTCTX_FLAG_RESOURCE_NAME_VALID 0x008u
#define UWA_ACTCTX_FLAG_HMODULE_VALID 0x080u
#define UWA_STD_MANIFEST_ID 2

static HANDLE g_uwa_std_ctx=(HANDLE)0;
static BOOL g_uwa_std_ctx_tried=0;
static UWA_ACTIVATEACTCTX g_uwa_std_activate=(UWA_ACTIVATEACTCTX)0;
static UWA_DEACTIVATEACTCTX g_uwa_std_deactivate=(UWA_DEACTIVATEACTCTX)0;

static HANDLE uwa_std_ctx(void){
    HMODULE k;UWA_CREATEACTCTXW create;UWA_ACTCTXW c;wchar_t self[520];BYTE *b=(BYTE*)&c;ULONG_PTR i;HANDLE h;
    if(g_uwa_std_ctx_tried)return g_uwa_std_ctx;
    g_uwa_std_ctx_tried=1;
    k=GetModuleHandleW(L"KERNEL32.dll");if(!k)return (HANDLE)0;
    create=(UWA_CREATEACTCTXW)GetProcAddress(k,"CreateActCtxW");
    g_uwa_std_activate=(UWA_ACTIVATEACTCTX)GetProcAddress(k,"ActivateActCtx");
    g_uwa_std_deactivate=(UWA_DEACTIVATEACTCTX)GetProcAddress(k,"DeactivateActCtx");
    if(!create||!g_uwa_std_activate||!g_uwa_std_deactivate)return (HANDLE)0;
    if(!GetModuleFileNameW((HMODULE)0,self,520))return (HANDLE)0;
    for(i=0;i<sizeof(c);i++)b[i]=0;
    c.cbSize=(DWORD32)sizeof(c);
    c.dwFlags=UWA_ACTCTX_FLAG_RESOURCE_NAME_VALID|UWA_ACTCTX_FLAG_HMODULE_VALID;
    c.lpSource=self;
    c.lpResourceName=(LPCWSTR)(ULONG_PTR)UWA_STD_MANIFEST_ID;
    c.hModule=GetModuleHandleW((LPCWSTR)0);
    h=create(&c);
    if(h==(HANDLE)(LONG_PTR)-1)h=(HANDLE)0;
    g_uwa_std_ctx=h;
    return h;
}
/* Returns a cookie (0 = nothing activated). Always pair with uwa_std_end. */
static ULONG_PTR uwa_std_begin(void){
    ULONG_PTR cookie=0;HANDLE h=uwa_std_ctx();
    if(h&&g_uwa_std_activate&&!g_uwa_std_activate(h,&cookie))cookie=0;
    return cookie;
}
static void uwa_std_end(ULONG_PTR cookie){
    if(cookie&&g_uwa_std_deactivate)g_uwa_std_deactivate(0,cookie);
}

/* ---- UI language (v1.0.5) ------------------------------------------------
 * Two EXEs are built from this source; the language is fixed at build time:
 *   UWA_Installer_v1.0.6.exe     English  (default)
 *   UWA_Installer_v1.0.6_JP.exe  Japanese (-DUWA_LANG_JA)
 * The UAC-elevated child is the same EXE, so it shows the same language.
 * Only displayed text goes through uwa_tr(); file names, shortcut names and
 * command-line switches never do. */
#ifdef UWA_LANG_JA
#define UWA_JA_BUILD 1
#else
#define UWA_JA_BUILD 0
#endif
#include "uwa_lang_ja_v105.inc"
static const BOOL g_uwa_ja=UWA_JA_BUILD;
/* Dialog font and push-button width follow the language. */
#define UWA_DLG_FONT (g_uwa_ja?L"Yu Gothic UI":L"Segoe UI")
#define UWA_STD_BW ((short)(g_uwa_ja?64:50)) /* 64 fits the Japanese "Uninstall" */
static int uwa_tr_eq(const wchar_t *a,const wchar_t *b){
    int i=0;while(a[i]&&a[i]==b[i])i++;return a[i]==b[i];
}
static int uwa_tr_prefix(const wchar_t *s,const wchar_t *p){
    int i=0;while(p[i]){if(s[i]!=p[i])return 0;i++;}return i;
}
/* Exact match of a whole UI string; English text is returned unchanged. */
static LPCWSTR uwa_tr(LPCWSTR s){
    int i;if(!s||!g_uwa_ja)return s;
    for(i=0;i<UWA_JA_COUNT;i++)if(uwa_tr_eq(g_uwa_ja_table[i][0],s))return g_uwa_ja_table[i][1];
    return s;
}
/* Messages assembled at run time ("fixed sentence" + path, or path + suffix):
 * replace every known English fragment of 20+ characters (longest first,
 * the table is sorted by length) and keep everything else, such as paths. */
#define UWA_TR_MSG_CAP 2048
static LPCWSTR uwa_tr_msg(LPCWSTR s,wchar_t *buf){
    int i,k,n=0,len,best,best_len;LPCWSTR exact=uwa_tr(s);
    if(!s||!g_uwa_ja||exact!=s)return exact;
    for(i=0;s[i];){
        best=-1;best_len=0;
        for(k=0;k<UWA_JA_COUNT;k++){
            len=uwa_tr_prefix(s+i,g_uwa_ja_table[k][0]);
            if(len>=20&&len>best_len){best=k;best_len=len;}
        }
        if(best>=0){
            const wchar_t *t=g_uwa_ja_table[best][1];
            while(*t&&n<UWA_TR_MSG_CAP-1)buf[n++]=*t++;
            i+=best_len;
        }else{if(n<UWA_TR_MSG_CAP-1)buf[n++]=s[i];i++;}
    }
    buf[n]=0;return buf;
}

/* Every MessageBoxW in the installer (including those owned by the original
 * main window) is a standard Windows message box with themed buttons. */
static int uwa_std_message_box(HWND owner,LPCWSTR text,LPCWSTR caption,UINT type){
    ULONG_PTR cookie;int r;
    wchar_t tbuf[UWA_TR_MSG_CAP],cbuf[UWA_TR_MSG_CAP];
    text=uwa_tr_msg(text,tbuf);caption=uwa_tr_msg(caption,cbuf);
    cookie=uwa_std_begin();
    r=MessageBoxW(owner,text,caption,type);
    uwa_std_end(cookie);
    return r;
}
#define MessageBoxW uwa_std_message_box

#endif
