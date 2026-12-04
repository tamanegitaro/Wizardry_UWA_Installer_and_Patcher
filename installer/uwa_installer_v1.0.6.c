/* UWA Installer v1.0.6 (v1.0.5 with new, original launcher icons; based on v1.0.4 / v0.18.7r13) Win64 no-CRT build.
 * English EXE by default; -DUWA_LANG_JA builds the Japanese EXE
 * (see integration/uwa_std_dialogs_v105.inc).
 * UI/resource behavior is based on the verified v0.7 prototype.
 * No UWA game data is embedded. Original SETUP.EXE resources are loaded from CD.
 */
#ifdef __cplusplus
extern "C" {
#endif
typedef unsigned short wchar_t;
typedef unsigned char BYTE; typedef unsigned short WORD; typedef unsigned int UINT;
typedef unsigned long DWORD32; typedef int BOOL; typedef long LONG32; typedef long long LONG_PTR;
typedef unsigned long long ULONG_PTR; typedef unsigned long long WPARAM; typedef long long LPARAM;
typedef long long LRESULT; typedef long long INT_PTR; typedef void *HANDLE; typedef HANDLE HINSTANCE;
typedef HANDLE HMODULE; typedef HANDLE HWND; typedef HANDLE HDC; typedef HANDLE HGDIOBJ; typedef HANDLE HBITMAP;
typedef HANDLE HICON; typedef HANDLE HRSRC; typedef HANDLE HGLOBAL; typedef const wchar_t *LPCWSTR; typedef wchar_t *LPWSTR;
typedef void *LPVOID; typedef const void *LPCVOID;
typedef struct { LONG32 left,top,right,bottom; } RECT; typedef struct { LONG32 x,y; } POINT;
typedef struct { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD32 time; POINT pt; DWORD32 lPrivate; } MSG;
typedef struct { HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore; BOOL fIncUpdate; BYTE rgbReserved[32]; } PAINTSTRUCT;
typedef struct { LONG32 bmType,bmWidth,bmHeight,bmWidthBytes; WORD bmPlanes,bmBitsPixel; LPVOID bmBits; } BITMAP;
typedef struct { UINT CtlType,CtlID,itemID,itemAction,itemState; HWND hwndItem; HDC hDC; RECT rcItem; ULONG_PTR itemData; } DRAWITEMSTRUCT;
typedef INT_PTR (*DLGPROC)(HWND,UINT,WPARAM,LPARAM); typedef BOOL (*WNDENUMPROC)(HWND,LPARAM);
typedef BOOL (*UWA_ENUM_RES_NAME_PROC)(HMODULE,LPCWSTR,LPWSTR,LONG_PTR);
typedef void (*FARPROC)(void);

/* KERNEL32 */
__declspec(dllimport) DWORD32 GetLogicalDrives(void); __declspec(dllimport) UINT GetDriveTypeW(LPCWSTR);
__declspec(dllimport) DWORD32 GetFileAttributesW(LPCWSTR); __declspec(dllimport) BOOL GetVolumeInformationW(LPCWSTR,LPWSTR,DWORD32,DWORD32*,DWORD32*,DWORD32*,LPWSTR,DWORD32);
__declspec(dllimport) HMODULE LoadLibraryExW(LPCWSTR,HANDLE,DWORD32); __declspec(dllimport) BOOL FreeLibrary(HMODULE);
__declspec(dllimport) HRSRC FindResourceExW(HMODULE,LPCWSTR,LPCWSTR,WORD); __declspec(dllimport) HRSRC FindResourceW(HMODULE,LPCWSTR,LPCWSTR);
__declspec(dllimport) HGLOBAL LoadResource(HMODULE,HRSRC); __declspec(dllimport) LPVOID LockResource(HGLOBAL); __declspec(dllimport) DWORD32 SizeofResource(HMODULE,HRSRC);
__declspec(dllimport) HMODULE GetModuleHandleW(LPCWSTR); __declspec(dllimport) FARPROC GetProcAddress(HMODULE,const char*); __declspec(dllimport) void ExitProcess(UINT);
__declspec(dllimport) BOOL CreateDirectoryW(LPCWSTR,LPVOID); __declspec(dllimport) BOOL CopyFileW(LPCWSTR,LPCWSTR,BOOL);
__declspec(dllimport) BOOL SetFileAttributesW(LPCWSTR,DWORD32); __declspec(dllimport) BOOL DeleteFileW(LPCWSTR); __declspec(dllimport) BOOL RemoveDirectoryW(LPCWSTR);
__declspec(dllimport) HANDLE CreateFileW(LPCWSTR,DWORD32,DWORD32,LPVOID,DWORD32,DWORD32,HANDLE); __declspec(dllimport) BOOL ReadFile(HANDLE,LPVOID,DWORD32,DWORD32*,LPVOID);
__declspec(dllimport) BOOL WriteFile(HANDLE,LPCVOID,DWORD32,DWORD32*,LPVOID); __declspec(dllimport) DWORD32 GetFileSize(HANDLE,DWORD32*);
__declspec(dllimport) DWORD32 SetFilePointer(HANDLE,LONG32,LONG32*,DWORD32); __declspec(dllimport) BOOL SetEndOfFile(HANDLE); __declspec(dllimport) BOOL FlushFileBuffers(HANDLE); __declspec(dllimport) BOOL CloseHandle(HANDLE);
/* USER32 */
__declspec(dllimport) int MessageBoxW(HWND,LPCWSTR,LPCWSTR,UINT); __declspec(dllimport) HWND CreateDialogIndirectParamW(HINSTANCE,LPCVOID,HWND,DLGPROC,LPARAM);
__declspec(dllimport) BOOL ShowWindow(HWND,int); __declspec(dllimport) BOOL GetMessageW(MSG*,HWND,UINT,UINT); __declspec(dllimport) BOOL TranslateMessage(const MSG*);
__declspec(dllimport) LRESULT DispatchMessageW(const MSG*); __declspec(dllimport) void PostQuitMessage(int); __declspec(dllimport) BOOL DestroyWindow(HWND);
__declspec(dllimport) BOOL EnumChildWindows(HWND,WNDENUMPROC,LPARAM); __declspec(dllimport) int GetWindowTextW(HWND,LPWSTR,int); __declspec(dllimport) BOOL SetWindowPos(HWND,HWND,int,int,int,int,UINT);
__declspec(dllimport) BOOL GetWindowRect(HWND,RECT*); __declspec(dllimport) int MapWindowPoints(HWND,HWND,POINT*,UINT); __declspec(dllimport) BOOL GetClientRect(HWND,RECT*);
__declspec(dllimport) HDC BeginPaint(HWND,PAINTSTRUCT*); __declspec(dllimport) BOOL EndPaint(HWND,const PAINTSTRUCT*); __declspec(dllimport) BOOL InvalidateRect(HWND,const RECT*,BOOL);
__declspec(dllimport) HANDLE LoadImageW(HINSTANCE,LPCWSTR,UINT,int,int,UINT); __declspec(dllimport) LONG_PTR GetWindowLongPtrW(HWND,int);
__declspec(dllimport) BOOL AdjustWindowRectEx(RECT*,DWORD32,BOOL,DWORD32); __declspec(dllimport) int GetSystemMetrics(int);
/* GDI32 */
__declspec(dllimport) HDC CreateCompatibleDC(HDC); __declspec(dllimport) HGDIOBJ SelectObject(HDC,HGDIOBJ); __declspec(dllimport) BOOL DeleteDC(HDC);
__declspec(dllimport) BOOL DeleteObject(HGDIOBJ); __declspec(dllimport) int GetObjectW(HGDIOBJ,int,LPVOID); __declspec(dllimport) BOOL BitBlt(HDC,int,int,int,int,HDC,int,int,DWORD32);
__declspec(dllimport) BOOL StretchBlt(HDC,int,int,int,int,HDC,int,int,int,int,DWORD32);
/* WINMM */ __declspec(dllimport) BOOL PlaySoundW(LPCWSTR,HMODULE,DWORD32);
#ifdef __cplusplus
}
#endif

