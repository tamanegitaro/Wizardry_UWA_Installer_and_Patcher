/* v0.18.7r13 - independent temporary working directories.  The media next
 * to the installer is read-only input.  Only GetTempPathW is used for scratch.
 * A failed TEMP lookup is fatal; never fall back to Files/ or the current dir.
 */
#ifndef UWA_TEMP_WORK_V0187R13_INC
#define UWA_TEMP_WORK_V0187R13_INC 1
typedef DWORD32 (*UWA_GETTEMPPATHW)(DWORD32,LPWSTR);
typedef UINT (*UWA_GETTEMPFILENAMEW)(LPCWSTR,LPCWSTR,UINT,LPWSTR);

/* GetTempFileNameW atomically reserves a unique name as an empty file.  Turn
 * that reservation into a directory and retry on the rare naming race.  The
 * returned directory is owned by this invocation, never reused or predeleted. */
static BOOL uwa_temp_make_owned_dir(wchar_t *out,int cap){
    wchar_t base[UWA_PATH_CAP],candidate[UWA_PATH_CAP];DWORD32 n;int attempt;
    HMODULE k=GetModuleHandleW(L"KERNEL32.dll");
    UWA_GETTEMPPATHW temp_path;
    UWA_GETTEMPFILENAMEW temp_file;
    if(!out||cap<MAX_PATH||!k)return FALSE;
    temp_path=(UWA_GETTEMPPATHW)GetProcAddress(k,"GetTempPathW");
    temp_file=(UWA_GETTEMPFILENAMEW)GetProcAddress(k,"GetTempFileNameW");
    if(!temp_path||!temp_file)return FALSE;
    out[0]=0;
    n=temp_path(UWA_PATH_CAP,base);
    if(n==0u||n>=UWA_PATH_CAP||n>MAX_PATH-18u)return FALSE;
    for(attempt=0;attempt<8;attempt++){
        candidate[0]=0;
        if(!temp_file(base,L"UWA",0,candidate))return FALSE;
        if(!DeleteFileW(candidate))return FALSE;
        if(CreateDirectoryW(candidate,(LPVOID)0)){
            wcopy(out,cap,candidate);return TRUE;
        }
    }
    return FALSE;
}
#endif
