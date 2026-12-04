/* UWA Patch Manager 1.0.4 - Bug Fix / Display tabs; English and Japanese UI
   builds (UWA_Patch_Manager_v1.0.4.exe / _JP.exe). History: CHANGELOG.md in the repository root. */
#ifdef __cplusplus
extern "C" {
#endif
typedef unsigned short wchar_t;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned int UINT, DWORD32;
typedef int BOOL, LONG32;
typedef unsigned long long ULONG_PTR,WPARAM,SIZE_T;
typedef long long LONG_PTR,LPARAM,LRESULT,INT_PTR;
typedef void *HANDLE,*HWND,*HINSTANCE,*HMODULE,*HFONT,*HBRUSH,*HMENU,*HICON,*HGDIOBJ,*HDC,*LPVOID;
typedef const void *LPCVOID;
typedef const wchar_t *LPCWSTR;
typedef wchar_t *LPWSTR;
typedef struct { LONG32 left,top,right,bottom; } RECT;
typedef struct { LONG32 x,y; } POINT;
typedef struct { HWND hwnd;UINT message;WPARAM wParam;LPARAM lParam;DWORD32 time;POINT pt;DWORD32 lPrivate;} MSG;
typedef LRESULT (*WNDPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct {UINT style; WNDPROC lpfnWndProc;int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HICON hIcon;HANDLE hCursor;HBRUSH hbrBackground;LPCWSTR lpszMenuName;LPCWSTR lpszClassName;} WNDCLASSW;
typedef struct {UINT cbSize;UINT fMask;int nMin,nMax;UINT nPage;int nPos,nTrackPos;} SCROLLINFO;
typedef struct {HWND hwndOwner;HANDLE pidlRoot;LPWSTR pszDisplayName;LPCWSTR lpszTitle;UINT ulFlags;LPVOID lpfn;LPARAM lParam;int iImage;} BROWSEINFOW;
typedef void(*FARPROC)(void);
/* Import-only Win32 declarations; avoids a SDK and bundled C runtime. */
__declspec(dllimport) HANDLE GetProcessHeap(void);
__declspec(dllimport) void* HeapAlloc(HANDLE,DWORD32,SIZE_T);
__declspec(dllimport) BOOL HeapFree(HANDLE,DWORD32,void*);
__declspec(dllimport) HANDLE CreateFileW(LPCWSTR,DWORD32,DWORD32,LPVOID,DWORD32,DWORD32,HANDLE);
__declspec(dllimport) BOOL ReadFile(HANDLE,LPVOID,DWORD32,DWORD32*,LPVOID);
__declspec(dllimport) BOOL WriteFile(HANDLE,LPCVOID,DWORD32,DWORD32*,LPVOID);
__declspec(dllimport) DWORD32 GetFileSize(HANDLE,DWORD32*);
__declspec(dllimport) BOOL CloseHandle(HANDLE);
__declspec(dllimport) BOOL FlushFileBuffers(HANDLE);
__declspec(dllimport) BOOL CopyFileW(LPCWSTR,LPCWSTR,BOOL);
__declspec(dllimport) BOOL CreateDirectoryW(LPCWSTR,LPVOID);
__declspec(dllimport) DWORD32 GetFileAttributesW(LPCWSTR);
__declspec(dllimport) BOOL DeleteFileW(LPCWSTR);
__declspec(dllimport) BOOL RemoveDirectoryW(LPCWSTR);
typedef struct {DWORD32 dwFileAttributes;DWORD32 ftCreation[2],ftLastAccess[2],ftLastWrite[2];DWORD32 nFileSizeHigh,nFileSizeLow,dwReserved0,dwReserved1;wchar_t cFileName[260];wchar_t cAlternateFileName[14];} WIN32_FIND_DATAW;
__declspec(dllimport) HANDLE FindFirstFileW(LPCWSTR,WIN32_FIND_DATAW*);
__declspec(dllimport) BOOL FindNextFileW(HANDLE,WIN32_FIND_DATAW*);
__declspec(dllimport) BOOL FindClose(HANDLE);
__declspec(dllimport) BOOL MoveFileExW(LPCWSTR,LPCWSTR,DWORD32);
__declspec(dllimport) UINT GetTempFileNameW(LPCWSTR,LPCWSTR,UINT,LPWSTR);
__declspec(dllimport) DWORD32 GetModuleFileNameW(HMODULE,LPWSTR,DWORD32);
__declspec(dllimport) HMODULE GetModuleHandleW(LPCWSTR);
__declspec(dllimport) FARPROC GetProcAddress(HMODULE,const char*);
__declspec(dllimport) void ExitProcess(UINT);
__declspec(dllimport) DWORD32 GetLastError(void);
__declspec(dllimport) void* SHBrowseForFolderW(BROWSEINFOW*);
__declspec(dllimport) BOOL SHGetPathFromIDListW(LPCVOID,LPWSTR);
__declspec(dllimport) void CoTaskMemFree(LPVOID);
__declspec(dllimport) LONG32 CoInitializeEx(LPVOID,DWORD32);
__declspec(dllimport) void CoUninitialize(void);
__declspec(dllimport) HWND CreateWindowExW(DWORD32,LPCWSTR,LPCWSTR,DWORD32,int,int,int,int,HWND,HMENU,HINSTANCE,LPVOID);
__declspec(dllimport) HBRUSH GetSysColorBrush(int);
__declspec(dllimport) DWORD32 GetSysColor(int);
__declspec(dllimport) WORD RegisterClassW(const WNDCLASSW*);
__declspec(dllimport) LRESULT DefWindowProcW(HWND,UINT,WPARAM,LPARAM);
__declspec(dllimport) BOOL ShowWindow(HWND,int);
__declspec(dllimport) BOOL UpdateWindow(HWND);
__declspec(dllimport) BOOL GetMessageW(MSG*,HWND,UINT,UINT);
__declspec(dllimport) BOOL TranslateMessage(const MSG*);
__declspec(dllimport) LRESULT DispatchMessageW(const MSG*);
__declspec(dllimport) void PostQuitMessage(int);
__declspec(dllimport) BOOL DestroyWindow(HWND);
__declspec(dllimport) BOOL MoveWindow(HWND,int,int,int,int,BOOL);
__declspec(dllimport) BOOL EnableWindow(HWND,BOOL);
__declspec(dllimport) BOOL SetWindowTextW(HWND,LPCWSTR);
__declspec(dllimport) int GetWindowTextW(HWND,LPWSTR,int);
__declspec(dllimport) LRESULT SendMessageW(HWND,UINT,WPARAM,LPARAM);
__declspec(dllimport) BOOL GetClientRect(HWND,RECT*);
__declspec(dllimport) int SetScrollInfo(HWND,int,const SCROLLINFO*,BOOL);
__declspec(dllimport) BOOL GetScrollInfo(HWND,int,SCROLLINFO*);
__declspec(dllimport) BOOL InvalidateRect(HWND,const RECT*,BOOL);
__declspec(dllimport) BOOL RedrawWindow(HWND,const RECT*,HANDLE,UINT);
__declspec(dllimport) int MessageBoxW(HWND,LPCWSTR,LPCWSTR,UINT);
__declspec(dllimport) BOOL SetForegroundWindow(HWND);
__declspec(dllimport) HGDIOBJ GetStockObject(int);
__declspec(dllimport) HFONT CreateFontW(int,int,int,int,int,DWORD32,DWORD32,DWORD32,DWORD32,DWORD32,DWORD32,DWORD32,DWORD32,LPCWSTR);
__declspec(dllimport) BOOL DeleteObject(HGDIOBJ);
__declspec(dllimport) DWORD32 SetBkColor(HDC,DWORD32);
__declspec(dllimport) DWORD32 SetTextColor(HDC,DWORD32);
__declspec(dllimport) BOOL EnumChildWindows(HWND,BOOL(*)(HWND,LPARAM),LPARAM);
__declspec(dllimport) HANDLE LoadCursorW(HINSTANCE,LPCWSTR);
__declspec(dllimport) HICON LoadIconW(HINSTANCE,LPCWSTR);
__declspec(dllimport) BOOL SetWindowPos(HWND,HWND,int,int,int,int,UINT);
__declspec(dllimport) HWND GetFocus(void);
__declspec(dllimport) BOOL IsChild(HWND,HWND);
__declspec(dllimport) BOOL ScreenToClient(HWND,POINT*);
__declspec(dllimport) BOOL ClientToScreen(HWND,POINT*);
typedef struct {DWORD32 dwSize,dwICC;} INITCOMMONCONTROLSEX;
__declspec(dllimport) BOOL InitCommonControlsEx(const INITCOMMONCONTROLSEX*);
#ifdef __cplusplus
}
#endif

#define TRUE 1
#define FALSE 0
/* User-visible text: TR(L"English",L"Japanese"). The English build is the default; the Japanese
   build (UWA_Patch_Manager_v1.0.4_JP.exe) is compiled with -DUPM_JP. */
#ifdef UPM_JP
#define TR(en,ja) ja
#else
#define TR(en,ja) en
#endif
#define NULLP ((void*)0)
#define INVALID_HANDLE_VALUE ((HANDLE)(LONG_PTR)-1)
#define FA_INVALID 0xffffffffu
#define FA_DIRECTORY 0x10u
#define FILE_READ 0x80000000u
#define FILE_WRITE 0x40000000u
#define FILE_SHARE_READ 1u
#define OPEN_EXISTING 3u
#define CREATE_ALWAYS 2u
#define FILE_NORMAL 0x80u
#define MOVEFILE_REPLACE_EXISTING 1u
#define MOVEFILE_WRITE_THROUGH 8u
#define WS_OVERLAPPEDWINDOW 0x00cf0000u
#define WS_CHILD 0x40000000u
#define WS_VISIBLE 0x10000000u
#define WS_VSCROLL 0x00200000u
#define WS_CLIPCHILDREN 0x02000000u
#define WS_TABSTOP 0x00010000u
#define WS_BORDER 0x00800000u
#define WS_EX_CLIENTEDGE 0x00000200u
#define ES_AUTOHSCROLL 0x80u
#define BS_PUSHBUTTON 0u
#define CBS_DROPDOWNLIST 3u
#define CBS_HASSTRINGS 0x200u
#define SS_LEFT 0u
#define SS_NOPREFIX 0x80u
#define SS_ETCHEDHORZ 0x10u  /* Native etched horizontal separator */
#define WM_CREATE 0x0001u
#define WM_DESTROY 0x0002u
#define WM_SIZE 0x0005u
#define WM_CLOSE 0x0010u
#define WM_COMMAND 0x0111u
#define WM_CTLCOLORSTATIC 0x0138u
#define WM_VSCROLL 0x0115u
#define WM_MOUSEWHEEL 0x020au
#define WM_DPICHANGED 0x02e0u
#define WM_GETMINMAXINFO 0x0024u
#define WM_SETFOCUS 7u
#define WM_KEYDOWN 0x0100u
#define WM_SETFONT 0x0030u
#define CB_ADDSTRING 0x0143u
#define CB_SETCURSEL 0x014eu
#define CB_GETCURSEL 0x0147u
#define CBN_SELCHANGE 1u
#define BN_CLICKED 0u
#define EN_KILLFOCUS 0x0200u
#define SB_VERT 1
#define SB_LINEUP 0
#define SB_LINEDOWN 1
#define SB_PAGEUP 2
#define SB_PAGEDOWN 3
#define SB_THUMBTRACK 5
#define SB_THUMBPOSITION 4
#define SIF_ALL 0x17u
#define MB_OK 0u
#define MB_OKCANCEL 1u
#define MB_YESNO 4u
#define MB_ICONERROR 0x10u
#define MB_ICONQUESTION 0x20u
#define MB_ICONINFORMATION 0x40u
#define MB_ICONWARNING 0x30u
#define IDOK 1
#define IDYES 6
#define BIF_RETURNONLYFSDIRS 1u
#define BIF_EDITBOX 0x10u
#define BIF_NEWDIALOGSTYLE 0x40u
#define DEFAULT_GUI_FONT 17
#define COLOR_WINDOW 5
#define COLOR_WINDOWTEXT 8
#define IDC_ARROW 32512u
#define GWLP_USERDATA (-21)
#define SW_SHOW 5
#define SWP_NOSIZE 0x0001u
#define SWP_NOCOPYBITS 0x0100u  /* Do not copy stale pixels into the newly scrolled viewport. */
#define SWP_NOREDRAW 0x0008u   /* Explicitly invalidate the viewport after moving. */
#define RDW_INVALIDATE 0x0001u
#define RDW_ERASE 0x0004u
#define RDW_ALLCHILDREN 0x0080u
#define SWP_NOZORDER 0x0004u
#define SWP_NOACTIVATE 0x0010u
#define SW_SHOWNORMAL 1
#define LOWORD(v) ((WORD)((ULONG_PTR)(v)&65535u))
#define HIWORD(v) ((WORD)(((ULONG_PTR)(v)>>16)&65535u))
#define ARRAY_SIZE(x) (sizeof(x)/sizeof((x)[0]))
#define MAX_PATH_CHARS 1024
#define MAX_DATA_SIZE 2200000u
#define ROW_COUNT 25
#define TAB_COUNT 2
#define GAME_COUNT 8

/* Built without the C runtime. Implement compiler-generated memory helpers. */
__declspec(noinline) static void *manual_memcpy(void *dst,const void *src,SIZE_T n){SIZE_T i; BYTE*d=(BYTE*)dst;const BYTE*s=(const BYTE*)src;for(i=0;i<n;i++)d[i]=s[i];return dst;}
void *memcpy(void*d,const void*s,SIZE_T n){return manual_memcpy(d,s,n);}
void *memset(void*d,int c,SIZE_T n){SIZE_T i;BYTE*p=(BYTE*)d;for(i=0;i<n;i++)p[i]=(BYTE)c;return d;}
int memcmp(const void*a,const void*b,SIZE_T n){const BYTE*x=(const BYTE*)a,*y=(const BYTE*)b;SIZE_T i;for(i=0;i<n;i++)if(x[i]!=y[i])return (int)x[i]-(int)y[i];return 0;}
static void *alloc(SIZE_T n){return HeapAlloc(GetProcessHeap(),8,n?n:1);}
static void release(void*p){if(p)HeapFree(GetProcessHeap(),0,p);}
static int wlen(const wchar_t*s){int i=0;while(s&&s[i])i++;return i;}
static void wcopy(wchar_t*dst,int cap,const wchar_t*src){int i=0;if(!cap)return;while(src&&src[i]&&i<cap-1){dst[i]=src[i];i++;}dst[i]=0;}
static BOOL wcat(wchar_t*dst,int cap,const wchar_t*src){int i=wlen(dst),j=0;while(src&&src[j]&&i<cap-1)dst[i++]=src[j++];dst[i]=0;return !src||!src[j];}
static BOOL wjoin(wchar_t*out,int cap,const wchar_t*root,const wchar_t*tail){wcopy(out,cap,root);int n=wlen(out);if(n&&out[n-1]!=L'\\'&&out[n-1]!=L'/')if(!wcat(out,cap,L"\\"))return FALSE;return wcat(out,cap,tail);}
static void wdigit(wchar_t*out,int cap,int n){wchar_t a[4];a[0]=(wchar_t)(L'0'+(n%10));a[1]=0;wcat(out,cap,a);}
static BOOL file_exists(const wchar_t*p){DWORD32 a=GetFileAttributesW(p);return a!=FA_INVALID&&!(a&FA_DIRECTORY);}
static BOOL dir_exists(const wchar_t*p){DWORD32 a=GetFileAttributesW(p);return a!=FA_INVALID&&(a&FA_DIRECTORY);}
static BOOL ensure_dir(const wchar_t*p){return dir_exists(p)||CreateDirectoryW(p,NULLP)||dir_exists(p);}
static wchar_t exe_dir[MAX_PATH_CHARS],root_dir[MAX_PATH_CHARS];
static wchar_t last_error[320];
static void error_set(const wchar_t*m){wcopy(last_error,ARRAY_SIZE(last_error),m);}
static BOOL read_all(const wchar_t*path,BYTE**out,DWORD32*length){
 HANDLE h=CreateFileW(path,FILE_READ,FILE_SHARE_READ,NULLP,OPEN_EXISTING,FILE_NORMAL,NULLP);
 DWORD32 n,at=0,part=0;BYTE*p;
 *out=NULLP;*length=0;
 if(h==INVALID_HANDLE_VALUE)return FALSE;
 n=GetFileSize(h,NULLP);
 if(n==FA_INVALID||n>MAX_DATA_SIZE){CloseHandle(h);return FALSE;}
 p=(BYTE*)alloc((SIZE_T)n+1u);
 if(!p){CloseHandle(h);return FALSE;}
 while(at<n){part=0;if(!ReadFile(h,p+at,n-at,&part,NULLP)||!part){release(p);CloseHandle(h);return FALSE;}at+=part;}
 p[n]=0;CloseHandle(h);*out=p;*length=n;return TRUE;
}
static BOOL write_all(const wchar_t*path,const BYTE*p,DWORD32 n){
 HANDLE h=CreateFileW(path,FILE_WRITE,0,NULLP,CREATE_ALWAYS,FILE_NORMAL,NULLP);DWORD32 at=0,part=0;BOOL ok=TRUE;
 if(h==INVALID_HANDLE_VALUE)return FALSE;
 while(at<n){part=0;if(!WriteFile(h,p+at,n-at,&part,NULLP)||!part){ok=FALSE;break;}at+=part;}
 if(ok&&!FlushFileBuffers(h))ok=FALSE;
 if(!CloseHandle(h))ok=FALSE;
 return ok;
}
/* All replacement temps are created inside the target directory. Never overwrite in place. */
static BOOL atomic_write(const wchar_t*path,const BYTE*p,DWORD32 n){
 wchar_t folder[MAX_PATH_CHARS],tmp[MAX_PATH_CHARS];int i;BYTE*verify=NULLP;DWORD32 got=0;BOOL ok=FALSE;
 wcopy(folder,ARRAY_SIZE(folder),path);
 for(i=wlen(folder)-1;i>=0&&folder[i]!=L'\\';i--){}if(i<=0)return FALSE;
 folder[i]=0;
 if(!GetTempFileNameW(folder,L"UPM",0,tmp))return FALSE;
 if(write_all(tmp,p,n)&&read_all(tmp,&verify,&got)&&got==n&&!memcmp(p,verify,n))
   ok=MoveFileExW(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
 release(verify);if(!ok)DeleteFileW(tmp);return ok;
}
/* Payload verification uses CRC32 only for packaged GLSL data. Neither game
   scanning nor patching depends on any whole-file SHA/CRC. */
static DWORD32 data_crc32(const BYTE*p,DWORD32 n){
 DWORD32 crc=0xffffffffu;
 for(DWORD32 i=0;i<n;i++){
  crc^=p[i];
  for(int j=0;j<8;j++)crc=(crc>>1)^((crc&1u)?0xedb88320u:0u);
 }
 return crc^0xffffffffu;
}
static BOOL file_crc(const wchar_t*path,DWORD32 size,DWORD32 expected){
 BYTE*data=NULLP;DWORD32 n=0;BOOL ok=read_all(path,&data,&n)&&n==size&&data_crc32(data,n)==expected;
 release(data);return ok;
}
static BOOL verify_file_bytes(const wchar_t*path,const BYTE*expected,DWORD32 size){
 BYTE*data=NULLP;DWORD32 n=0;BOOL ok=read_all(path,&data,&n)&&n==size&&!memcmp(data,expected,size);
 release(data);return ok;
}

static const wchar_t*game_titles[8]={
 L"Wizardry 1 - Proving Grounds of the Mad Overlord",
 L"Wizardry 2 - Knight of Diamonds",
 L"Wizardry 3 - Legacy of Llylgamyn",
 L"Wizardry 4 - Return of Werdna",
 L"Wizardry 5 - Heart of the Maelstrom",
 L"Wizardry 6 - Bane of the Cosmic Forge",
 L"Wizardry 7 - Crusaders of the Dark Savant",
 L"Wizardry Gold"
};
#define FIX_RNG 1u
#define FIX_KANDI 2u
#define FIX_RING 4u
#define FIX_RES 8u
#define KIND_DSK 1
#define KIND_WIZ5 2
#define KIND_CRT 3
#define KIND_GOLD 4
#define KIND_CGA 6
#define STATE_MISSING 0
#define STATE_UNSUPPORTED 1
#define STATE_OFF 2
#define STATE_ON 3
#define STATE_PENDING 4

typedef struct {int game,kind; unsigned mask;const wchar_t *name; int state,selected,active,update;HWND label,status,apply,remove,details,combo; int logical_y;} PatchRow;
#define RNG_NAME TR(L"RNG Bias Fix (Stat Loss on Level-Up)",L"乱数の偏り修正（レベルアップ時の能力値低下）")
#define CGA_NAME TR(L"CGA mode (machine = cga)",L"CGA モード（machine = cga）")
/* Rows are grouped by tab: Bug Fix (0), Display (1). */
static PatchRow rows[ROW_COUNT]={
 {1,KIND_DSK,FIX_RNG,RNG_NAME},{1,KIND_DSK,FIX_KANDI,TR(L"KANDI Spell Fix",L"KANDI 呪文修正")},{1,KIND_DSK,FIX_RING,TR(L"Priest's Ring Drop Fix",L"僧侶の指輪ドロップ修正")},{1,KIND_DSK,FIX_RES,TR(L"Resurrection Status Fix",L"蘇生時の状態修正")},
 {2,KIND_DSK,FIX_RNG,RNG_NAME},{2,KIND_DSK,FIX_KANDI,TR(L"KANDI Spell Fix",L"KANDI 呪文修正")},{2,KIND_DSK,FIX_RES,TR(L"Resurrection Status Fix",L"蘇生時の状態修正")},
 {3,KIND_DSK,FIX_RNG,RNG_NAME},{3,KIND_DSK,FIX_KANDI,TR(L"KANDI Spell Fix",L"KANDI 呪文修正")},{3,KIND_DSK,FIX_RES,TR(L"Resurrection Status Fix",L"蘇生時の状態修正")},
 {4,KIND_DSK,FIX_RES,TR(L"Resurrection Status Fix",L"蘇生時の状態修正")},
 {5,KIND_WIZ5,1,TR(L"Bidirectional Character Transfer",L"キャラクターの双方向転送")},
 {8,KIND_GOLD,0,TR(L"Fullscreen & Window Scaling v0.2",L"全画面とウィンドウ拡大 v0.2")},
 {1,KIND_CRT,0,TR(L"CRT Filter",L"CRT フィルター")},{2,KIND_CRT,0,TR(L"CRT Filter",L"CRT フィルター")},{3,KIND_CRT,0,TR(L"CRT Filter",L"CRT フィルター")},{4,KIND_CRT,0,TR(L"CRT Filter",L"CRT フィルター")},
 {5,KIND_CRT,0,TR(L"CRT Filter",L"CRT フィルター")},{6,KIND_CRT,0,TR(L"CRT Filter",L"CRT フィルター")},{7,KIND_CRT,0,TR(L"CRT Filter",L"CRT フィルター")},
 {1,KIND_CGA,0,CGA_NAME},{2,KIND_CGA,0,CGA_NAME},{3,KIND_CGA,0,CGA_NAME},{4,KIND_CGA,0,CGA_NAME},{5,KIND_CGA,0,CGA_NAME}
};
static int row_tab(const PatchRow*r){return r->kind==KIND_CRT||r->kind==KIND_CGA?1:0;}
/* CGA rows have their own Apply / Remove buttons and are not part of Apply All / Remove All. */
static int in_bulk(const PatchRow*r){return r->kind!=KIND_CGA;}
static const wchar_t*shader_labels[]={L"CRT-Hyllian",L"CRT-Lottes Fast",L"CRT-Geom Tweaked"};
static const wchar_t*shader_files[]={L"crt-hyllian.glsl",L"crt-lottes-fast.glsl",L"crt-geom.tweaked.glsl"};
static const char*shader_ids[]={"crt-hyllian","crt-lottes-fast","crt-geom.tweaked"};
static const char*shader_outputs[]={"openglnb","opengl","openglnb"};
static const DWORD32 shader_crc[]={
 0x69e0fbf1u,0xcc1f89b2u,0x7ddd2a18u
};
static const DWORD32 shader_sizes[]={8189,26631,15534};

typedef struct {int game;unsigned mask;DWORD32 offset;BYTE len;BYTE before[2],after[2];} ByteEdit;
static const ByteEdit edits[]={
 {1,FIX_RNG,0x33a94,1,{0xd8},{0xc3}}, {2,FIX_RNG,0x33094,1,{0xd8},{0xc3}}, {3,FIX_RNG,0x33894,1,{0xd8},{0xc3}},
 {1,FIX_KANDI,0x1d5c2,2,{0x5d,0x07},{0xa1,0x04}}, {2,FIX_KANDI,0x1cfc2,2,{0x5d,0x07},{0xa1,0x04}}, {3,FIX_KANDI,0x1dbc2,2,{0x5d,0x07},{0xa1,0x04}},
 {1,FIX_RING,0x24c46,1,{0x0d},{0x0e}},
 {1,FIX_RES,0x1047d,1,{0x20},{0x51}}, {2,FIX_RES,0x1007d,1,{0x20},{0x51}}, {3,FIX_RES,0x10c85,1,{0x20},{0x51}}, {4,FIX_RES,0x30588,1,{0x12},{0x29}}
};
typedef struct {DWORD32 offset; BYTE len; BYTE before[8],after[8];} ExecByteSpan;
typedef struct {DWORD32 source_len,target_len;const ExecByteSpan*spans;DWORD32 span_count;const BYTE*tail;DWORD32 tail_len;} ExecByteManifest;
#include "patch_manifest.inc"

static BOOL game_file_path(wchar_t*out,int cap,const PatchRow*r){
 wchar_t rel[180];rel[0]=0;
 if(r->kind==KIND_DSK){wcopy(rel,ARRAY_SIZE(rel),L"Drive\\WIZARD15\\WIZ");wdigit(rel,ARRAY_SIZE(rel),r->game);wcat(rel,ARRAY_SIZE(rel),L".DSK");}
 if(r->kind==KIND_WIZ5)wcopy(rel,ARRAY_SIZE(rel),L"Drive\\WIZARD15\\WIZ5.COM");
 if(r->kind==KIND_GOLD)wcopy(rel,ARRAY_SIZE(rel),L"WIZGOLD\\WIZARD.EXE");
 if(r->kind==KIND_CRT||r->kind==KIND_CGA){wcopy(rel,ARRAY_SIZE(rel),L"Config\\Wizardry");wdigit(rel,ARRAY_SIZE(rel),r->game);wcat(rel,ARRAY_SIZE(rel),L"_dosbox-x.conf");}
 return wjoin(out,cap,root_dir,rel);
}
static BOOL backup_folder(wchar_t*out){wchar_t p[MAX_PATH_CHARS];if(!wjoin(p,ARRAY_SIZE(p),root_dir,L"PatchManager"))return FALSE; if(!wjoin(out,MAX_PATH_CHARS,p,L"Backups"))return FALSE;return TRUE;}
static BOOL backup_path(wchar_t*out,const PatchRow*r){wchar_t dir[MAX_PATH_CHARS],name[80];if(!backup_folder(dir))return FALSE;
 wcopy(name,ARRAY_SIZE(name),L"WIZ");if(r->kind==KIND_GOLD)wcopy(name,ARRAY_SIZE(name),L"GOLD");else wdigit(name,ARRAY_SIZE(name),r->game);
 if(r->kind==KIND_CRT)wcat(name,ARRAY_SIZE(name),L"_CRT.meta");else if(r->kind==KIND_CGA)wcat(name,ARRAY_SIZE(name),L"_CGA.meta");else if(r->kind==KIND_DSK)wcat(name,ARRAY_SIZE(name),L".DSK.original.bak");else if(r->kind==KIND_WIZ5)wcat(name,ARRAY_SIZE(name),L".COM.original.bak");else wcat(name,ARRAY_SIZE(name),L".EXE.original.bak");
 return wjoin(out,MAX_PATH_CHARS,dir,name);
}
/* Snapshots are never overwritten. They are safety copies, not a prerequisite
   for surgically reversing known spans, and are never trusted as patch state. */
static BOOL snapshot_backup(const PatchRow*r,const BYTE*before,DWORD32 n){
 wchar_t path[MAX_PATH_CHARS],parent[MAX_PATH_CHARS],folder[MAX_PATH_CHARS];
 if(!backup_path(path,r))return FALSE;
 if(file_exists(path))return TRUE;
 if(!wjoin(parent,ARRAY_SIZE(parent),root_dir,L"PatchManager")||!ensure_dir(parent)||
    !wjoin(folder,ARRAY_SIZE(folder),parent,L"Backups")||!ensure_dir(folder))return FALSE;
 return atomic_write(path,before,n)&&verify_file_bytes(path,before,n);
}
/* Exact byte states for a DSK fix. Unrelated sectors, saves, timestamps and
   other patch groups may change without affecting an eligible patch row. */
static int dsk_bytes_state(const PatchRow*r,const BYTE*d,DWORD32 n){
 int before=0,after=0;
 if(n!=327680u)return STATE_UNSUPPORTED;
 for(SIZE_T i=0;i<ARRAY_SIZE(edits);i++){
  const ByteEdit*e=&edits[i];
  if(e->game!=r->game||e->mask!=r->mask)continue;
  if(e->offset+e->len>n)return STATE_UNSUPPORTED;
  if(!memcmp(d+e->offset,e->before,e->len))before++;
  else if(!memcmp(d+e->offset,e->after,e->len))after++;
  else return STATE_UNSUPPORTED;
 }
 if(before&&after)return STATE_UNSUPPORTED;
 return before?STATE_OFF:after?STATE_ON:STATE_UNSUPPORTED;
}
static BOOL change_dsk(int idx,BOOL apply){
 PatchRow*r=&rows[idx];BYTE*src=NULLP,*dest=NULLP;DWORD32 n=0;wchar_t path[MAX_PATH_CHARS];BOOL ok=FALSE;
 if(!game_file_path(path,ARRAY_SIZE(path),r)||!read_all(path,&src,&n)){
  error_set(TR(L"Could not read the DSK file.",L"DSK ファイルを読めませんでした。"));goto done;
 }
 if(dsk_bytes_state(r,src,n)!=(apply?STATE_OFF:STATE_ON)){
  error_set(TR(L"DSK target bytes are not in the expected state. Rescan first.",L"DSK の対象バイトが想定どおりではありません。先に「再確認」してください。"));goto done;
 }
 dest=(BYTE*)alloc(n);if(!dest){error_set(TR(L"Out of memory.",L"メモリが足りません。"));goto done;}
 memcpy(dest,src,n);
 for(SIZE_T i=0;i<ARRAY_SIZE(edits);i++){
  const ByteEdit*e=&edits[i];
  if(e->game==r->game&&e->mask==r->mask){
   const BYTE*expected=apply?e->before:e->after,*replacement=apply?e->after:e->before;
   if(memcmp(dest+e->offset,expected,e->len)){
    error_set(TR(L"DSK patch bytes changed during operation.",L"操作中に DSK のパッチ位置が変わりました。"));goto done;
   }
   memcpy(dest+e->offset,replacement,e->len);
  }
 }
 if(dsk_bytes_state(r,dest,n)!=(apply?STATE_ON:STATE_OFF)){
  error_set(TR(L"DSK output bytes do not match expected values.",L"DSK の書き込み結果が想定と一致しません。"));goto done;
 }
 if(apply&&!snapshot_backup(r,src,n)){
  error_set(TR(L"Could not create a backup before applying the DSK patch.",L"DSK パッチを当てる前のバックアップを作れませんでした。"));goto done;
 }
 if(!atomic_write(path,dest,n)){
  error_set(TR(L"Unable to replace DSK. Close the game and retry.",L"DSK を置き換えられません。ゲームを閉じてやり直してください。"));goto done;
 }
 if(!verify_file_bytes(path,dest,n)){
  atomic_write(path,src,n);error_set(TR(L"DSK write verification failed; attempted rollback.",L"DSK の書き込み確認に失敗しました。元に戻そうとしました。"));goto done;
 }
 ok=TRUE;
 done:release(src);release(dest);return ok;
}
/* WIZ5 and Gold use explicit changed byte spans and an appended payload.
   Unrelated byte changes are deliberately preserved on Apply and Remove. */
static const ExecByteManifest*exec_manifest(const PatchRow*r){
 return r->kind==KIND_WIZ5?&exec_manifest_wiz5:&exec_manifest_gold;
}
static int executable_byte_state(const PatchRow*r,const BYTE*d,DWORD32 n){
 const ExecByteManifest*m=exec_manifest(r);
 BOOL patched=n==m->target_len;
 if(n!=m->source_len&&!patched)return STATE_UNSUPPORTED;
 if(r->kind==KIND_GOLD){
  if(n<256||d[0]!='M'||d[1]!='Z')return STATE_UNSUPPORTED;
  DWORD32 at=(DWORD32)d[0x3c]|((DWORD32)d[0x3d]<<8)|((DWORD32)d[0x3e]<<16)|((DWORD32)d[0x3f]<<24);
  if(at>n-4||memcmp(d+at,"PE\0\0",4))return STATE_UNSUPPORTED;
 }
 for(DWORD32 i=0;i<m->span_count;i++){
  const ExecByteSpan*e=&m->spans[i];
  if(e->offset>m->source_len||e->len>m->source_len-e->offset||
     memcmp(d+e->offset,patched?e->after:e->before,e->len))return STATE_UNSUPPORTED;
 }
 if(patched&&(m->target_len-m->source_len!=m->tail_len||
     memcmp(d+m->source_len,m->tail,m->tail_len)))return STATE_UNSUPPORTED;
 return patched?STATE_ON:STATE_OFF;
}
static BOOL change_executable(int idx,BOOL apply){
 PatchRow*r=&rows[idx];const ExecByteManifest*m=exec_manifest(r);
 wchar_t path[MAX_PATH_CHARS];BYTE*src=NULLP,*dest=NULLP;DWORD32 n=0,newlen;
 BOOL ok=FALSE;
 if(!game_file_path(path,ARRAY_SIZE(path),r)||!read_all(path,&src,&n)){
  error_set(TR(L"Could not read the installed executable.",L"インストールされている実行ファイルを読めませんでした。"));goto done;
 }
 if(executable_byte_state(r,src,n)!=(apply?STATE_OFF:STATE_ON)){
  error_set(TR(L"Executable patch bytes or appended payload do not match the expected state.",L"実行ファイルのパッチ位置または追加部分が想定どおりではありません。"));goto done;
 }
 newlen=apply?m->target_len:m->source_len;
 dest=(BYTE*)alloc(newlen);if(!dest){error_set(TR(L"Out of memory.",L"メモリが足りません。"));goto done;}
 memcpy(dest,src,apply?n:newlen);
 for(DWORD32 i=0;i<m->span_count;i++){
  const ExecByteSpan*e=&m->spans[i];
  const BYTE*expected=apply?e->before:e->after;
  if(memcmp(dest+e->offset,expected,e->len)){
   error_set(TR(L"Target bytes changed during operation.",L"操作中に対象のバイトが変わりました。"));goto done;
  }
  memcpy(dest+e->offset,apply?e->after:e->before,e->len);
 }
 if(apply)memcpy(dest+m->source_len,m->tail,m->tail_len);
 if(executable_byte_state(r,dest,newlen)!=(apply?STATE_ON:STATE_OFF)){
  error_set(TR(L"Executable output bytes failed validation.",L"実行ファイルの書き込み結果の確認に失敗しました。"));goto done;
 }
 if(apply&&!snapshot_backup(r,src,n)){
  error_set(TR(L"Could not create an executable backup.",L"実行ファイルのバックアップを作れませんでした。"));goto done;
 }
 if(!atomic_write(path,dest,newlen)){
  error_set(TR(L"Unable to replace the executable. Close the game first.",L"実行ファイルを置き換えられません。先にゲームを閉じてください。"));goto done;
 }
 if(!verify_file_bytes(path,dest,newlen)){
  atomic_write(path,src,n);error_set(TR(L"Executable write verification failed; attempted rollback.",L"実行ファイルの書き込み確認に失敗しました。元に戻そうとしました。"));goto done;
 }
 ok=TRUE;
 done:release(src);release(dest);return ok;
}

/* Config parser preserves all lines except the three active DOSBox-X key values. */
static char alower(char c){return c>='A'&&c<='Z'?c+32:c;}
static int aeq_n(const char*a,int an,const char*b){int i=0;while(b[i])i++;if(i!=an)return FALSE;for(i=0;i<an;i++)if(alower(a[i])!=alower(b[i]))return FALSE;return TRUE;}
static int aval_len(const char*s){int i=0;while(s[i])i++;return i;}
typedef struct {DWORD32 from,to;char val[72];int count;} CKey;
static BOOL conf_find(const BYTE*buf,DWORD32 n,CKey keys[3]){
 DWORD32 at=0;int section=0;int k;const char *target[3]={"output","scaler","glshader"};for(k=0;k<3;k++)memset(&keys[k],0,sizeof(CKey));
 while(at<n){DWORD32 a=at,b,s,p,eq;while(at<n&&buf[at]!='\n')at++;b=at;if(at<n)at++;if(b>a&&buf[b-1]=='\r')b--;
  s=a;while(s<b&&(buf[s]==' '||buf[s]=='\t'))s++;
  if(s>=b||buf[s]=='#'||buf[s]==';')continue;
  if(buf[s]=='['){DWORD32 end=s+1;while(end<b&&buf[end]!=']')end++;if(end>=b)return FALSE;
   section=aeq_n((const char*)buf+s+1,(int)(end-s-1),"sdl")?1:aeq_n((const char*)buf+s+1,(int)(end-s-1),"render")?2:0;continue;
  }
  eq=s;while(eq<b&&buf[eq]!='=')eq++;if(eq>=b)continue;
  p=eq;while(p>s&&(buf[p-1]==' '||buf[p-1]=='\t'))p--;
  for(k=0;k<3;k++)if((k==0?section==1:section==2)&&aeq_n((const char*)buf+s,(int)(p-s),target[k])){
   DWORD32 v=eq+1,e=b;while(v<e&&(buf[v]==' '||buf[v]=='\t'))v++;while(e>v&&(buf[e-1]==' '||buf[e-1]=='\t'))e--;
   if(e-v>=sizeof(keys[k].val))return FALSE;
   keys[k].from=v;keys[k].to=e;memcpy(keys[k].val,buf+v,e-v);keys[k].val[e-v]=0;keys[k].count++;
  }
 }
 return keys[0].count==1&&keys[1].count==1&&keys[2].count==1;
}
static BOOL ascii_copy(char*out,int cap,const char*s){int i=0;while(s[i]&&i<cap-1){if((BYTE)s[i]<32||(BYTE)s[i]>126)return FALSE;out[i]=s[i];i++;}out[i]=0;return s[i]==0;}
static BOOL conf_edit(const BYTE*src,DWORD32 n,const char*values[3],BYTE**out,DWORD32*olen){CKey keys[3];BYTE*dest;DWORD32 at=0,total=n;int k;
 if(!conf_find(src,n,keys))return FALSE;
 for(k=0;k<3;k++){int l=aval_len(values[k]);if(l>64||!ascii_copy((char[72]){0},72,values[k]))return FALSE;total+=l-(keys[k].to-keys[k].from);}
 if(total>MAX_DATA_SIZE)return FALSE;dest=(BYTE*)alloc((SIZE_T)total+1u);if(!dest)return FALSE;
 /* Replacements are ordered by offsets, not semantic key order. */
 for(at=0;at<n;){int which=-1;for(k=0;k<3;k++)if(at==keys[k].from){which=k;break;}
  if(which<0){dest[*olen]=src[at++];(*olen)++;}else{int l=aval_len(values[which]);memcpy(dest+*olen,values[which],l);*olen+=(DWORD32)l;at=keys[which].to;}
 }
 dest[*olen]=0;*out=dest;return *olen==total;
}
/* Sidecar values are restored surgically, not by overwriting other CONF edits. */
static BOOL meta_encode(const CKey keys[3],BYTE**out,DWORD32*size){BYTE *p=(BYTE*)alloc(240);DWORD32 at=0;int k,i;const char mark[]="UPM_CRT_ORIGINAL_V1\n";
 if(!p)return FALSE;for(i=0;mark[i];i++)p[at++]=(BYTE)mark[i];
 for(k=0;k<3;k++){for(i=0;keys[k].val[i];i++)p[at++]=(BYTE)keys[k].val[i];p[at++]='\n';}*out=p;*size=at;return TRUE;
}
static BOOL meta_decode(const BYTE*buf,DWORD32 n,char out[3][72]){const char*magic="UPM_CRT_ORIGINAL_V1\n";DWORD32 at=0;int k,i=0;
 while(magic[i]){if(at>=n||buf[at++]!=(BYTE)magic[i++])return FALSE;}
 for(k=0;k<3;k++){i=0;while(at<n&&buf[at]!='\n'&&i<64){BYTE b=buf[at++];if(b<32||b>126)return FALSE;out[k][i++]=(char)b;}if(at>=n||buf[at++]!='\n')return FALSE;out[k][i]=0;}
 return at==n;
}
/* RC8: the filter keeps a 2x software scaler under the shader. RC7 wrote scaler=hardware_none,
   which makes DOSBox-X size the window for the 2x VGA image but draw the shader output at 1x, so
   the picture sat small in the middle of the window. hardware_none is still recognised as an
   applied (legacy) filter and is upgraded to normal2x by Apply. */
#define CRT_SCALER "normal2x"
#define CRT_SCALER_LEGACY "hardware_none"
static int crt_legacy=0;
static int crt_active_index(const CKey keys[3]){int i;crt_legacy=0;for(i=0;i<3;i++)if(aeq_n(keys[2].val,aval_len(keys[2].val),shader_ids[i])&&aeq_n(keys[0].val,aval_len(keys[0].val),shader_outputs[i])){
  if(aeq_n(keys[1].val,aval_len(keys[1].val),CRT_SCALER))return i;
  if(aeq_n(keys[1].val,aval_len(keys[1].val),CRT_SCALER_LEGACY)){crt_legacy=1;return i;}}
 return -1;}
static BOOL validated_shader_file(const wchar_t*rel,int ix){wchar_t name[MAX_PATH_CHARS];if(!wjoin(name,ARRAY_SIZE(name),rel,shader_files[ix]))return FALSE;return file_crc(name,shader_sizes[ix],shader_crc[ix]);}
static BOOL shader_assets_available(void){wchar_t rt[MAX_PATH_CHARS];if(!wjoin(rt,ARRAY_SIZE(rt),exe_dir,L"Patches\\Shaders"))return FALSE;for(int i=0;i<3;i++)if(!validated_shader_file(rt,i))return FALSE;return TRUE;}
static BOOL shader_prepare(int ix){wchar_t source[MAX_PATH_CHARS],folder[MAX_PATH_CHARS],dest[MAX_PATH_CHARS],cf[MAX_PATH_CHARS];BYTE*d=NULLP;DWORD32 n=0;BOOL ok=FALSE;
 if(!shader_assets_available())return FALSE;
 if(!wjoin(source,ARRAY_SIZE(source),exe_dir,L"Patches\\Shaders"))return FALSE;
 if(!wjoin(cf,ARRAY_SIZE(cf),root_dir,L"Config")||!wjoin(folder,ARRAY_SIZE(folder),cf,L"glshaders"))return FALSE;
 if(!ensure_dir(folder)||!wjoin(dest,ARRAY_SIZE(dest),folder,shader_files[ix]))return FALSE;
 {wchar_t src_file[MAX_PATH_CHARS];if(!wjoin(src_file,ARRAY_SIZE(src_file),source,shader_files[ix]))return FALSE;wcopy(source,ARRAY_SIZE(source),src_file);}
 if(file_crc(dest,shader_sizes[ix],shader_crc[ix]))return TRUE;
 if(file_exists(dest)){error_set(TR(L"A different shader file already exists at the destination. It will not be overwritten.",L"コピー先に別のシェーダーファイルがあります。上書きしません。"));return FALSE;}
 if(!read_all(source,&d,&n)||n!=shader_sizes[ix]||data_crc32(d,n)!=shader_crc[ix])goto done;
 ok=atomic_write(dest,d,n)&&file_crc(dest,n,shader_crc[ix]);
 done:release(d);return ok;
}
static BOOL change_crt(int idx,BOOL apply){PatchRow*r=&rows[idx];wchar_t path[MAX_PATH_CHARS],meta[MAX_PATH_CHARS];BYTE*src=NULLP,*metadata=NULLP,*newdata=NULLP;DWORD32 n=0,mn=0,outlen=0;CKey keys[3];char original[3][72];const char*values[3];int ix;BOOL exists,ok=FALSE;
 if(!game_file_path(path,ARRAY_SIZE(path),r)||!read_all(path,&src,&n)||!conf_find(src,n,keys)){error_set(TR(L"Cannot read supported DOSBox-X config keys.",L"DOSBox-X の設定の対象キーを読めません。"));goto done;}
 if(!backup_path(meta,r)){error_set(TR(L"Cannot determine CRT settings backup path.",L"CRT 設定のバックアップ先を決められません。"));goto done;}
 exists=file_exists(meta);
 if(exists){if(!read_all(meta,&metadata,&mn)||!meta_decode(metadata,mn,original)){error_set(TR(L"CRT original-settings metadata is invalid. No changes made.",L"CRT の元の設定の記録が壊れています。何も変更していません。"));goto done;}}
 else {for(int i=0;i<3;i++)ascii_copy(original[i],72,keys[i].val);}
 ix=crt_active_index(keys);
 if(apply){
  if(ix<0&&!(exists?(aeq_n(keys[0].val,aval_len(keys[0].val),original[0])&&aeq_n(keys[1].val,aval_len(keys[1].val),original[1])&&aeq_n(keys[2].val,aval_len(keys[2].val),original[2])):aeq_n(keys[2].val,aval_len(keys[2].val),"none"))){
   error_set(TR(L"An unsupported shader or manually modified CRT settings are present.",L"対応していないシェーダー、または手で変えた CRT の設定があります。"));goto done;
  }
  if(!shader_prepare(r->selected)){if(!last_error[0])error_set(TR(L"Could not validate or install the selected shader source.",L"選んだシェーダーを確認・コピーできませんでした。"));goto done;}
  if(!exists){wchar_t parent[MAX_PATH_CHARS],bd[MAX_PATH_CHARS];if(!wjoin(parent,ARRAY_SIZE(parent),root_dir,L"PatchManager")||!ensure_dir(parent)||!wjoin(bd,ARRAY_SIZE(bd),parent,L"Backups")||!ensure_dir(bd)){error_set(TR(L"Cannot create CRT backup directory.",L"CRT のバックアップフォルダを作れません。"));goto done;}BYTE*meta_bytes=NULLP;DWORD32 sz=0;if(!meta_encode(keys,&meta_bytes,&sz)){error_set(TR(L"Could not save original CRT settings.",L"元の CRT 設定を保存できませんでした。"));goto done;}
   if(!atomic_write(meta,meta_bytes,sz)){release(meta_bytes);error_set(TR(L"Cannot create CRT settings backup.",L"CRT 設定のバックアップを作れません。"));goto done;}release(meta_bytes);
  }
  values[0]=shader_outputs[r->selected];values[1]=CRT_SCALER;values[2]=shader_ids[r->selected];
 }else{
  if(!exists||ix<0){error_set(TR(L"CRT settings are not managed by this program.",L"この CRT 設定はこのツールが管理しているものではありません。"));goto done;}
  values[0]=original[0];values[1]=original[1];values[2]=original[2];
 }
 outlen=0;if(!conf_edit(src,n,values,&newdata,&outlen)){error_set(TR(L"Could not rewrite the three CRT configuration values.",L"CRT の 3 つの設定値を書き換えられませんでした。"));goto done;}
 if(!atomic_write(path,newdata,outlen)){error_set(TR(L"Could not update DOSBox-X config. Close the game first.",L"DOSBox-X の設定を更新できません。先にゲームを閉じてください。"));goto done;}
 {BYTE*check=NULLP;DWORD32 checklen=0;CKey confirmed[3];BOOL valid=FALSE;if(read_all(path,&check,&checklen)&&conf_find(check,checklen,confirmed)){valid=TRUE;for(int k=0;k<3;k++)if(!aeq_n(confirmed[k].val,aval_len(confirmed[k].val),values[k]))valid=FALSE;}release(check);if(!valid){atomic_write(path,src,n);error_set(TR(L"CRT configuration verification failed; attempted rollback.",L"CRT 設定の書き込み確認に失敗しました。元に戻そうとしました。"));goto done;}}
 /* Keep the metadata after Remove as a recovery record; Apply can reuse original values. */
 ok=TRUE;
 done:release(src);release(metadata);release(newdata);return ok;
}

/* Display tab, Wizardry 1-5: [dosbox] machine = cga in Config\WizardryN_dosbox-x.conf.
   Apply records the previous value in PatchManager\Backups\WIZn_CGA.meta and writes cga; Remove
   writes the recorded value back (UWA's default svga_s3 when there is no record). Only that one
   value changes; every other byte of the CONF is kept. */
#define CGA_DEFAULT "svga_s3"
static char cga_cur[GAME_COUNT][40];
static BOOL conf_key_span(const BYTE*buf,DWORD32 n,const char*section,const char*key,DWORD32*from,DWORD32*to){
 DWORD32 at=0;int in=0,count=0;
 while(at<n){DWORD32 a=at,b,s,p,eq;while(at<n&&buf[at]!='\n')at++;b=at;if(at<n)at++;if(b>a&&buf[b-1]=='\r')b--;
  s=a;while(s<b&&(buf[s]==' '||buf[s]=='\t'))s++;
  if(s>=b||buf[s]=='#'||buf[s]==';')continue;
  if(buf[s]=='['){DWORD32 end=s+1;while(end<b&&buf[end]!=']')end++;if(end>=b)return FALSE;in=aeq_n((const char*)buf+s+1,(int)(end-s-1),section);continue;}
  eq=s;while(eq<b&&buf[eq]!='=')eq++;if(eq>=b||!in)continue;
  p=eq;while(p>s&&(buf[p-1]==' '||buf[p-1]=='\t'))p--;
  if(aeq_n((const char*)buf+s,(int)(p-s),key)){DWORD32 v=eq+1,e=b;while(v<e&&(buf[v]==' '||buf[v]=='\t'))v++;while(e>v&&(buf[e-1]==' '||buf[e-1]=='\t'))e--;
   *from=v;*to=e;count++;}
 }
 return count==1&&*to-*from<39;
}
static int cga_detect(PatchRow*r){wchar_t path[MAX_PATH_CHARS];BYTE*d=NULLP;DWORD32 n=0,f,t;int st=STATE_UNSUPPORTED;
 cga_cur[r->game-1][0]=0;
 if(!game_file_path(path,ARRAY_SIZE(path),r)||!file_exists(path))return STATE_MISSING;
 if(read_all(path,&d,&n)&&conf_key_span(d,n,"dosbox","machine",&f,&t)){
  memcpy(cga_cur[r->game-1],d+f,t-f);cga_cur[r->game-1][t-f]=0;
  st=aeq_n((const char*)d+f,(int)(t-f),"cga")?STATE_ON:STATE_OFF;}
 release(d);return st;}
static BOOL change_cga(int idx,BOOL apply){PatchRow*r=&rows[idx];wchar_t path[MAX_PATH_CHARS],meta[MAX_PATH_CHARS];BYTE*d=NULLP,*m=NULLP,*o=NULLP;DWORD32 n=0,mn=0,f,t,on;char val[40];int vl=0;BOOL ok=FALSE;
 if(!game_file_path(path,ARRAY_SIZE(path),r)||!read_all(path,&d,&n)||!conf_key_span(d,n,"dosbox","machine",&f,&t)){error_set(TR(L"Cannot read [dosbox] machine in the DOSBox-X config.",L"DOSBox-X の設定の [dosbox] machine を読めません。"));goto done;}
 if(!backup_path(meta,r)){error_set(TR(L"Cannot determine the backup path.",L"バックアップ先を決められません。"));goto done;}
 if(apply){
  if(aeq_n((const char*)d+f,(int)(t-f),"cga")){ok=TRUE;goto done;}
  {static const char mk[]="UPM_CGA_ORIGINAL_V1\n";BYTE rec[80];DWORD32 k=0;wchar_t parent[MAX_PATH_CHARS],bd[MAX_PATH_CHARS];
   for(int i=0;mk[i];i++)rec[k++]=(BYTE)mk[i];
   for(DWORD32 i=f;i<t;i++){if(d[i]<33||d[i]>126){error_set(TR(L"The current machine value is not supported.",L"現在の machine の値には対応していません。"));goto done;}rec[k++]=d[i];}
   rec[k++]='\n';
   if(!wjoin(parent,ARRAY_SIZE(parent),root_dir,L"PatchManager")||!ensure_dir(parent)||!wjoin(bd,ARRAY_SIZE(bd),parent,L"Backups")||!ensure_dir(bd)||!atomic_write(meta,rec,k)){error_set(TR(L"Could not save the previous machine value.",L"元の machine の値を保存できませんでした。"));goto done;}}
  for(const char*q="cga";*q;q++)val[vl++]=*q;
 }else{
  static const char mk[]="UPM_CGA_ORIGINAL_V1\n";const char*def=CGA_DEFAULT;
  if(file_exists(meta)&&read_all(meta,&m,&mn)&&mn>sizeof(mk)&&!memcmp(m,mk,sizeof(mk)-1)&&m[mn-1]=='\n'){
   for(DWORD32 i=sizeof(mk)-1;i+1<mn&&vl<38;i++){if(m[i]<33||m[i]>126){vl=0;break;}val[vl++]=(char)m[i];}
   if(vl&&aeq_n(val,vl,"cga"))vl=0;}
  if(!vl)while(*def)val[vl++]=*def++;
 }
 val[vl]=0;
 on=n-(t-f)+(DWORD32)vl;o=(BYTE*)alloc(on+1);if(!o){error_set(TR(L"Out of memory.",L"メモリが足りません。"));goto done;}
 memcpy(o,d,f);memcpy(o+f,val,(SIZE_T)vl);memcpy(o+f+vl,d+t,n-t);
 if(!atomic_write(path,o,on)||!verify_file_bytes(path,o,on)){atomic_write(path,d,n);error_set(TR(L"Could not update DOSBox-X config. Close the game first.",L"DOSBox-X の設定を更新できません。先にゲームを閉じてください。"));goto done;}
 ok=TRUE;
 done:release(d);release(m);release(o);return ok;}


/* Read-only scanner; never creates metadata or files. */
static int detect_row(int idx){PatchRow*r=&rows[idx];BYTE*d=NULLP,*m=NULLP;DWORD32 n=0,mn=0;wchar_t path[MAX_PATH_CHARS],meta[MAX_PATH_CHARS],dosbox[MAX_PATH_CHARS];int result=STATE_UNSUPPORTED;
 r->update=0;
 if(r->kind==KIND_CGA)return cga_detect(r);
 if(!game_file_path(path,ARRAY_SIZE(path),r)||!file_exists(path))return STATE_MISSING;
 if(!read_all(path,&d,&n))return STATE_UNSUPPORTED;
 if(r->kind==KIND_DSK)result=dsk_bytes_state(r,d,n);
 else if(r->kind==KIND_WIZ5||r->kind==KIND_GOLD)result=executable_byte_state(r,d,n);
 else if(r->kind==KIND_CRT){
  CKey keys[3];char original[3][72];int ix=-1,has_meta=FALSE,off=FALSE;
  if(wjoin(dosbox,ARRAY_SIZE(dosbox),root_dir,L"DOSBox-X\\dosbox.exe")&&file_exists(dosbox)&&conf_find(d,n,keys)){
   ix=crt_active_index(keys);
   if(backup_path(meta,r)&&file_exists(meta)){
    if(read_all(meta,&m,&mn)&&meta_decode(m,mn,original)){
     has_meta=TRUE;
     off=aeq_n(keys[0].val,aval_len(keys[0].val),original[0])&&aeq_n(keys[1].val,aval_len(keys[1].val),original[1])&&aeq_n(keys[2].val,aval_len(keys[2].val),original[2]);
    }
   }else{off=aeq_n(keys[2].val,aval_len(keys[2].val),"none");}
   if(ix>=0&&has_meta){result=STATE_ON;r->active=ix;r->update=crt_legacy;}
   else if(off)result=shader_assets_available()?STATE_OFF:STATE_PENDING;
  }
 }
 release(d);release(m);return result;
}
static const wchar_t*state_label(int state){switch(state){case STATE_MISSING:return TR(L"File Not Found",L"ファイルなし");case STATE_UNSUPPORTED:return TR(L"Unsupported / Modified",L"非対応 / 変更あり");case STATE_OFF:return TR(L"Not Applied",L"未適用");case STATE_ON:return TR(L"Applied",L"適用済み");case STATE_PENDING:return TR(L"Data / Backup Missing",L"データ / バックアップなし");default:return TR(L"Unknown",L"不明");}}


/* Apply: Not Applied, or Applied with an update / another CRT filter selected. Remove: Applied. */
static BOOL eligible(const PatchRow*r,BOOL apply){
 if(apply)return r->state==STATE_OFF||(r->state==STATE_ON&&(r->update||(r->kind==KIND_CRT&&r->selected!=r->active)));
 return r->state==STATE_ON;
}

#ifndef UPM_ENGINE_ONLY   /* the native engine test (tests/engine_test.c) builds everything above */
/* ---------------------------------------------------------------- GUI (RC8)
   A standard Windows tab control (Common Controls 6 with visual styles via the embedded
   manifest, app.manifest) with two tabs: Bug Fix and Display. Each tab owns one tall content window inside the shared scroll viewport;
   only the active one is visible and each keeps its own scroll position. Apply All / Remove All
   act on the active tab. The viewport is WS_EX_COMPOSITED, so Windows paints it and all of its
   child controls into one off-screen buffer: scrolling and resizing no longer flash the erased
   background before the controls repaint (RC7 flicker). */
#define WS_EX_COMPOSITED 0x02000000u
#define WS_GROUP 0x00020000u
#define WS_CLIPSIBLINGS 0x04000000u
#define WM_NOTIFY 0x004Eu
#define TCM_INSERTITEMW 0x133Eu
#define TCM_SETCURSEL 0x130Cu
#define TCM_GETCURSEL 0x130Bu
#define TCM_ADJUSTRECT 0x1328u
#define TCN_SELCHANGE ((UINT)-551)
#define TCIF_TEXT 1u
#define BM_GETCHECK 0x00F0u
#define BM_SETCHECK 0x00F1u
#define BS_AUTOCHECKBOX 3u
#define ICC_TAB_CLASSES 0x8u
#define ICC_STANDARD_CLASSES 0x4000u
#define COLOR_BTNFACE 15
typedef struct {HWND hwndFrom;ULONG_PTR idFrom;UINT code;} NMHDR;
typedef struct {UINT mask;DWORD32 dwState,dwStateMask;LPWSTR pszText;int cchTextMax,iImage;LPARAM lParam;} TCITEMW;
#define SW_HIDE 0
#define SS_ETCHED_FRAME 0x12u

static HWND g_main=NULLP,g_panel=NULLP,g_folder=NULLP,g_browse=NULLP,g_rescan=NULLP,g_close=NULLP,g_footer=NULLP,g_headline=NULLP;
static HWND g_tabctl=NULLP,g_content[TAB_COUNT],g_tab_info=NULLP,g_tab_apply=NULLP,g_tab_remove=NULLP;
static int g_tab=0;
static const wchar_t*tab_names[TAB_COUNT]={TR(L"Bug Fix",L"バグ修正"),TR(L"Display",L"表示")};
static const wchar_t*tab_apply_labels[TAB_COUNT]={TR(L"Apply All Bug Fixes",L"バグ修正をすべて適用"),TR(L"Apply All CRT Filters",L"CRT フィルターをすべて適用")};
static const wchar_t*tab_remove_labels[TAB_COUNT]={TR(L"Remove All Bug Fixes",L"バグ修正をすべて解除"),TR(L"Remove All CRT Filters",L"CRT フィルターをすべて解除")};
static const wchar_t*tab_infos[TAB_COUNT]={
 TR(L"Game fixes for Wizardry 1-5 and Gold. Eligible patches only; others are skipped.",L"Wizardry 1〜5 と Gold の修正。適用できるものだけが対象で、ほかは飛ばします。"),
 TR(L"CRT filter per game (Apply All uses each dropdown) and CGA mode for Wizardry 1-5.",L"作品ごとの CRT フィルター（「すべて適用」は各作品の選択どおり）と、Wizardry 1〜5 の CGA モード。")};
static const wchar_t*tab_notes[TAB_COUNT]={NULLP,NULLP};
/* Per-tab header controls: one heading + "Detected" label per game, a divider before every
   game but the first, optional per-game bulk buttons (Bug Fix tab, games with 2+ fixes). */
static HWND game_headers[TAB_COUNT][GAME_COUNT],game_states[TAB_COUNT][GAME_COUNT],game_dividers[TAB_COUNT][GAME_COUNT];
static int game_header_y[TAB_COUNT][GAME_COUNT],game_divider_y[TAB_COUNT][GAME_COUNT];
static HWND game_apply_all[GAME_COUNT],game_remove_all[GAME_COUNT];
static HWND tab_note_ctl[TAB_COUNT];static int tab_note_h[TAB_COUNT];
static int g_scrollv[TAB_COUNT],g_total_logical[TAB_COUNT];
static int g_totalheight=0,g_panel_height=1,g_dpi=96,g_client_w=960,g_client_h=720;
static HFONT g_font=NULLP,g_font_bold=NULLP;
static HINSTANCE g_instance=NULLP;
static BOOL g_font_owned=FALSE;
static BOOL g_busy=FALSE;
static BOOL g_com_initialized=FALSE;
static int g_layout_width=-1,g_layout_dpi=-1;
static LRESULT static_white_bg(WPARAM w){
 HDC dc=(HDC)w;
 SetBkColor(dc,GetSysColor(COLOR_WINDOW));
 SetTextColor(dc,GetSysColor(COLOR_WINDOWTEXT));
 return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
}
static int s(int x){return (int)((long long)x*g_dpi/96);}
static void status_set(const wchar_t*m){SetWindowTextW(g_footer,m);}
static int game_row_count(int tab,int game){int n=0;for(int i=0;i<ROW_COUNT;i++)if(row_tab(&rows[i])==tab&&rows[i].game==game)n++;return n;}
static void update_bulk_buttons(void){
 int tab_apply=0,tab_remove=0;
 for(int game=1;game<=GAME_COUNT;game++){
  int can_apply=0,can_remove=0;
  for(int i=0;i<ROW_COUNT;i++)if(rows[i].game==game&&row_tab(&rows[i])==0&&in_bulk(&rows[i])){
   if(eligible(&rows[i],TRUE))can_apply=1;
   if(eligible(&rows[i],FALSE))can_remove=1;
  }
  if(game_apply_all[game-1])EnableWindow(game_apply_all[game-1],can_apply&&!g_busy);
  if(game_remove_all[game-1])EnableWindow(game_remove_all[game-1],can_remove&&!g_busy);
 }
 for(int i=0;i<ROW_COUNT;i++)if(row_tab(&rows[i])==g_tab&&in_bulk(&rows[i])){if(eligible(&rows[i],TRUE))tab_apply=1;if(eligible(&rows[i],FALSE))tab_remove=1;}
 if(g_tab_apply)EnableWindow(g_tab_apply,tab_apply&&!g_busy);
 if(g_tab_remove)EnableWindow(g_tab_remove,tab_remove&&!g_busy);
}
static void append_number(wchar_t*out,int cap,unsigned n){wchar_t b[16];int len=0;do{b[len++]=(wchar_t)(L'0'+n%10u);n/=10u;}while(n&&len<15);while(len){wchar_t t[2]={b[--len],0};wcat(out,cap,t);}}
static void scroll_layout(void);
static void refresh_all(void);
static void layout_main(void);
/* One invalidation of the viewport and its visible controls. Inside the composited viewport this
   is painted off-screen and shown in one step. */
static void repaint_viewport(void){
 if(g_panel)RedrawWindow(g_panel,NULLP,NULLP,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
}
static void scroll_to(int pos){
 int max=g_totalheight-g_panel_height;if(max<0)max=0;
 if(pos<0)pos=0;if(pos>max)pos=max;
 if(g_scrollv[g_tab]==pos)return;
 g_scrollv[g_tab]=pos;
 SCROLLINFO sc;memset(&sc,0,sizeof(sc));sc.cbSize=sizeof(sc);sc.fMask=0x4u;sc.nPos=pos;
 SetScrollInfo(g_panel,SB_VERT,&sc,TRUE);
 SetWindowPos(g_content[g_tab],NULLP,0,-pos,0,0,
              SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_NOREDRAW);
 repaint_viewport();
}
static void focus_visible(HWND control){
 for(int i=0;i<ROW_COUNT;i++)if(row_tab(&rows[i])==g_tab&&(control==rows[i].apply||control==rows[i].remove||control==rows[i].details||control==rows[i].combo)){
  int top=s(rows[i].logical_y)-g_scrollv[g_tab], bottom=top+s(33);
  if(top<s(4))scroll_to(g_scrollv[g_tab]+top-s(12));else if(bottom>g_panel_height-s(4))scroll_to(g_scrollv[g_tab]+bottom-g_panel_height+s(12));
  return;
 }
}
static HWND ctl(HWND parent,LPCWSTR cls,LPCWSTR text,DWORD32 style,int id){HWND w=CreateWindowExW(0,cls,text,WS_CHILD|WS_VISIBLE|style,0,0,1,1,parent,(HMENU)(ULONG_PTR)id,g_instance,NULLP);
 if(w&&g_font)SendMessageW(w,WM_SETFONT,(WPARAM)g_font,TRUE);return w;
}
static int get_system_dpi(void){HMODULE h=GetModuleHandleW(L"user32.dll");typedef UINT(*GETDPI)(void);GETDPI f=(GETDPI)GetProcAddress(h,"GetDpiForSystem");UINT v=f?f():96;return v>=96&&v<=384?(int)v:96;}
static int get_window_dpi(void){HMODULE h=GetModuleHandleW(L"user32.dll");typedef UINT(*GETDPI)(HWND);GETDPI f=(GETDPI)GetProcAddress(h,"GetDpiForWindow");UINT v=f?f(g_main):96;return v>=96&&v<=384?(int)v:96;}
static BOOL apply_font(HWND child,LPARAM unused){(void)unused;if(g_font)SendMessageW(child,WM_SETFONT,(WPARAM)g_font,FALSE);return TRUE;}
/* Standard Windows UI font: Segoe UI 9 pt; game headings in bold. */
static void update_ui_font(void){HFONT old=g_font,oldb=g_font_bold;BOOL old_owned=g_font_owned;
 g_font=CreateFontW(-s(12),0,0,0,400,0,0,0,1,0,0,5,0,TR(L"Segoe UI",L"Yu Gothic UI"));g_font_owned=(g_font!=NULLP);if(!g_font)g_font=(HFONT)GetStockObject(DEFAULT_GUI_FONT);
 g_font_bold=CreateFontW(-s(12),0,0,0,700,0,0,0,1,0,0,5,0,TR(L"Segoe UI",L"Yu Gothic UI"));if(!g_font_bold)g_font_bold=g_font;
 if(g_main)EnumChildWindows(g_main,apply_font,0);
 for(int t=0;t<TAB_COUNT;t++)for(int g=0;g<GAME_COUNT;g++)if(game_headers[t][g])SendMessageW(game_headers[t][g],WM_SETFONT,(WPARAM)g_font_bold,FALSE);
 if(old_owned&&old)DeleteObject((HGDIOBJ)old);if(oldb&&oldb!=old)DeleteObject((HGDIOBJ)oldb);}
static void init_dpi(void){HMODULE h=GetModuleHandleW(L"user32.dll");typedef BOOL(*SETAWARE)(HANDLE);SETAWARE f=(SETAWARE)GetProcAddress(h,"SetProcessDpiAwarenessContext");if(f)f((HANDLE)(LONG_PTR)-4);}
static void normalize_root(void){int n;GetWindowTextW(g_folder,root_dir,ARRAY_SIZE(root_dir));n=wlen(root_dir);while(n>3&&(root_dir[n-1]==L'\\'||root_dir[n-1]==L'/'))root_dir[--n]=0;
 if(n==0)wcopy(root_dir,ARRAY_SIZE(root_dir),L"C:\\Games\\UWA");SetWindowTextW(g_folder,root_dir);
}
static void rescan(void){normalize_root();refresh_all();status_set(TR(L"Scan completed. No files were changed.",L"確認しました。ファイルは変更していません。"));}
static void browse_folder(void){wchar_t path[MAX_PATH_CHARS]={0};BROWSEINFOW bi;void*pidl;memset(&bi,0,sizeof(bi));bi.hwndOwner=g_main;bi.pszDisplayName=path;bi.lpszTitle=TR(L"Select the UWA installation folder (the folder containing Drive, Config and WIZGOLD).",L"UWA のインストール先フォルダ（Drive・Config・WIZGOLD があるフォルダ）を選んでください。");bi.ulFlags=BIF_RETURNONLYFSDIRS|BIF_EDITBOX|BIF_NEWDIALOGSTYLE;
 pidl=SHBrowseForFolderW(&bi);if(pidl){if(SHGetPathFromIDListW(pidl,path)&&wlen(path)){SetWindowTextW(g_folder,path);rescan();}CoTaskMemFree(pidl);}
}
static const wchar_t*row_status_text(const PatchRow*r,wchar_t*msg,int cap){
 if(r->kind==KIND_CGA&&(r->state==STATE_ON||r->state==STATE_OFF)){wchar_t v[40];int k=0;
  wcopy(msg,cap,state_label(r->state));wcat(msg,cap,L" (machine = ");
  for(;cga_cur[r->game-1][k]&&k<39;k++)v[k]=(wchar_t)(BYTE)cga_cur[r->game-1][k];v[k]=0;wcat(msg,cap,v);wcat(msg,cap,L")");return msg;}
 wcopy(msg,cap,state_label(r->state));
 if(r->kind==KIND_CRT&&r->state==STATE_ON){wcat(msg,cap,L": ");wcat(msg,cap,shader_labels[r->active]);}
 if(r->state==STATE_ON&&r->update)wcat(msg,cap,TR(L" (update - Apply)",L"（更新あり - 適用）"));
 return msg;
}
static void details_show(int idx){PatchRow*r=&rows[idx];wchar_t textbuf[4200],title[220],st[160];const wchar_t*overview=L"",*technical=L"",*notes=L"";
 switch(r->kind){
 case KIND_DSK:
  if(r->mask==FIX_RNG){overview=TR(L"Fixes the long-standing \"stats keep going down at level-up\" problem of the DOS versions of Wizardry 1-3. Their random number generator is broken, so the dice rolled at level-up are skewed and ability scores drop far more often than intended - a problem players have struggled with for years. The fix corrects the generator itself, so combat, traps and other chance-based events also use properly distributed random numbers and may behave differently.",
              L"DOS 版 Wizardry 1〜3 で長年の悩みだった「レベルアップすると能力値が下がりやすい」問題を直します。乱数を作る処理が壊れているため、レベルアップ時の判定が偏り、能力値が本来よりずっと多く下がっていました。乱数そのものを直すので、戦闘や罠など、確率で決まるほかの出来事も正しい乱数を使うようになり、結果が変わることがあります。");
    technical=TR(L"The 15-bit RNG used only 128 of 32,768 possible values, which is what skews the level-up rolls. Corrects the XOR register in the DSK's game code (XOR BX, AX -> XOR AX, BX); one byte changes.",L"15 ビットの乱数が 32,768 通りのうち 128 通りしか出ておらず、これがレベルアップ時の判定の偏りの原因です。DSK 内のゲームコードの XOR のレジスタを直します（XOR BX, AX → XOR AX, BX）。変わるのは 1 バイトだけです。");}
  else if(r->mask==FIX_KANDI){overview=TR(L"Corrects a spell identifier that could prevent KANDI from being recognized.",L"KANDI が呪文として認識されないことがある、呪文の番号の誤りを直します。");technical=TR(L"Changes spell ID 1885 to 1185 at the verified DSK offset. No other spells are changed.",L"確認済みの DSK の位置で、呪文の番号 1885 を 1185 に直します。ほかの呪文は変わりません。");}
  else if(r->mask==FIX_RING){overview=TR(L"Makes the rare Priest's Ring obtainable from the intended high-level monster drop table.",L"希少な「僧侶の指輪」が、本来の高レベルモンスターの宝から手に入るようにします。");technical=TR(L"Expands the item range 79-91 to 79-92; relevant monsters include Fire Dragon, Greater Demon and Poison Giant.",L"品物の範囲 79〜91 を 79〜92 に広げます。対象はファイアードラゴン、グレーターデーモン、ポイズンジャイアントなどです。");}
  else {overview=TR(L"Prevents resurrection at Vitality 3 from producing an invalid character status.",L"生命力 3 での蘇生で、キャラクターの状態が不正な値になるのを防ぎます。");technical=TR(L"Avoids an undefined status value (ERR, status 8) when LOST (7) would otherwise be incremented.",L"消失（7）がさらに 1 増えて、定義のない状態（ERR、8）になるのを防ぎます。");}
  notes=TR(L"For UWA WIZ1-4 320 KiB DSK images with expected bytes at the fix offsets. Other sector changes are preserved. Multiple fixes remain independent. Back up SAVE*.DSK before playing. Reapplying an installer may undo patches.",L"修正位置のバイトが想定どおりの、UWA の WIZ1〜4（320 KiB の DSK）が対象です。ほかのセクタの変更は残ります。複数の修正はそれぞれ独立しています。遊ぶ前に SAVE*.DSK をバックアップしてください。インストーラーを入れ直すと修正が消えることがあります。");break;
 case KIND_WIZ5:
  overview=TR(L"Restores transfers in both directions among Wizardry 1, 2, 3 and 5, using the original Move Characters menu.",L"本来の「キャラクターの転送」メニューで、Wizardry 1・2・3・5 の間を双方向に転送できるようにします。");
  technical=TR(L"Rewrites the four known changed byte ranges (12 bytes total) and appends 601 bytes to WIZ5.COM. All 12 inter-scenario directions are available. Moved characters are removed from the source, and original transfer penalties still apply.",L"WIZ5.COM の既知の 4 か所（計 12 バイト）を書き換え、601 バイトを追加します。シナリオ間の 12 方向すべてで転送できます。転送したキャラクターは元のシナリオから消え、原作の転送時のペナルティもそのままです。");
  notes=TR(L"Wizardry 4 and same-scenario transfers are not supported. Verify SAVE*.DSK backups. Remove restores only the changed bytes and removes the known appended payload; unrelated bytes are preserved.",L"Wizardry 4 と、同じシナリオ間の転送には対応していません。SAVE*.DSK のバックアップを確認してください。解除では変更したバイトを戻し、追加した部分を取り除きます。ほかのバイトはそのままです。");break;
 case KIND_CRT:
  overview=TR(L"Gives Wizardry a classic CRT monitor appearance. Each game has its own optional filter setting.",L"Wizardry の画面を昔のブラウン管モニター風にします。作品ごとに選べます。");
  technical=TR(L"CRT-Hyllian: gentle scanlines, softer pixels, no curvature (MIT).\r\nCRT-Lottes Fast: scanlines, shadow mask and mild rounded curvature (Unlicense).\r\nCRT-Geom Tweaked: pronounced curvature and screen-edge distortion (GPL-2.0-or-later).\r\n\r\nOnly DOSBox-X CONF keys [sdl] output and [render] scaler/glshader change. ",L"CRT-Hyllian: 控えめな走査線、やわらかい画素、湾曲なし（MIT）。\r\nCRT-Lottes Fast: 走査線、シャドウマスク、ゆるやかな湾曲（Unlicense）。\r\nCRT-Geom Tweaked: はっきりした湾曲と画面端のゆがみ（GPL-2.0-or-later）。\r\n\r\n変更するのは DOSBox-X の CONF の [sdl] output と [render] scaler・glshader だけです。シェーダーは通常の 2 倍スケーラー（scaler = normal2x）の上に描くので、全画面でもウィンドウでも画面いっぱいに表示されます。RC7 は scaler = hardware_none を使っており、ウィンドウの中央に小さく表示されていました。その設定は「更新あり」と表示され、適用で直ります。")
            TR(L"The shader is drawn over the normal 2x scaler (scaler = normal2x), so the picture fills the window in window mode as well as in full screen. ",L"")
            TR(L"RC7 used scaler = hardware_none, which left a small picture in the middle of the window; such settings show \"update\" and are corrected by Apply.",L"");
  notes=TR(L"Requires OpenGL support in DOSBox-X. Shaders are copied unmodified to Config\\glshaders. Changing a filter replaces the selected appearance. Removing restores the three original values while preserving unrelated CONF edits. See Licenses folder for notices.",L"DOSBox-X で OpenGL が使える必要があります。シェーダーは Config\\glshaders にそのままコピーします。フィルターを変えると見た目が置き換わります。解除すると 3 つの値を元に戻し、CONF のほかの編集はそのままです。ライセンスは Licenses フォルダを見てください。");break;
 case KIND_CGA:
  overview=TR(L"Makes DOSBox-X emulate a CGA video card for this game. Wizardry 1-5 draw in CGA graphics modes; the UWA setting emulates an S3 SVGA card (machine = svga_s3).",
              L"この作品で DOSBox-X が CGA のビデオカードを再現するようにします。Wizardry 1〜5 は CGA のグラフィックモードで描いています。UWA の設定では S3 の SVGA カード（machine = svga_s3）を再現しています。");
  technical=TR(L"Apply sets [dosbox] machine = cga in Config\\WizardryN_dosbox-x.conf and records the previous value in PatchManager\\Backups\\WIZn_CGA.meta. Remove writes the recorded value back (svga_s3, the UWA default, if there is no record). No other line of the CONF changes.",
               L"適用すると Config\\WizardryN_dosbox-x.conf の [dosbox] machine を cga にし、元の値を PatchManager\\Backups\\WIZn_CGA.meta に記録します。解除すると記録した値に戻します（記録がなければ UWA の既定値 svga_s3）。CONF のほかの行は変わりません。");
  notes=TR(L"Takes effect the next time the game starts. Works together with the CRT filter (they use the same CONF). Close the game before changing it. Not included in Apply All / Remove All.",
           L"次にゲームを起動したときから有効です。CRT フィルターと併用できます（同じ CONF を使います）。変更する前にゲームを閉じてください。「すべて適用」「すべて解除」には含まれません。");break;
 case KIND_GOLD:
  overview=TR(L"Adds Alt+Enter fullscreen switching and proportional scaling of the Wizardry Gold game window.",L"Wizardry Gold に Alt+Enter での全画面切り替えと、縦横比を保ったウィンドウの拡大を加えます。");
  technical=TR(L"Supports 8:5 scaling from 640x400 with letterboxing, mouse-coordinate correction and an independent Automap window. Checks 19 changed byte ranges (34 bytes) and an added 1,536-byte section. Requires the expected EXE size and PE structure.",L"640×400 からの 8:5 の拡大（余白つき）、マウス座標の補正、独立したオートマップのウィンドウに対応します。変更する 19 か所（34 バイト）と追加する 1,536 バイトのセクションを確認します。EXE のサイズと PE の構造が想定どおりである必要があります。");
  notes=TR(L"The bundled change manifest is derived from the Gold v1.1b/v0.2 BPS. Apply creates a safety backup; Remove reverses only known changes without using whole-file SHA-256. Do not use Windows' 640x480 compatibility option. Test v0.2 scaling on your Windows system.",L"同梱の変更一覧は Gold v1.1b/v0.2 の BPS から作ったものです。適用時に安全のためのバックアップを作ります。解除はファイル全体の SHA-256 を使わず、既知の変更だけを戻します。Windows の互換モード「640×480」は使わないでください。v0.2 の拡大はお使いの Windows で確かめてください。");break;
 }
 wcopy(title,ARRAY_SIZE(title),game_titles[r->game-1]);wcat(title,ARRAY_SIZE(title),L" - ");wcat(title,ARRAY_SIZE(title),r->name);
 textbuf[0]=0;wcat(textbuf,ARRAY_SIZE(textbuf),TR(L"OVERVIEW\r\n",L"概要\r\n"));wcat(textbuf,ARRAY_SIZE(textbuf),overview);
 wcat(textbuf,ARRAY_SIZE(textbuf),TR(L"\r\n\r\nTECHNICAL DETAILS\r\n",L"\r\n\r\n技術的な詳細\r\n"));wcat(textbuf,ARRAY_SIZE(textbuf),technical);
 wcat(textbuf,ARRAY_SIZE(textbuf),TR(L"\r\n\r\nNOTES\r\n",L"\r\n\r\n注意\r\n"));wcat(textbuf,ARRAY_SIZE(textbuf),notes);
 wcat(textbuf,ARRAY_SIZE(textbuf),TR(L"\r\n\r\nCURRENT STATUS: ",L"\r\n\r\n現在の状態: "));wcat(textbuf,ARRAY_SIZE(textbuf),row_status_text(r,st,ARRAY_SIZE(st)));
 wcat(textbuf,ARRAY_SIZE(textbuf),TR(L"\r\n\r\nPatch Manager by tamanegi_taro. Shader authors and license details are included in Licenses.",L"\r\n\r\nPatch Manager 作: tamanegi_taro。シェーダーの作者とライセンスは Licenses にあります。"));
 MessageBoxW(g_main,textbuf,title,MB_OK|MB_ICONINFORMATION);
}
static BOOL run_change(int idx,BOOL apply){PatchRow*r=&rows[idx];
 if(r->kind==KIND_DSK)return change_dsk(idx,apply);
 if(r->kind==KIND_CRT)return change_crt(idx,apply);
 if(r->kind==KIND_CGA)return change_cga(idx,apply);
 return change_executable(idx,apply);
}
static void operate(int idx,BOOL apply){PatchRow*r=&rows[idx];wchar_t message[800];BOOL ok=FALSE;const wchar_t*q;
 if(g_busy)return;g_busy=TRUE;normalize_root();
 if(!eligible(r,apply)){error_set(TR(L"This operation is not currently available. Select Rescan or inspect Details.",L"いまはこの操作はできません。「再確認」を押すか「詳細」を見てください。"));goto done;}
 if(r->kind==KIND_CGA)q=apply?TR(L"Switch this game to CGA mode (machine = cga)?\r\n\r\nPlease close the game and DOSBox-X first. The current value is recorded, and Remove puts it back.",L"この作品を CGA モード（machine = cga）にしますか？\r\n\r\n先にゲームと DOSBox-X を閉じてください。今の値を記録し、解除すると元に戻します。")
                               :TR(L"Remove CGA mode for this game?\r\n\r\nThe recorded machine value is written back (svga_s3, the UWA default, if there is no record). Please close the game and DOSBox-X first.",L"この作品の CGA モードを解除しますか？\r\n\r\n記録した machine の値に戻します（記録がなければ UWA の既定値 svga_s3）。先にゲームと DOSBox-X を閉じてください。");
 else q=apply?TR(L"Apply this optional patch?\r\n\r\nPlease close the game and DOSBox-X first. A safety backup will be created before the first Apply.",L"このパッチを適用しますか？\r\n\r\n先にゲームと DOSBox-X を閉じてください。最初の適用の前に、安全のためのバックアップを作ります。"):TR(L"Remove this patch?\r\n\r\nPlease close the game and DOSBox-X first. Only this patch will be removed.",L"このパッチを解除しますか？\r\n\r\n先にゲームと DOSBox-X を閉じてください。解除するのはこのパッチだけです。");
 if(MessageBoxW(g_main,q,TR(L"Confirm UWA Patch Operation",L"UWA パッチ操作の確認"),MB_YESNO|MB_ICONQUESTION)!=IDYES){g_busy=FALSE;return;}
 last_error[0]=0;
 ok=run_change(idx,apply);
 done:
 if(ok){wcopy(message,ARRAY_SIZE(message),game_titles[r->game-1]);wcat(message,ARRAY_SIZE(message),L" - ");wcat(message,ARRAY_SIZE(message),r->name);wcat(message,ARRAY_SIZE(message),apply?TR(L" applied successfully.",L" を適用しました。"):TR(L" removed successfully.",L" を解除しました。"));status_set(message);}
 else{if(!last_error[0])error_set(TR(L"Operation could not be completed safely.",L"操作を安全に完了できませんでした。"));status_set(TR(L"Operation blocked. No intentional changes made to the game file.",L"操作を中止しました。ゲームファイルは変更していません。"));MessageBoxW(g_main,last_error,TR(L"UWA Patch Manager - Operation Stopped",L"UWA Patch Manager - 操作を中止しました"),MB_OK|MB_ICONERROR);}
 g_busy=FALSE;refresh_all();
}
/* Apply/Remove All of one tab (game==0) or of one game in the Bug Fix tab. Missing, unsupported,
   already-in-state and otherwise disabled rows are skipped; each eligible row is re-validated just
   before writing and a failure does not block the others. */
static void bulk_operate(int tab,int game,BOOL apply){
 wchar_t question[600],status[380],first_error[320];
 int success=0,skipped=0,failed=0,eligible_count=0;
 if(g_busy)return;
 normalize_root();refresh_all();
 for(int i=0;i<ROW_COUNT;i++)if(row_tab(&rows[i])==tab&&in_bulk(&rows[i])&&(game==0||rows[i].game==game)&&eligible(&rows[i],apply))eligible_count++;
 if(!eligible_count){status_set(TR(L"Nothing to change in this tab. Unsupported and missing entries were skipped.",L"このタブで変更するものはありません。非対応・ファイルなしの項目は飛ばしました。"));return;}
#ifdef UPM_JP
 wcopy(question,ARRAY_SIZE(question),L"「");wcat(question,ARRAY_SIZE(question),tab_names[tab]);wcat(question,ARRAY_SIZE(question),L"」タブ");
 if(game>0){wcat(question,ARRAY_SIZE(question),L"の ");wcat(question,ARRAY_SIZE(question),game_titles[game-1]);}
 wcat(question,ARRAY_SIZE(question),apply?L" で、適用できるものをすべて適用しますか？":L" で、解除できるものをすべて解除しますか？");
 wcat(question,ARRAY_SIZE(question),L"\r\n\r\n対象: ");append_number(question,ARRAY_SIZE(question),(unsigned)eligible_count);wcat(question,ARRAY_SIZE(question),L" 件");
#else
 wcopy(question,ARRAY_SIZE(question),apply?L"Apply all eligible entries":L"Remove all eligible entries");
 wcat(question,ARRAY_SIZE(question),L" in the ");wcat(question,ARRAY_SIZE(question),tab_names[tab]);wcat(question,ARRAY_SIZE(question),L" tab");
 if(game>0){wcat(question,ARRAY_SIZE(question),L" for ");wcat(question,ARRAY_SIZE(question),game_titles[game-1]);}
 wcat(question,ARRAY_SIZE(question),L"?\r\n\r\nEligible entries: ");append_number(question,ARRAY_SIZE(question),(unsigned)eligible_count);
#endif
 wcat(question,ARRAY_SIZE(question),TR(L"\r\nMissing, unsupported and inapplicable entries will be skipped.\r\n",L"\r\nファイルなし・非対応・適用できない項目は飛ばします。\r\n"));
 if(apply&&tab==1)wcat(question,ARRAY_SIZE(question),TR(L"CRT filters use the selection shown in each game's dropdown.\r\n",L"CRT フィルターは各作品で選んでいるものを使います。\r\n"));
 wcat(question,ARRAY_SIZE(question),TR(L"Please close all games and DOSBox-X before proceeding.",L"先にすべてのゲームと DOSBox-X を閉じてください。"));
 if(MessageBoxW(g_main,question,TR(L"Confirm UWA Bulk Patch Operation",L"UWA 一括操作の確認"),MB_YESNO|MB_ICONQUESTION)!=IDYES)return;
 first_error[0]=0;g_busy=TRUE;update_bulk_buttons();
 for(int i=0;i<ROW_COUNT;i++)if(row_tab(&rows[i])==tab&&in_bulk(&rows[i])&&(game==0||rows[i].game==game)){
  PatchRow*r=&rows[i];
  r->state=detect_row(i); /* changes to the same DSK must not use a stale state */
  if(!eligible(r,apply)){skipped++;continue;}
  last_error[0]=0;
  if(run_change(i,apply))success++;
  else{
   failed++;
   if(!first_error[0]){
    wcopy(first_error,ARRAY_SIZE(first_error),game_titles[r->game-1]);
    wcat(first_error,ARRAY_SIZE(first_error),L" / ");wcat(first_error,ARRAY_SIZE(first_error),r->name);
    wcat(first_error,ARRAY_SIZE(first_error),L": ");
    wcat(first_error,ARRAY_SIZE(first_error),last_error[0]?last_error:TR(L"Unknown write error",L"不明な書き込みエラー"));
   }
  }
 }
 g_busy=FALSE;refresh_all();
 wcopy(status,ARRAY_SIZE(status),apply?TR(L"Apply All: ",L"すべて適用: "):TR(L"Remove All: ",L"すべて解除: "));
 append_number(status,ARRAY_SIZE(status),(unsigned)success);wcat(status,ARRAY_SIZE(status),TR(L" completed, ",L" 件完了、"));
 append_number(status,ARRAY_SIZE(status),(unsigned)skipped);wcat(status,ARRAY_SIZE(status),TR(L" skipped, ",L" 件飛ばし、"));
 append_number(status,ARRAY_SIZE(status),(unsigned)failed);wcat(status,ARRAY_SIZE(status),TR(L" failed.",L" 件失敗。"));
 status_set(status);
 if(failed)MessageBoxW(g_main,first_error,TR(L"Bulk operation: some patches failed",L"一括操作: 失敗したものがあります"),MB_OK|MB_ICONWARNING);
}
static void handler_row_command(int id,UINT event,HWND control){int index=(id-1000)/4,code=(id-1000)%4;
 if(index<0||index>=ROW_COUNT)return;
 if((event==BN_CLICKED||event==CBN_SELCHANGE)&&code==3){int sel=(int)SendMessageW(rows[index].combo,CB_GETCURSEL,0,0);if(sel>=0&&sel<3){rows[index].selected=sel;EnableWindow(rows[index].apply,eligible(&rows[index],TRUE)&&!g_busy);update_bulk_buttons();}return;}
 if(event==6||event==3)focus_visible(control); /* button/combobox focus */
 if(event!=BN_CLICKED)return;
 if(code==0)operate(index,TRUE);
 else if(code==1)operate(index,FALSE);
 else if(code==2)details_show(index);
}
static LRESULT panel_proc(HWND hwnd,UINT msg,WPARAM w,LPARAM l){if(msg==WM_CTLCOLORSTATIC)return static_white_bg(w);
 if(msg==WM_COMMAND){int id=LOWORD(w),event=HIWORD(w);if(id>=1000&&id<1000+4*ROW_COUNT){handler_row_command(id,(UINT)event,(HWND)l);return 0;}
  if(id>=2100&&id<2100+2*GAME_COUNT&&event==BN_CLICKED){
   int game=1+(id-2100)/2;bulk_operate(0,game,((id-2100)%2)==0);return 0;
  }}
 else if(msg==WM_VSCROLL){SCROLLINFO sc;int pos=g_scrollv[g_tab];memset(&sc,0,sizeof(sc));sc.cbSize=sizeof(sc);sc.fMask=SIF_ALL;GetScrollInfo(hwnd,SB_VERT,&sc);
  switch(LOWORD(w)){case SB_LINEUP:pos-=s(28);break;case SB_LINEDOWN:pos+=s(28);break;case SB_PAGEUP:pos-=g_panel_height-s(35);break;case SB_PAGEDOWN:pos+=g_panel_height-s(35);break;case SB_THUMBTRACK:case SB_THUMBPOSITION:pos=sc.nTrackPos;break;}
  scroll_to(pos);return 0;
 }else if(msg==WM_MOUSEWHEEL){short delta=(short)HIWORD(w);int pixels=((int)delta*s(90))/120;if(!pixels&&delta)pixels=delta>0?1:-1;scroll_to(g_scrollv[g_tab]-pixels);return 0;
 }else if(msg==WM_KEYDOWN){if(w==0x22)scroll_to(g_scrollv[g_tab]+g_panel_height-s(30));else if(w==0x21)scroll_to(g_scrollv[g_tab]-g_panel_height+s(30));}
 return DefWindowProcW(hwnd,msg,w,l);
}
/* Tab contents live inside tall, clipped child windows. Commands go to the viewport, which keeps
   the control IDs and patch engine behavior of earlier releases. */
static LRESULT content_proc(HWND hwnd,UINT msg,WPARAM w,LPARAM l){
 if(msg==WM_CTLCOLORSTATIC)return static_white_bg(w);
 if(msg==WM_COMMAND||msg==WM_MOUSEWHEEL||msg==WM_KEYDOWN)
  return SendMessageW(g_panel,msg,w,l);
 return DefWindowProcW(hwnd,msg,w,l);
}
static void refresh_all(void){int found[TAB_COUNT][GAME_COUNT];memset(found,0,sizeof(found));
 for(int i=0;i<ROW_COUNT;i++){
  PatchRow*r=&rows[i];int old=r->state;int state=detect_row(i);r->state=state;if(r->kind==KIND_CRT&&state==STATE_ON&&old!=STATE_ON)r->selected=r->active;
  if(state!=STATE_MISSING)found[row_tab(r)][r->game-1]=1;
  if(r->status){wchar_t msg[160];row_status_text(r,msg,ARRAY_SIZE(msg));
   if(r->kind==KIND_CRT&&state==STATE_ON)SendMessageW(r->combo,CB_SETCURSEL,r->selected,0);
   SetWindowTextW(r->status,msg);EnableWindow(r->apply,eligible(r,TRUE)&&!g_busy);EnableWindow(r->remove,eligible(r,FALSE)&&!g_busy);if(r->combo)EnableWindow(r->combo,state!=STATE_MISSING&&state!=STATE_UNSUPPORTED);
  }
 }
 for(int t=0;t<TAB_COUNT;t++)for(int g=0;g<GAME_COUNT;g++)if(game_states[t][g])SetWindowTextW(game_states[t][g],found[t][g]?TR(L"Detected",L"検出"):TR(L"Not Found",L"見つかりません"));
 update_bulk_buttons();
}
static void set_scrollbar(void){
 SCROLLINFO sc;RECT rc;int max;
 g_totalheight=s(g_total_logical[g_tab]);
 GetClientRect(g_panel,&rc);g_panel_height=rc.bottom-rc.top;if(g_panel_height<1)g_panel_height=1;
 max=g_totalheight-g_panel_height;if(max<0)max=0;if(g_scrollv[g_tab]>max)g_scrollv[g_tab]=max;
 memset(&sc,0,sizeof(sc));sc.cbSize=sizeof(sc);sc.fMask=SIF_ALL;
 sc.nMin=0;sc.nMax=g_totalheight>0?g_totalheight-1:0;sc.nPage=(UINT)g_panel_height;sc.nPos=g_scrollv[g_tab];
 SetScrollInfo(g_panel,SB_VERT,&sc,TRUE);
}
/* Positions every tab's controls (all tabs, so switching tabs needs no relayout) when the width
   or DPI changes; scrolling only moves the active content window. */
static void scroll_layout(void){
 RECT rc;int width;
 set_scrollbar();
 GetClientRect(g_panel,&rc);/* the scrollbar may change the client width: query after setting it */
 width=rc.right-rc.left;if(width<1)width=1;
 if(width!=g_layout_width||g_dpi!=g_layout_dpi){
  int rwidth=width-s(24);if(rwidth<s(500))rwidth=s(500);
  int xname=s(20),namewidth=rwidth-s(395),xstatus=rwidth-s(365),xapply=rwidth-s(180),xremove=rwidth-s(120),xdetails=rwidth-s(61);
  if(namewidth<s(125))namewidth=s(125);
  for(int t=0;t<TAB_COUNT;t++){
   SetWindowPos(g_content[t],NULLP,0,-g_scrollv[t],width,s(g_total_logical[t]),SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_NOREDRAW);
   if(tab_note_ctl[t])MoveWindow(tab_note_ctl[t],s(14),s(10),rwidth-s(16),s(tab_note_h[t]),FALSE);
   for(int g=0;g<GAME_COUNT;g++){
    if(game_dividers[t][g])MoveWindow(game_dividers[t][g],s(12),s(game_divider_y[t][g]),rwidth-s(14),s(3),FALSE);
    if(game_headers[t][g]){int y=s(game_header_y[t][g]);
     MoveWindow(game_headers[t][g],s(12),y+s(3),rwidth-s(115),s(18),FALSE);
     MoveWindow(game_states[t][g],rwidth-s(95),y+s(3),s(95),s(18),FALSE);
     if(t==0&&game_apply_all[g]){MoveWindow(game_apply_all[g],rwidth-s(218),y+s(29),s(100),s(25),FALSE);MoveWindow(game_remove_all[g],rwidth-s(112),y+s(29),s(104),s(25),FALSE);}
    }
   }
  }
  for(int i=0;i<ROW_COUNT;i++){
   PatchRow*r=&rows[i];int y=s(r->logical_y);
   if(r->combo)MoveWindow(r->combo,xname,y,s(220),s(190),FALSE);
   else MoveWindow(r->label,xname,y+s(4),namewidth,s(18),FALSE);
   MoveWindow(r->status,xstatus,y+s(4),s(179),s(18),FALSE);
   MoveWindow(r->apply,xapply,y,s(55),s(25),FALSE);
   MoveWindow(r->remove,xremove,y,s(55),s(25),FALSE);
   MoveWindow(r->details,xdetails,y,s(57),s(25),FALSE);
  }
  g_layout_width=width;g_layout_dpi=g_dpi;
 }else{
  SetWindowPos(g_content[g_tab],NULLP,0,-g_scrollv[g_tab],0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_NOREDRAW);
 }
 repaint_viewport();
}
static void create_tab(int t){
 int y=8,first=1;HWND c=g_content[t];
 if(tab_notes[t]){tab_note_h[t]=68;tab_note_ctl[t]=ctl(c,L"STATIC",tab_notes[t],SS_LEFT|SS_NOPREFIX,0);y+=tab_note_h[t]+14;}
 for(int game=1;game<=GAME_COUNT;game++){
  int n=game_row_count(t,game);if(!n)continue;
  if(!first){game_divider_y[t][game-1]=y-12;game_dividers[t][game-1]=ctl(c,L"STATIC",L"",SS_ETCHEDHORZ,0);}
  first=0;y+=6;
  game_header_y[t][game-1]=y;
  game_headers[t][game-1]=ctl(c,L"STATIC",game_titles[game-1],SS_LEFT|SS_NOPREFIX,0);
  if(g_font_bold)SendMessageW(game_headers[t][game-1],WM_SETFONT,(WPARAM)g_font_bold,FALSE);
  game_states[t][game-1]=ctl(c,L"STATIC",TR(L"Not Found",L"見つかりません"),SS_LEFT,0);
  if(t==0&&n>=2){
   game_apply_all[game-1]=ctl(c,L"BUTTON",TR(L"Apply All",L"すべて適用"),WS_TABSTOP|BS_PUSHBUTTON,2100+(game-1)*2);
   game_remove_all[game-1]=ctl(c,L"BUTTON",TR(L"Remove All",L"すべて解除"),WS_TABSTOP|BS_PUSHBUTTON,2101+(game-1)*2);
   y+=66;
  }else y+=34;
  for(int i=0;i<ROW_COUNT;i++){PatchRow*r=&rows[i];if(row_tab(r)!=t||r->game!=game)continue;
   r->logical_y=y;
   if(r->kind==KIND_CRT){r->combo=ctl(c,L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST|CBS_HASSTRINGS,1000+i*4+3);
    for(int j=0;j<3;j++)SendMessageW(r->combo,CB_ADDSTRING,0,(LPARAM)shader_labels[j]);SendMessageW(r->combo,CB_SETCURSEL,0,0);}
   else r->label=ctl(c,L"STATIC",r->name,SS_LEFT|SS_NOPREFIX,0);
   r->status=ctl(c,L"STATIC",TR(L"Not Found",L"見つかりません"),SS_LEFT,0);
   r->apply=ctl(c,L"BUTTON",TR(L"Apply",L"適用"),WS_TABSTOP|BS_PUSHBUTTON,1000+i*4);
   r->remove=ctl(c,L"BUTTON",TR(L"Remove",L"解除"),WS_TABSTOP|BS_PUSHBUTTON,1001+i*4);
   r->details=ctl(c,L"BUTTON",TR(L"Details",L"詳細"),WS_TABSTOP|BS_PUSHBUTTON,1002+i*4);
   y+=34;
  }
  y+=24;
 }
 g_total_logical[t]=y+15;
}
static void select_tab(int t){
 if(t<0||t>=TAB_COUNT)return;
 if((int)SendMessageW(g_tabctl,TCM_GETCURSEL,0,0)!=t)SendMessageW(g_tabctl,TCM_SETCURSEL,(WPARAM)t,0);
 if(t!=g_tab){ShowWindow(g_content[t],SW_SHOW);ShowWindow(g_content[g_tab],SW_HIDE);g_tab=t;}
 SetWindowTextW(g_tab_info,tab_infos[t]);SetWindowTextW(g_tab_apply,tab_apply_labels[t]);SetWindowTextW(g_tab_remove,tab_remove_labels[t]);
 scroll_layout();update_bulk_buttons();
}
static void layout_main(void){RECT rc,page;GetClientRect(g_main,&rc);g_client_w=rc.right-rc.left;g_client_h=rc.bottom-rc.top;if(!g_panel)return;
 #ifdef UPM_JP
 int bwl=190;   /* longer Japanese labels ("CRT フィルターをすべて適用") */
#else
 int bwl=150;
#endif
 int margin=s(11),buttons=s(80),footerh=s(42),w=g_client_w,bw=s(bwl);
 int ytab=s(70);
 /* Relocate all top-level controls without painting, then one coalesced redraw. */
 MoveWindow(g_headline,margin,s(10),w-margin*2,s(18),FALSE);
 MoveWindow(g_folder,margin,s(32),w-margin*2-buttons*2-s(12),s(23),FALSE);
 MoveWindow(g_browse,w-margin-buttons*2-s(6),s(31),buttons,s(25),FALSE);
 MoveWindow(g_rescan,w-margin-buttons,s(31),buttons,s(25),FALSE);
 MoveWindow(g_tabctl,margin,ytab,w-margin*2,g_client_h-ytab-footerh,FALSE);
 /* the tab's page area, in main-window coordinates */
 GetClientRect(g_tabctl,&page);SendMessageW(g_tabctl,TCM_ADJUSTRECT,0,(LPARAM)&page);
 page.left+=margin+s(6);page.right+=margin-s(6);page.top+=ytab+s(6);page.bottom+=ytab-s(6);
 MoveWindow(g_tab_info,page.left,page.top+s(5),page.right-page.left-bw*2-s(16),s(20),FALSE);
 MoveWindow(g_tab_apply,page.right-bw*2-s(6),page.top,bw,s(25),FALSE);
 MoveWindow(g_tab_remove,page.right-bw,page.top,bw,s(25),FALSE);
 MoveWindow(g_panel,page.left,page.top+s(33),page.right-page.left,page.bottom-page.top-s(33),FALSE);
 MoveWindow(g_footer,margin,g_client_h-s(30),w-margin*2-s(95),s(20),FALSE);
 MoveWindow(g_close,w-margin-s(88),g_client_h-s(34),s(88),s(25),FALSE);
 g_layout_width=-1;scroll_layout();
 RedrawWindow(g_main,NULLP,NULLP,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
}
static LRESULT main_proc(HWND hwnd,UINT msg,WPARAM w,LPARAM l){
 /* statics on the tab page use the page's white; the rest keep the standard dialog colour */
 if(msg==WM_CTLCOLORSTATIC&&(HWND)l==g_tab_info)return static_white_bg(w);
 if(msg==WM_NOTIFY){const NMHDR*nh=(const NMHDR*)l;if(nh->hwndFrom==g_tabctl&&nh->code==TCN_SELCHANGE){select_tab((int)SendMessageW(g_tabctl,TCM_GETCURSEL,0,0));return 0;}}
 if(msg==WM_CREATE){g_main=hwnd;g_dpi=get_window_dpi();update_ui_font();
  g_headline=ctl(hwnd,L"STATIC",TR(L"Installation Folder  -  Patches are verified by target bytes, not whole-file hashes",L"インストール先フォルダ  -  パッチは対象のバイトで確認します（ファイル全体のハッシュは使いません）"),SS_LEFT,0);
  g_folder=ctl(hwnd,L"EDIT",L"C:\\Games\\UWA",WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL,501);
  g_browse=ctl(hwnd,L"BUTTON",TR(L"Browse...",L"参照..."),WS_TABSTOP,502);
  g_rescan=ctl(hwnd,L"BUTTON",TR(L"Rescan",L"再確認"),WS_TABSTOP,503);
  g_tabctl=ctl(hwnd,L"SysTabControl32",L"",WS_TABSTOP|WS_CLIPSIBLINGS,510);
  for(int i=0;i<TAB_COUNT;i++){TCITEMW it;memset(&it,0,sizeof(it));it.mask=TCIF_TEXT;it.pszText=(LPWSTR)tab_names[i];SendMessageW(g_tabctl,TCM_INSERTITEMW,(WPARAM)i,(LPARAM)&it);}
  g_tab_info=ctl(hwnd,L"STATIC",L"",SS_LEFT|SS_NOPREFIX,0);
  g_tab_apply=ctl(hwnd,L"BUTTON",TR(L"Apply All",L"すべて適用"),WS_TABSTOP,505);
  g_tab_remove=ctl(hwnd,L"BUTTON",TR(L"Remove All",L"すべて解除"),WS_TABSTOP,506);
  g_footer=ctl(hwnd,L"STATIC",TR(L"Ready.",L"準備完了。"),SS_LEFT,0);
  g_close=ctl(hwnd,L"BUTTON",TR(L"Close",L"閉じる"),WS_TABSTOP,504);
  /* WS_EX_COMPOSITED: the viewport and every control inside it are painted bottom-to-top into
     one buffer, which removes the flashing while scrolling. No WS_CLIPCHILDREN here (the
     composited paint already draws children over the background). */
  g_panel=CreateWindowExW(WS_EX_CLIENTEDGE|WS_EX_COMPOSITED,L"UWA_PATCH_SCROLL",L"",WS_CHILD|WS_VISIBLE|WS_VSCROLL,0,0,1,1,hwnd,NULLP,g_instance,NULLP);
  if(!g_panel)return -1;
  for(int t=0;t<TAB_COUNT;t++){
   g_content[t]=CreateWindowExW(0,L"UWA_PATCH_CONTENT",L"",WS_CHILD|(t==0?WS_VISIBLE:0),0,0,1,1,g_panel,NULLP,g_instance,NULLP);
   if(!g_content[t])return -1;
   create_tab(t);
  }
  wcopy(root_dir,ARRAY_SIZE(root_dir),L"C:\\Games\\UWA");
  layout_main();select_tab(0);refresh_all();return 0;
 }
 if(msg==WM_COMMAND){int id=LOWORD(w),event=HIWORD(w);if(event==BN_CLICKED){if(id==502){browse_folder();return 0;}if(id==503){rescan();return 0;}if(id==504){DestroyWindow(hwnd);return 0;}
   if(id==505){bulk_operate(g_tab,0,TRUE);return 0;}
   if(id==506){bulk_operate(g_tab,0,FALSE);return 0;}}
  if(id==501&&event==EN_KILLFOCUS){rescan();return 0;}
 }
 if(msg==WM_GETMINMAXINFO){/* MINMAXINFO.ptMinTrackSize at DWORD offsets 6 and 7. */LONG32*mm=(LONG32*)l;mm[6]=s(860);mm[7]=s(520);return 0;}
 if(msg==WM_SIZE){layout_main();return 0;}
 if(msg==WM_MOUSEWHEEL){return panel_proc(g_panel,msg,w,l);}
 if(msg==WM_DPICHANGED){RECT*rc=(RECT*)l;g_dpi=get_window_dpi();update_ui_font();SetWindowPos(hwnd,NULLP,rc->left,rc->top,rc->right-rc->left,rc->bottom-rc->top,0x4u);layout_main();return 0;}
 if(msg==WM_CLOSE){DestroyWindow(hwnd);return 0;}
 if(msg==WM_DESTROY){if(g_font_owned&&g_font){DeleteObject((HGDIOBJ)g_font);g_font=NULLP;}PostQuitMessage(0);return 0;}
 return DefWindowProcW(hwnd,msg,w,l);
}
void wWinMainCRTStartup(void){WNDCLASSW cls;HWND mainwin;MSG msg;int width,height;
 {INITCOMMONCONTROLSEX ic;ic.dwSize=sizeof(ic);ic.dwICC=ICC_TAB_CLASSES|ICC_STANDARD_CLASSES;InitCommonControlsEx(&ic);}
 init_dpi();g_dpi=get_system_dpi();g_com_initialized=(CoInitializeEx(NULLP,2u)>=0);g_instance=GetModuleHandleW(NULLP);GetModuleFileNameW(NULLP,exe_dir,ARRAY_SIZE(exe_dir));
 for(int i=wlen(exe_dir)-1;i>=0;i--)if(exe_dir[i]==L'\\'){exe_dir[i]=0;break;}
 memset(&cls,0,sizeof(cls));cls.lpfnWndProc=panel_proc;cls.hInstance=g_instance;cls.lpszClassName=L"UWA_PATCH_SCROLL";
 cls.hCursor=LoadCursorW(NULLP,(LPCWSTR)(ULONG_PTR)IDC_ARROW);cls.hbrBackground=(HBRUSH)(ULONG_PTR)(COLOR_WINDOW+1);RegisterClassW(&cls);
 cls.lpfnWndProc=content_proc;cls.lpszClassName=L"UWA_PATCH_CONTENT";RegisterClassW(&cls);
 cls.lpfnWndProc=main_proc;cls.lpszClassName=L"UWA_PATCH_MAIN";cls.hIcon=LoadIconW(g_instance,(LPCWSTR)(ULONG_PTR)1);cls.hbrBackground=(HBRUSH)(ULONG_PTR)(COLOR_BTNFACE+1);RegisterClassW(&cls);
 width=s(940);height=s(720);mainwin=CreateWindowExW(0,L"UWA_PATCH_MAIN",TR(L"UWA Patch Manager v1.0.4 - tamanegi_taro",L"UWA Patch Manager v1.0.4（日本語版） - tamanegi_taro"),WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,100,80,width,height,NULLP,NULLP,g_instance,NULLP);
 if(!mainwin){MessageBoxW(NULLP,TR(L"Failed to open UWA Patch Manager.",L"UWA Patch Manager を開けませんでした。"),TR(L"Startup Error",L"起動エラー"),MB_OK|MB_ICONERROR);ExitProcess(1);}
 ShowWindow(mainwin,SW_SHOWNORMAL);UpdateWindow(mainwin);
 while(GetMessageW(&msg,NULLP,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}if(g_com_initialized)CoUninitialize();ExitProcess((UINT)msg.wParam);
}
#endif /* UPM_ENGINE_ONLY */