/* v1.0.4+: themed standard look for installer-owned dialogs only;
 * English or Japanese UI text chosen at build time. */
#include "integration/uwa_std_dialogs_v105.inc"

/* Tiny no-CRT memory primitive. Clang may lower fixed-size structure/array
 * copies to memcpy even when the source does not call the CRT explicitly. */
__declspec(noinline) static void *uwa_memcpy_impl(void *dst,const void *src,ULONG_PTR n) {
    BYTE *d=(BYTE*)dst; const BYTE *s=(const BYTE*)src; ULONG_PTR i;
    for(i=0;i<n;i++) d[i]=s[i];
    return dst;
}
void *memcpy(void *dst,const void *src,ULONG_PTR n) { return uwa_memcpy_impl(dst,src,n); }

#define TRUE 1
#define FALSE 0
#define INVALID_FILE_ATTRIBUTES 0xffffffffu
#define FILE_ATTRIBUTE_DIRECTORY 0x10u
#define FILE_ATTRIBUTE_NORMAL 0x80u
#define DRIVE_CDROM 5u
#define LOAD_LIBRARY_AS_DATAFILE 2u
#define LOAD_LIBRARY_AS_IMAGE_RESOURCE 0x20u
#define IMAGE_BITMAP 0u
#define IMAGE_ICON 1u
#define RT_GROUP_ICON_ID 14
#define RT_ICON_ID 3
#define WM_SETICON 0x0080u
#define ICON_SMALL 0u
#define ICON_BIG 1u
#define WM_DPICHANGED 0x02e0u
#define UWA_WM_RELAYOUT 0x8049u
#define LR_CREATEDIBSECTION 0x2000u
#define SW_HIDE 0
#define SW_SHOWNORMAL 1
#define SW_SHOW 5
#define SWP_NOSIZE 1u
#define SWP_NOMOVE 2u
#define SWP_NOZORDER 4u
#define SWP_NOACTIVATE 0x10u
#define WM_DESTROY 2u
#define WM_PAINT 0x0fu
#define WM_CLOSE 0x10u
#define WM_ERASEBKGND 0x14u
#define WM_DRAWITEM 0x2bu
#define WM_COMMAND 0x111u
#define WM_INITDIALOG 0x110u
#define ODS_SELECTED 1u
#define BN_CLICKED 0u
#define MB_OK 0u
#define MB_ICONERROR 0x10u
#define MB_YESNO 4u
#define MB_ICONQUESTION 0x20u
#define MB_ICONINFORMATION 0x40u
#define IDYES 6
#define SRCCOPY 0x00cc0020u
#define SND_ASYNC 1u
#define SND_NODEFAULT 2u
#define SND_FILENAME 0x20000u
#define GWL_STYLE (-16)
#define GWL_EXSTYLE (-20)
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define RT_DIALOG_ID 5
#define MAIN_DIALOG_ID 102
#define BACKGROUND_BITMAP_ID 229
#define LANG_ENGLISH_US 1033
#define GENERIC_READ 0x80000000u
#define GENERIC_WRITE 0x40000000u
#define FILE_SHARE_READ 1u
#define OPEN_EXISTING 3u
#define CREATE_ALWAYS 2u
#define FILE_BEGIN 0u
#define INVALID_SET_FILE_POINTER 0xffffffffu
#define INVALID_HANDLE_VALUE ((HANDLE)(LONG_PTR)-1)
#define MAX_PATH 260
#define MAKEINTRESOURCEW(i) ((LPCWSTR)(ULONG_PTR)((WORD)(i)))
#define LOWORD(v) ((WORD)((ULONG_PTR)(v)&0xffffu))
#define HIWORD(v) ((WORD)(((ULONG_PTR)(v)>>16)&0xffffu))

typedef struct { DWORD32 dwLowDateTime,dwHighDateTime; } UWA_FILETIME;
typedef struct { DWORD32 dwFileAttributes; UWA_FILETIME ftCreationTime,ftLastAccessTime,ftLastWriteTime; DWORD32 nFileSizeHigh,nFileSizeLow,dwReserved0,dwReserved1; wchar_t cFileName[MAX_PATH]; wchar_t cAlternateFileName[14]; } WIN32_FIND_DATAW;
__declspec(dllimport) HANDLE FindFirstFileW(LPCWSTR,WIN32_FIND_DATAW*); __declspec(dllimport) BOOL FindNextFileW(HANDLE,WIN32_FIND_DATAW*); __declspec(dllimport) BOOL FindClose(HANDLE);

static HMODULE g_resource=(HMODULE)0; static HINSTANCE g_self=(HINSTANCE)0; static HBITMAP g_background=(HBITMAP)0; static HWND g_dialog=(HWND)0;
static HICON g_original_icon_large=(HICON)0, g_original_icon_small=(HICON)0;
static WORD g_original_group_icon_id=0;
static wchar_t g_original_group_icon_name[96]={0};
static int g_selected_game_page=-1;
static wchar_t g_disc_root[4]={0}; static wchar_t g_setup_path[32]={0}; static wchar_t g_startup_wav[32]={0}; static wchar_t g_click_wav[32]={0};

typedef struct { HWND hwnd; HBITMAP up,down; int width,height; wchar_t base[24]; } ButtonAsset;
static ButtonAsset g_buttons[64]; static int g_button_count=0;

static int wlen(const wchar_t*s){int n=0;if(!s)return 0;while(s[n])++n;return n;}
static void wcopy(wchar_t*d,int cap,const wchar_t*s){int i=0;if(cap<=0)return;if(s)while(i<cap-1&&s[i]){d[i]=s[i];++i;}d[i]=0;}
static void wappend_char(wchar_t*d,int cap,wchar_t c){int n=wlen(d);if(n<cap-1){d[n]=c;d[n+1]=0;}}
static void wappend(wchar_t*d,int cap,const wchar_t*s){int n=wlen(d),i=0;if(!s||cap<=0)return;while(n<cap-1&&s[i])d[n++]=s[i++];d[n]=0;}
static BOOL weq(const wchar_t*a,const wchar_t*b){int i=0;if(!a||!b)return FALSE;while(a[i]&&b[i]){if(a[i]!=b[i])return FALSE;++i;}return a[i]==b[i];}
static BOOL wstarts(const wchar_t*s,const wchar_t*p){int i=0;if(!s||!p)return FALSE;while(p[i]){if(s[i]!=p[i])return FALSE;++i;}return TRUE;}
static wchar_t upper_ascii(wchar_t c){return(c>=L'a'&&c<=L'z')?(wchar_t)(c-(L'a'-L'A')):c;}
static BOOL weq_i_ascii(const wchar_t*a,const wchar_t*b){int i=0;if(!a||!b)return FALSE;while(a[i]&&b[i]){if(upper_ascii(a[i])!=upper_ascii(b[i]))return FALSE;++i;}return a[i]==b[i];}
static void make_path(wchar_t*out,int cap,wchar_t drive,const wchar_t*tail){int i=0,j=0;if(cap<4)return;out[i++]=drive;out[i++]=L':';out[i++]=L'\\';while(tail&&tail[j]&&i<cap-1)out[i++]=tail[j++];out[i]=0;}
static BOOL exists_file(wchar_t drive,const wchar_t*tail){wchar_t p[64];DWORD32 a;make_path(p,64,drive,tail);a=GetFileAttributesW(p);return a!=INVALID_FILE_ATTRIBUTES&&!(a&FILE_ATTRIBUTE_DIRECTORY);}
static BOOL exists_dir(wchar_t drive,const wchar_t*tail){wchar_t p[64];DWORD32 a;make_path(p,64,drive,tail);a=GetFileAttributesW(p);return a!=INVALID_FILE_ATTRIBUTES&&(a&FILE_ATTRIBUTE_DIRECTORY);}
static BOOL is_uwa_disc(wchar_t drive){wchar_t root[4]={drive,L':',L'\\',0},label[64],fs[32];DWORD32 s=0,m=0,f=0;BOOL sig;if(GetDriveTypeW(root)!=DRIVE_CDROM)return FALSE;sig=exists_file(drive,L"SETUP.EXE")&&exists_dir(drive,L"WIZARD15")&&exists_dir(drive,L"BANE")&&exists_dir(drive,L"DSAVANT")&&exists_dir(drive,L"WIZGOLD");if(!sig)return FALSE;label[0]=0;fs[0]=0;if(GetVolumeInformationW(root,label,64,&s,&m,&f,fs,32))(void)weq_i_ascii(label,L"Wizardry");return TRUE;}
static BOOL find_uwa_disc(void){DWORD32 mask=GetLogicalDrives();int i;for(i=0;i<26;i++)if(mask&(1u<<i)){wchar_t d=(wchar_t)(L'A'+i);if(is_uwa_disc(d)){g_disc_root[0]=d;g_disc_root[1]=L':';g_disc_root[2]=L'\\';g_disc_root[3]=0;make_path(g_setup_path,32,d,L"SETUP.EXE");make_path(g_startup_wav,32,d,L"WA.WAV");make_path(g_click_wav,32,d,L"CIN.WAV");return TRUE;}}return FALSE;}
static void play_cd_wav(const wchar_t*p){if(p&&p[0]&&GetFileAttributesW(p)!=INVALID_FILE_ATTRIBUTES)PlaySoundW(p,(HMODULE)0,SND_FILENAME|SND_ASYNC|SND_NODEFAULT);}

typedef HINSTANCE (*PFN_SHELLEXECUTEW)(HWND,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,int);
static BOOL shell_execute_open(HWND owner,const wchar_t*file,const wchar_t*params,const wchar_t*workdir){HMODULE sh=LoadLibraryExW(L"SHELL32.dll",(HANDLE)0,0);FARPROC fp;HINSTANCE r;if(!sh)return FALSE;fp=GetProcAddress(sh,"ShellExecuteW");if(!fp){FreeLibrary(sh);return FALSE;}r=((PFN_SHELLEXECUTEW)fp)(owner,L"open",file,params,workdir,SW_SHOWNORMAL);FreeLibrary(sh);return ((INT_PTR)r)>32;}
static void show_demo_error(HWND o,const wchar_t*m){MessageBoxW(o,m,L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONERROR);}
static void launch_wizardry8_demo(HWND o){wchar_t player[260],movie[260],dir[260],params[560];wchar_t d=g_disc_root[0];make_path(player,260,d,L"DEMOS\\W8DEMO\\SMACKPLW.EXE");make_path(movie,260,d,L"DEMOS\\W8DEMO\\STDEMO.SMK");make_path(dir,260,d,L"DEMOS\\W8DEMO");if(GetFileAttributesW(player)==INVALID_FILE_ATTRIBUTES||GetFileAttributesW(movie)==INVALID_FILE_ATTRIBUTES){show_demo_error(o,L"The Wizardry 8 demo files could not be found on the UWA disc.");return;}params[0]=0;wappend(params,560,L"/I1 \"");wappend(params,560,movie);wappend(params,560,L"\"");if(!shell_execute_open(o,player,params,dir))show_demo_error(o,L"Windows could not start the Wizardry 8 demo player.");}
static void launch_baldurs_gate_demo(HWND o){wchar_t movie[260],dir[260];wchar_t d=g_disc_root[0];make_path(movie,260,d,L"DEMOS\\BGDEMO\\BG3_CD02.AVI");make_path(dir,260,d,L"DEMOS\\BGDEMO");if(GetFileAttributesW(movie)==INVALID_FILE_ATTRIBUTES){show_demo_error(o,L"The Baldur's Gate demo movie could not be found on the UWA disc.");return;}if(!shell_execute_open(o,movie,(LPCWSTR)0,dir))show_demo_error(o,L"Windows could not open the Baldur's Gate demo movie with the associated player.");}

__declspec(dllimport) LRESULT SendMessageW(HWND,UINT,WPARAM,LPARAM);
/* Per-monitor v2 is -4, not -5 (which means DPI-unaware GDI scaled).
 * Use the 96-DPI asset grid and scale it only at the boundary. */
static UINT uwa_window_dpi(HWND h){
    HMODULE u=GetModuleHandleW(L"USER32.dll");FARPROC fp;
    UINT dpi=96;
    if(!u)return dpi;
    fp=GetProcAddress(u,"GetDpiForWindow");
    if(fp&&h){dpi=((UINT(*)(HWND))fp)(h);if(dpi>=96&&dpi<=960)return dpi;}
    fp=GetProcAddress(u,"GetDpiForSystem");
    if(fp){dpi=((UINT(*)(void))fp)();if(dpi>=96&&dpi<=960)return dpi;}
    /* Vista / Windows 7: query the system font DPI via the display DC. */
    { HMODULE gd=GetModuleHandleW(L"GDI32.dll");
      FARPROC getdc=GetProcAddress(u,"GetDC"),releasedc=GetProcAddress(u,"ReleaseDC");
      FARPROC devcaps=gd?GetProcAddress(gd,"GetDeviceCaps"):(FARPROC)0;
      if(getdc&&releasedc&&devcaps){HDC dc=((HDC(*)(HWND))getdc)((HWND)0);
          if(dc){dpi=(UINT)((int(*)(HDC,int))devcaps)(dc,88); /* LOGPIXELSX */
              ((int(*)(HWND,HDC))releasedc)((HWND)0,dc);
              if(dpi>=96&&dpi<=960)return dpi;
          }
      }
    }
    return 96;
}
static int uwa_scale96(int pixels,UINT dpi){return (int)(((long long)pixels*(long long)dpi+48)/96);}
static BOOL uwa_adjust_window_for_dpi(RECT *rc,DWORD32 style,DWORD32 ex,UINT dpi){
    HMODULE u=GetModuleHandleW(L"USER32.dll");FARPROC fp=u?GetProcAddress(u,"AdjustWindowRectExForDpi"):(FARPROC)0;
    if(fp)return ((BOOL(*)(RECT*,DWORD32,BOOL,DWORD32,UINT))fp)(rc,style,FALSE,ex,dpi);
    return AdjustWindowRectEx(rc,style,FALSE,ex);
}
/* The authentic icon is extracted from the user's original CD SETUP.EXE;
 * it is not redistributed or embedded in our installer executable. */
static BOOL uwa_icon_group_enum(HMODULE module,LPCWSTR type,LPWSTR name,LONG_PTR data){
    (void)module;(void)type;(void)data;
    if((ULONG_PTR)name<=0xffffu){g_original_group_icon_id=(WORD)(ULONG_PTR)name;return FALSE;}
    if(name&&name[0]){wcopy(g_original_group_icon_name,96,name);return FALSE;}
    return TRUE;
}
static HICON uwa_load_original_icon(int width,int height){
    HRSRC group,icon;HGLOBAL h;LPVOID bytes;HMODULE user;FARPROC lookup,create;int id;DWORD32 n;
    LPCWSTR group_name;
    if(!g_resource||(!g_original_group_icon_id&&!g_original_group_icon_name[0]))return(HICON)0;
    group_name=g_original_group_icon_id?MAKEINTRESOURCEW(g_original_group_icon_id):g_original_group_icon_name;
    group=FindResourceW(g_resource,group_name,MAKEINTRESOURCEW(RT_GROUP_ICON_ID));
    if(!group)return(HICON)0;
    h=LoadResource(g_resource,group);bytes=h?LockResource(h):(LPVOID)0;
    if(!bytes)return(HICON)0;
    user=GetModuleHandleW(L"USER32.dll");
    lookup=user?GetProcAddress(user,"LookupIconIdFromDirectoryEx"):(FARPROC)0;
    create=user?GetProcAddress(user,"CreateIconFromResourceEx"):(FARPROC)0;
    if(!lookup||!create)return(HICON)0;
    id=((int(*)(const BYTE*,BOOL,int,int,UINT))lookup)((const BYTE*)bytes,TRUE,width,height,0);
    if(!id)return(HICON)0;
    icon=FindResourceW(g_resource,MAKEINTRESOURCEW(id),MAKEINTRESOURCEW(RT_ICON_ID));
    if(!icon)return(HICON)0;
    h=LoadResource(g_resource,icon);bytes=h?LockResource(h):(LPVOID)0;n=SizeofResource(g_resource,icon);
    if(!bytes||!n)return(HICON)0;
    return (HICON)((HANDLE(*)(BYTE*,DWORD32,BOOL,DWORD32,int,int,UINT))create)((BYTE*)bytes,n,TRUE,0x00030000u,width,height,0);
}
static void uwa_acquire_original_icons(void){
    UINT dpi=uwa_window_dpi((HWND)0);
    if(!g_resource)return;
    g_original_group_icon_id=0;g_original_group_icon_name[0]=0;
    {HMODULE k=GetModuleHandleW(L"KERNEL32.dll");FARPROC f=k?GetProcAddress(k,"EnumResourceNamesW"):(FARPROC)0;
     if(f)((BOOL(*)(HMODULE,LPCWSTR,UWA_ENUM_RES_NAME_PROC,LONG_PTR))f)(g_resource,MAKEINTRESOURCEW(RT_GROUP_ICON_ID),uwa_icon_group_enum,0);
    }
    if(g_original_group_icon_id||g_original_group_icon_name[0]){
        g_original_icon_large=uwa_load_original_icon(uwa_scale96(32,dpi),uwa_scale96(32,dpi));
        g_original_icon_small=uwa_load_original_icon(uwa_scale96(16,dpi),uwa_scale96(16,dpi));
    }
}
static void uwa_apply_original_icon(HWND hwnd){
    if(!hwnd)return;
    if(g_original_icon_large)SendMessageW(hwnd,WM_SETICON,ICON_BIG,(LPARAM)g_original_icon_large);
    if(g_original_icon_small)SendMessageW(hwnd,WM_SETICON,ICON_SMALL,(LPARAM)g_original_icon_small);
}

/* installation cores */
#include "integration/uwa_w67_v0187r10_no_crt.inc"
#include "integration/uwa_w15_gold_v0187r10_no_crt.inc"
#include "integration/uwa_runtime_v105.inc"
#include "integration/uwa_temp_work_v0187r13.inc"
#include "integration/uwa_gold_11b_v0187r13_temp.inc"
#include "integration/uwa_gold_install_v0187r11_no_crt.inc"
#include "integration/uwa_gold_wing32_v0187r13_temp.inc"
#include "integration/uwa_gold_launcher_v0187r8.inc"
#include "integration/uwa_ui_v105.inc"

static HBITMAP load_bitmap_name(const wchar_t*n){return(HBITMAP)LoadImageW((HINSTANCE)g_resource,n,IMAGE_BITMAP,0,0,LR_CREATEDIBSECTION);} static HBITMAP load_bitmap_id(int id){return(HBITMAP)LoadImageW((HINSTANCE)g_resource,MAKEINTRESOURCEW(id),IMAGE_BITMAP,0,0,LR_CREATEDIBSECTION);}
static BOOL bitmap_size(HBITMAP b,int*w,int*h){BITMAP x;int r;if(!b)return FALSE;r=GetObjectW((HGDIOBJ)b,(int)sizeof(BITMAP),&x);if(!r)return FALSE;*w=(int)x.bmWidth;*h=(int)x.bmHeight;return TRUE;}
static BOOL is_game_selector(const wchar_t*n){int l=wlen(n);return l>=5&&wstarts(n,L"WIZ")&&n[l-1]==L'B';}
static BOOL should_show_initial(const wchar_t*n){return weq(n,L"BEXIT")||weq(n,L"WIZDEMO")||weq(n,L"BGDEMO")||is_game_selector(n)||weq(n,L"INTROI")||weq(n,L"INTROU");}
static void make_state_name(wchar_t*out,int cap,const wchar_t*base,wchar_t suffix){wcopy(out,cap,base);wappend_char(out,cap,suffix);}
typedef struct{const wchar_t*name;int x,y;}OriginalControlPos;
static const OriginalControlPos g_original_positions[]={
{L"PHRASE1",131,491},{L"PHRASE2",137,522},{L"WIZDEMO",23,320},{L"BGDEMO",488,320},{L"INTROI",131,319},{L"INTROU",131,351},
{L"WIZ1M",137,112},{L"WIZ1T",131,319},{L"WIZ1U",132,351},{L"WIZ1B",18,112},{L"WIZ2B",18,153},{L"WIZ2M",137,112},{L"WIZ2T",131,319},{L"WIZ2U",131,351},
{L"WIZ3M",137,111},{L"WIZ3B",17,193},{L"WIZ3T",131,319},{L"WIZ3U",132,349},{L"WIZ4B",17,231},{L"WIZ4M",137,112},{L"WIZ4T",131,319},{L"WIZ4U",131,349},
{L"WIZ5B",479,111},{L"WIZ5M",137,111},{L"WIZ5T",131,319},{L"WIZ5U",131,349},{L"WIZ6B",479,151},{L"WIZ6M",137,111},{L"WIZ6T",131,319},{L"WIZ6U",131,349},
{L"WIZ7B",479,192},{L"WIZ7M",138,111},{L"WIZ7TT",131,319},{L"WIZ7U",131,349},{L"WIZGB",479,231},{L"WIZGM",138,111},{L"WIZGT",131,320},{L"WIZGU",134,351},{L"BEXIT",359,353}};
static BOOL original_pixel_position(const wchar_t*n,int*x,int*y){int i;for(i=0;i<(int)(sizeof(g_original_positions)/sizeof(g_original_positions[0]));i++)if(weq(n,g_original_positions[i].name)){if(x)*x=g_original_positions[i].x;if(y)*y=g_original_positions[i].y;return TRUE;}return FALSE;}
static void uwa_reset_button_images(void){
    int i;for(i=0;i<g_button_count;i++){
        if(g_buttons[i].up)DeleteObject((HGDIOBJ)g_buttons[i].up);
        if(g_buttons[i].down)DeleteObject((HGDIOBJ)g_buttons[i].down);
        g_buttons[i].up=(HBITMAP)0;g_buttons[i].down=(HBITMAP)0;
    }
    g_button_count=0;
}
static BOOL enum_child(HWND child,LPARAM unused){UINT dpi=uwa_window_dpi(g_dialog);wchar_t name[32],upn[32],downn[32];HBITMAP up,down;int w=0,h=0,x=0,y=0;BOOL hp;(void)unused;name[0]=0;GetWindowTextW(child,name,32);hp=original_pixel_position(name,&x,&y);if(hp)SetWindowPos(child,(HWND)0,uwa_scale96(x,dpi),uwa_scale96(y,dpi),0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);if(!should_show_initial(name))ShowWindow(child,SW_HIDE);make_state_name(upn,32,name,L'U');make_state_name(downn,32,name,L'D');up=load_bitmap_name(upn);down=load_bitmap_name(downn);if(weq(name,L"WIZ7TT")){if(up)DeleteObject((HGDIOBJ)up);if(down)DeleteObject((HGDIOBJ)down);up=load_bitmap_name(L"WIZ7TTU");down=load_bitmap_name(L"WIZ7TD");}if(up&&g_button_count<64){ButtonAsset*b=&g_buttons[g_button_count++];b->hwnd=child;b->up=up;b->down=down;wcopy(b->base,24,name);if(bitmap_size(up,&w,&h)){b->width=w;b->height=h;SetWindowPos(child,(HWND)0,0,0,uwa_scale96(w,dpi),uwa_scale96(h,dpi),SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);}else{b->width=0;b->height=0;}}else{if(up)DeleteObject((HGDIOBJ)up);if(down)DeleteObject((HGDIOBJ)down);}return TRUE;}
static ButtonAsset*find_button(HWND h){int i;for(i=0;i<g_button_count;i++)if(g_buttons[i].hwnd==h)return&g_buttons[i];return(ButtonAsset*)0;} static ButtonAsset*find_button_name(const wchar_t*n){int i;for(i=0;i<g_button_count;i++)if(weq(g_buttons[i].base,n))return&g_buttons[i];return(ButtonAsset*)0;}
static void show_named(const wchar_t*n,BOOL show){ButtonAsset*b=find_button_name(n);if(b&&b->hwnd)ShowWindow(b->hwnd,show?SW_SHOW:SW_HIDE);}
static const wchar_t*g_page_controls[8][3]={{L"WIZ1M",L"WIZ1T",L"WIZ1U"},{L"WIZ2M",L"WIZ2T",L"WIZ2U"},{L"WIZ3M",L"WIZ3T",L"WIZ3U"},{L"WIZ4M",L"WIZ4T",L"WIZ4U"},{L"WIZ5M",L"WIZ5T",L"WIZ5U"},{L"WIZ6M",L"WIZ6T",L"WIZ6U"},{L"WIZ7M",L"WIZ7TT",L"WIZ7U"},{L"WIZGM",L"WIZGT",L"WIZGU"}};
static void select_game_page(int sel){int g,k;g_selected_game_page=sel;show_named(L"INTROI",FALSE);show_named(L"INTROU",FALSE);for(g=0;g<8;g++)for(k=0;k<3;k++)show_named(g_page_controls[g][k],g==sel);InvalidateRect(g_dialog,(RECT*)0,TRUE);}
static BOOL original_handler_plays_cin(UINT id){switch(id){case 1041:case 1042:case 1051:case 1052:case 1057:case 1060:case 1064:case 1069:case 1073:case 1077:case 1049:case 1054:case 1058:case 1062:case 1066:case 1071:case 1075:return TRUE;}return FALSE;}
static BOOL is_original_click_handler(UINT id){switch(id){case 1041:case 1042:case 1044:case 1045:case 1049:case 1050:case 1051:case 1052:case 1054:case 1055:case 1057:case 1058:case 1059:case 1060:case 1062:case 1063:case 1064:case 1066:case 1067:case 1069:case 1071:case 1072:case 1073:case 1075:case 1076:case 1077:case 1079:case 1080:case 1081:return TRUE;}return FALSE;}
static void paint_bitmap(HDC dst,HBITMAP bmp,int x,int y,int dw,int dh){BITMAP bm;HDC mem;HGDIOBJ old;if(!bmp||!GetObjectW((HGDIOBJ)bmp,(int)sizeof(BITMAP),&bm))return;mem=CreateCompatibleDC(dst);if(!mem)return;old=SelectObject(mem,(HGDIOBJ)bmp);if(dw==(int)bm.bmWidth&&dh==(int)bm.bmHeight)BitBlt(dst,x,y,dw,dh,mem,0,0,SRCCOPY);else StretchBlt(dst,x,y,dw,dh,mem,0,0,(int)bm.bmWidth,(int)bm.bmHeight,SRCCOPY);SelectObject(mem,old);DeleteDC(mem);}
static void size_and_center_dialog(HWND hwnd){
    RECT r;UINT dpi=uwa_window_dpi(hwnd);
    DWORD32 style=(DWORD32)GetWindowLongPtrW(hwnd,GWL_STYLE),ex=(DWORD32)GetWindowLongPtrW(hwnd,GWL_EXSTYLE);
    int sw,sh,ww,wh,x,y;
    r.left=0;r.top=0;r.right=uwa_scale96(600,dpi);r.bottom=uwa_scale96(400,dpi);
    if(uwa_adjust_window_for_dpi(&r,style,ex,dpi)){
        ww=(int)(r.right-r.left);wh=(int)(r.bottom-r.top);
        sw=GetSystemMetrics(SM_CXSCREEN);sh=GetSystemMetrics(SM_CYSCREEN);
        x=(sw-ww)/2;y=(sh-wh)/2;if(x<0)x=0;if(y<0)y=0;
        SetWindowPos(hwnd,(HWND)0,x,y,ww,wh,SWP_NOZORDER|SWP_NOACTIVATE);
    }
}

static INT_PTR dialog_proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    if(msg==WM_INITDIALOG){g_dialog=hwnd;SetWindowTextW(hwnd,uwa_tr(L"The Ultimate Wizardry Archives Installer v1.0.6"));size_and_center_dialog(hwnd);uwa_apply_original_icon(hwnd);g_background=load_bitmap_id(BACKGROUND_BITMAP_ID);EnumChildWindows(hwnd,enum_child,0);InvalidateRect(hwnd,(RECT*)0,TRUE);return TRUE;}
    if(msg==WM_DPICHANGED){
        /* PMv2 dialog manager scales fonts and controls; resynchronize the
         * original bitmap button pixel grid immediately afterward. */
        HMODULE u=GetModuleHandleW(L"USER32.dll");FARPROC f=u?GetProcAddress(u,"PostMessageW"):(FARPROC)0;
        if(f)((BOOL(*)(HWND,UINT,WPARAM,LPARAM))f)(hwnd,UWA_WM_RELAYOUT,0,0);
        return FALSE;
    }
    if(msg==UWA_WM_RELAYOUT){
        size_and_center_dialog(hwnd);uwa_reset_button_images();
        EnumChildWindows(hwnd,enum_child,0);
        if(g_selected_game_page>=0)select_game_page(g_selected_game_page);
        InvalidateRect(hwnd,(RECT*)0,TRUE);return TRUE;
    }
    if(msg==WM_ERASEBKGND)return TRUE;
    if(msg==WM_PAINT){PAINTSTRUCT ps;RECT cr;HDC dc=BeginPaint(hwnd,&ps);if(dc){GetClientRect(hwnd,&cr);paint_bitmap(dc,g_background,0,0,(int)(cr.right-cr.left),(int)(cr.bottom-cr.top));EndPaint(hwnd,&ps);}return TRUE;}
    if(msg==WM_DRAWITEM){DRAWITEMSTRUCT*di=(DRAWITEMSTRUCT*)lp;ButtonAsset*b=find_button(di?di->hwndItem:(HWND)0);if(b&&di){HBITMAP use=((di->itemState&ODS_SELECTED)&&b->down)?b->down:b->up;int w=(int)(di->rcItem.right-di->rcItem.left),h=(int)(di->rcItem.bottom-di->rcItem.top);paint_bitmap(di->hDC,use,di->rcItem.left,di->rcItem.top,w,h);return TRUE;}}
    if(msg==WM_COMMAND&&HIWORD(wp)==BN_CLICKED){UINT id=(UINT)LOWORD(wp);if(original_handler_plays_cin(id))play_cd_wav(g_click_wav);switch(id){
      case 1041:launch_wizardry8_demo(hwnd);return TRUE;case 1042:launch_baldurs_gate_demo(hwnd);return TRUE;
      case 1051:select_game_page(0);return TRUE;case 1052:select_game_page(1);return TRUE;case 1057:select_game_page(2);return TRUE;case 1060:select_game_page(3);return TRUE;case 1064:select_game_page(4);return TRUE;case 1069:select_game_page(5);return TRUE;case 1073:select_game_page(6);return TRUE;case 1077:select_game_page(7);return TRUE;
      case 1049:uwa_v016_install_game(hwnd,1);return TRUE;case 1050:uwa_v016_uninstall_game(hwnd,1);return TRUE;
      case 1054:uwa_v016_install_game(hwnd,2);return TRUE;case 1055:uwa_v016_uninstall_game(hwnd,2);return TRUE;
      case 1058:uwa_v016_install_game(hwnd,3);return TRUE;case 1059:uwa_v016_uninstall_game(hwnd,3);return TRUE;
      case 1062:uwa_v016_install_game(hwnd,4);return TRUE;case 1063:uwa_v016_uninstall_game(hwnd,4);return TRUE;
      case 1066:uwa_v016_install_game(hwnd,5);return TRUE;case 1067:uwa_v016_uninstall_game(hwnd,5);return TRUE;
      case 1071:uwa_v016_install_game(hwnd,6);return TRUE;case 1072:uwa_v016_uninstall_game(hwnd,6);return TRUE;
      case 1075:uwa_v016_install_game(hwnd,7);return TRUE;case 1076:uwa_v016_uninstall_game(hwnd,7);return TRUE;
      case 1079:uwa_v016_request_gold_install(hwnd);return TRUE;
      case 1080:uwa_v016_uninstall_gold(hwnd);return TRUE;
      case 1081:DestroyWindow(hwnd);return TRUE;
    }if(is_original_click_handler(id))return TRUE;}
    if(msg==WM_CLOSE){DestroyWindow(hwnd);return TRUE;}if(msg==WM_DESTROY){PostQuitMessage(0);return TRUE;}return FALSE;
}
static void initialize_dpi_compat(void){
    typedef BOOL(*PFN1)(HANDLE);typedef BOOL(*PFN2)(void);
    HMODULE u=GetModuleHandleW(L"USER32.dll");FARPROC fp;
    if(!u)return;
    fp=GetProcAddress(u,"SetProcessDpiAwarenessContext");
    if(fp&&((PFN1)fp)((HANDLE)(LONG_PTR)-4))return; /* Per-monitor V2 */
    fp=GetProcAddress(u,"SetProcessDPIAware");
    if(fp)((PFN2)fp)(); /* Vista/7/8 fallback: system DPI-aware */
}
static void cleanup(void){uwa_reset_button_images();if(g_background)DeleteObject((HGDIOBJ)g_background);if(g_resource)FreeLibrary(g_resource);
    { HMODULE u=GetModuleHandleW(L"USER32.dll");FARPROC f=u?GetProcAddress(u,"DestroyIcon"):(FARPROC)0;
      if(f){if(g_original_icon_small)((BOOL(*)(HICON))f)(g_original_icon_small);
            if(g_original_icon_large)((BOOL(*)(HICON))f)(g_original_icon_large);} }
}
void wWinMainCRTStartup(void){
    HRSRC hrs;HGLOBAL hg;LPVOID tpl;HWND dlg;MSG m;BOOL gm;
    (void)uwa_uninstall_gold;(void)uwa_uninstall_gold_v015;
    (void)uwa_install_gold_reference;(void)uwa_gold_update_to_11b;(void)uwa_prepare_gold_files;(void)uwa_write_bytes_new_or_replace;
    g_self=(HINSTANCE)GetModuleHandleW((LPCWSTR)0);initialize_dpi_compat();
    {
        BOOL uninstall_child=FALSE;wchar_t child_root[UWA_PATH_CAP];int child_game;
        child_game=uwa_v0187r3_parse_child(&uninstall_child,child_root);
        if(child_game<0){MessageBoxW((HWND)0,L"Invalid elevated installation command line.",L"Installer Error",MB_OK|MB_ICONERROR);ExitProcess(8);}
        if(child_game){
            if(!find_uwa_disc()){uwa_show_missing_cd_dialog();ExitProcess(2);}
            g_resource=LoadLibraryExW(g_setup_path,(HANDLE)0,LOAD_LIBRARY_AS_DATAFILE|LOAD_LIBRARY_AS_IMAGE_RESOURCE);
            if(g_resource)uwa_acquire_original_icons();
            ExitProcess((uninstall_child?uwa_v0187r3_uninstall_child(child_game,child_root):
                uwa_v0187r3_install_child(child_game,uwa_v017_parse_gold_child_flags(),child_root))?0u:7u);
        }
    }
    if(!find_uwa_disc()){
        uwa_show_missing_cd_dialog();ExitProcess(2);
    }
    g_resource=LoadLibraryExW(g_setup_path,(HANDLE)0,LOAD_LIBRARY_AS_DATAFILE|LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if(!g_resource){MessageBoxW((HWND)0,L"SETUP.EXE was found on the disc, but its resources could not be loaded.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONERROR);ExitProcess(3);}
    uwa_acquire_original_icons();
    hrs=FindResourceExW(g_resource,MAKEINTRESOURCEW(RT_DIALOG_ID),MAKEINTRESOURCEW(MAIN_DIALOG_ID),LANG_ENGLISH_US);if(!hrs)hrs=FindResourceW(g_resource,MAKEINTRESOURCEW(MAIN_DIALOG_ID),MAKEINTRESOURCEW(RT_DIALOG_ID));
    if(!hrs||SizeofResource(g_resource,hrs)==0){MessageBoxW((HWND)0,L"The expected installer dialog resource (ID 102) was not found in SETUP.EXE.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONERROR);cleanup();ExitProcess(4);}
    hg=LoadResource(g_resource,hrs);tpl=hg?LockResource(hg):(LPVOID)0;if(!tpl){cleanup();ExitProcess(5);}
    play_cd_wav(g_startup_wav);dlg=CreateDialogIndirectParamW(g_self,tpl,(HWND)0,dialog_proc,0);
    if(!dlg){MessageBoxW((HWND)0,L"The original installer dialog template could not be created on this system.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONERROR);cleanup();ExitProcess(6);}
    ShowWindow(dlg,SW_SHOW);for(;;){gm=GetMessageW(&m,(HWND)0,0,0);if(gm<=0)break;TranslateMessage(&m);DispatchMessageW(&m);}cleanup();ExitProcess(0);
}

