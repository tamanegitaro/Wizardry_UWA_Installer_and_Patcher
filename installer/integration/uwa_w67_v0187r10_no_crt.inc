/*
 * UWA installer v0.8 - Wizardry 6/7 install core for the existing no-CRT
 * uwa_installer_prototype_v0.7(1).c.
 *
 * Assumptions supplied by v0.7 before this include:
 *   wchar_t, BYTE, WORD, UINT, DWORD32, BOOL, LONG32, LONG_PTR, HANDLE, HWND
 *   LPCWSTR, LPWSTR, LPVOID, LPCVOID
 *   TRUE/FALSE, MessageBoxW, GetFileAttributesW
 *   wlen(), wcopy(), wappend(), weq_i_ascii(), g_disc_root
 *
 * Add the API declarations/structs in v07_to_v08_integration.txt before this
 * include. This code deliberately uses Win32 only (no CRT).
 */

#ifndef UWA_W67_CORE_INCLUDED
#define UWA_W67_CORE_INCLUDED 1

#define UWA_PATH_CAP 1024
#define UWA_HDR_MAX  1024
#define UWA_BAT_MAX  16384

static wchar_t g_uwa_root[UWA_PATH_CAP] = L"C:\\Games\\UWA";
static wchar_t g_uwa_game_root[UWA_PATH_CAP] = L"C:\\Games\\UWA\\Drive";

static void uwa_memcpy8(BYTE *d,const BYTE *s,unsigned n){ while(n--) *d++=*s++; }
static int uwa_memeq8(const BYTE *a,const BYTE *b,unsigned n){ while(n--){ if(*a++!=*b++) return 0; } return 1; }
static wchar_t uwa_upper_w(wchar_t c){ return (c>=L'a'&&c<=L'z')?(wchar_t)(c-(L'a'-L'A')):c; }
static char uwa_upper_a(char c){ return (c>='a'&&c<='z')?(char)(c-('a'-'A')):c; }

static BOOL uwa_path_exists_file(const wchar_t *p){
    DWORD32 a=GetFileAttributesW(p);
    return a!=INVALID_FILE_ATTRIBUTES && !(a&FILE_ATTRIBUTE_DIRECTORY);
}
static BOOL uwa_path_exists_dir(const wchar_t *p){
    DWORD32 a=GetFileAttributesW(p);
    return a!=INVALID_FILE_ATTRIBUTES && (a&FILE_ATTRIBUTE_DIRECTORY);
}
static void uwa_join(wchar_t *out,int cap,const wchar_t *a,const wchar_t *b){
    int n;
    wcopy(out,cap,a); n=wlen(out);
    if(n>0 && out[n-1]!=L'\\' && out[n-1]!=L'/') wappend(out,cap,L"\\");
    wappend(out,cap,b);
}
static BOOL uwa_ensure_dir_tree(const wchar_t *path){
    wchar_t tmp[UWA_PATH_CAP]; int i,n;
    wcopy(tmp,UWA_PATH_CAP,path); n=wlen(tmp);
    for(i=3;i<=n;i++){
        if(tmp[i]==L'\\' || tmp[i]==0){
            wchar_t save=tmp[i]; tmp[i]=0;
            if(!uwa_path_exists_dir(tmp)){
                if(!CreateDirectoryW(tmp,(LPVOID)0) && !uwa_path_exists_dir(tmp)){ tmp[i]=save; return FALSE; }
            }
            tmp[i]=save;
        }
    }
    if(!uwa_path_exists_dir(tmp)){
        if(!CreateDirectoryW(tmp,(LPVOID)0) && !uwa_path_exists_dir(tmp)) return FALSE;
    }
    return TRUE;
}
static BOOL uwa_is_dot_name(const wchar_t *n){
    return n && n[0]==L'.' && (n[1]==0 || (n[1]==L'.'&&n[2]==0));
}
static BOOL uwa_name_eq_i(const wchar_t *a,const wchar_t *b){
    int i=0; if(!a||!b) return FALSE;
    while(a[i]&&b[i]){ if(uwa_upper_w(a[i])!=uwa_upper_w(b[i])) return FALSE; ++i; }
    return a[i]==b[i];
}
static BOOL uwa_name_starts_i(const wchar_t *a,const wchar_t *p){
    int i=0; if(!a||!p) return FALSE;
    while(p[i]){ if(!a[i]||uwa_upper_w(a[i])!=uwa_upper_w(p[i])) return FALSE; ++i; }
    return TRUE;
}

/* Character/save ownership: these are never overwritten on reinstall and never
 * deleted on uninstall. PCFILE.DBS is seeded only when missing. SAVEGAME* is
 * never installed from the CD even if a particular disc variant contains one. */
static BOOL uwa_is_pcfile(const wchar_t *name){ return uwa_name_eq_i(name,L"PCFILE.DBS"); }
static BOOL uwa_is_savegame(const wchar_t *name){ return uwa_name_starts_i(name,L"SAVEGAME"); }

static BOOL uwa_copy_tree_preserving_users(const wchar_t *src,const wchar_t *dst){
    wchar_t pat[UWA_PATH_CAP],sp[UWA_PATH_CAP],dp[UWA_PATH_CAP];
    WIN32_FIND_DATAW fd; HANDLE h;
    if(!uwa_ensure_dir_tree(dst)) return FALSE;
    uwa_join(pat,UWA_PATH_CAP,src,L"*");
    h=FindFirstFileW(pat,&fd); if(h==INVALID_HANDLE_VALUE) return FALSE;
    do {
        if(uwa_is_dot_name(fd.cFileName)) continue;
        uwa_join(sp,UWA_PATH_CAP,src,fd.cFileName);
        uwa_join(dp,UWA_PATH_CAP,dst,fd.cFileName);
        if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){
            if(!uwa_copy_tree_preserving_users(sp,dp)){ FindClose(h); return FALSE; }
        } else {
            if(uwa_is_savegame(fd.cFileName)) continue;
            if(uwa_is_pcfile(fd.cFileName) && uwa_path_exists_file(dp)) continue;
            if(!CopyFileW(sp,dp,FALSE)){ FindClose(h); return FALSE; }
            SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL); /* CD files can inherit read-only */
        }
    } while(FindNextFileW(h,&fd));
    FindClose(h); return TRUE;
}

static BOOL uwa_remove_managed_tree_preserving_users(const wchar_t *src,const wchar_t *dst){
    wchar_t pat[UWA_PATH_CAP],sp[UWA_PATH_CAP],dp[UWA_PATH_CAP];
    WIN32_FIND_DATAW fd; HANDLE h;
    uwa_join(pat,UWA_PATH_CAP,src,L"*");
    h=FindFirstFileW(pat,&fd);
    if(h==INVALID_HANDLE_VALUE) return TRUE;
    do {
        if(uwa_is_dot_name(fd.cFileName)) continue;
        uwa_join(sp,UWA_PATH_CAP,src,fd.cFileName);
        uwa_join(dp,UWA_PATH_CAP,dst,fd.cFileName);
        if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){
            if(!uwa_remove_managed_tree_preserving_users(sp,dp)){ FindClose(h); return FALSE; }
            RemoveDirectoryW(dp); /* intentionally fails if user/unrelated files remain */
        } else {
            if(uwa_is_savegame(fd.cFileName) || uwa_is_pcfile(fd.cFileName)) continue;
            if(uwa_path_exists_file(dp)){ SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL); if(!DeleteFileW(dp)){ FindClose(h); return FALSE; } }
        }
    } while(FindNextFileW(h,&fd));
    FindClose(h); return TRUE;
}

/* Minimal no-CRT SHA-256. */
typedef struct { unsigned h[8]; unsigned long long bits; BYTE block[64]; unsigned used; } UWA_SHA256;
static unsigned uwa_ror(unsigned x,unsigned n){ return (x>>n)|(x<<(32-n)); }
static unsigned uwa_be32(const BYTE *p){ return ((unsigned)p[0]<<24)|((unsigned)p[1]<<16)|((unsigned)p[2]<<8)|(unsigned)p[3]; }
static void uwa_putbe32(BYTE *p,unsigned x){ p[0]=(BYTE)(x>>24);p[1]=(BYTE)(x>>16);p[2]=(BYTE)(x>>8);p[3]=(BYTE)x; }
static void uwa_sha_xform(UWA_SHA256 *c,const BYTE b[64]){
    static const unsigned k[64]={
      0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
      0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
      0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
      0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
      0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
      0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
      0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
      0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u};
    unsigned w[64],a,bb,cc,d,e,f,g,h,t1,t2,i;
    for(i=0;i<16;i++)w[i]=uwa_be32(b+4*i);
    for(i=16;i<64;i++){unsigned s0=uwa_ror(w[i-15],7)^uwa_ror(w[i-15],18)^(w[i-15]>>3);unsigned s1=uwa_ror(w[i-2],17)^uwa_ror(w[i-2],19)^(w[i-2]>>10);w[i]=w[i-16]+s0+w[i-7]+s1;}
    a=c->h[0];bb=c->h[1];cc=c->h[2];d=c->h[3];e=c->h[4];f=c->h[5];g=c->h[6];h=c->h[7];
    for(i=0;i<64;i++){unsigned S1=uwa_ror(e,6)^uwa_ror(e,11)^uwa_ror(e,25);unsigned ch=(e&f)^((~e)&g);unsigned S0=uwa_ror(a,2)^uwa_ror(a,13)^uwa_ror(a,22);unsigned maj=(a&bb)^(a&cc)^(bb&cc);t1=h+S1+ch+k[i]+w[i];t2=S0+maj;h=g;g=f;f=e;e=d+t1;d=cc;cc=bb;bb=a;a=t1+t2;}
    c->h[0]+=a;c->h[1]+=bb;c->h[2]+=cc;c->h[3]+=d;c->h[4]+=e;c->h[5]+=f;c->h[6]+=g;c->h[7]+=h;
}
static void uwa_sha_init(UWA_SHA256 *c){static const unsigned v[8]={0x6a09e667u,0xbb67ae85u,0x3c6ef372u,0xa54ff53au,0x510e527fu,0x9b05688cu,0x1f83d9abu,0x5be0cd19u};unsigned i;for(i=0;i<8;i++)c->h[i]=v[i];c->bits=0;c->used=0;}
static void uwa_sha_update(UWA_SHA256 *c,const BYTE *p,unsigned n){c->bits+=(unsigned long long)n*8u;while(n){unsigned t=64-c->used;if(t>n)t=n;uwa_memcpy8(c->block+c->used,p,t);c->used+=t;p+=t;n-=t;if(c->used==64){uwa_sha_xform(c,c->block);c->used=0;}}}
static void uwa_sha_final(UWA_SHA256 *c,BYTE out[32]){unsigned i;c->block[c->used++]=0x80;if(c->used>56){while(c->used<64)c->block[c->used++]=0;uwa_sha_xform(c,c->block);c->used=0;}while(c->used<56)c->block[c->used++]=0;for(i=0;i<8;i++)c->block[63-i]=(BYTE)(c->bits>>(8*i));uwa_sha_xform(c,c->block);for(i=0;i<8;i++)uwa_putbe32(out+4*i,c->h[i]);}
static void uwa_sha256_mem(const BYTE *p,unsigned n,BYTE out[32]){UWA_SHA256 c;uwa_sha_init(&c);uwa_sha_update(&c,p,n);uwa_sha_final(&c,out);}
static int uwa_hexn(char c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-'a'+10;if(c>='A'&&c<='F')return c-'A'+10;return -1;}
static BOOL uwa_digest_is(const BYTE d[32],const char *hex){int i;for(i=0;i<32;i++){int a=uwa_hexn(hex[i*2]),b=uwa_hexn(hex[i*2+1]);if(a<0||b<0||d[i]!=(BYTE)((a<<4)|b))return FALSE;}return hex[64]==0;}

#define UWA_HDR_PATCHED 1
#define UWA_HDR_ALREADY 2
#define UWA_HDR_FAIL    0
static BOOL uwa_verified_hdr_pre_file(int game,const wchar_t *path){
    static const char w6pre[]="04eeb8b38bf969bda4a16c648d3544558f66049cd790259babc7ffbaa472add7";
    static const char w7pre[]="9c5e480922c79987ed820674357bd4b4fefe72edb5b36b945dbc5618874b434a";
    BYTE buf[UWA_HDR_MAX],dig[32]; DWORD32 got=0,size,need; HANDLE h;
    const char *pre;
    if(game==6){pre=w6pre;need=414;}
    else if(game==7){pre=w7pre;need=844;}
    else return FALSE;
    h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,(LPVOID)0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
    if(h==INVALID_HANDLE_VALUE)return FALSE;
    size=GetFileSize(h,(DWORD32*)0);
    if(size!=need){CloseHandle(h);return FALSE;}
    if(!ReadFile(h,buf,size,&got,(LPVOID)0)||got!=size){CloseHandle(h);return FALSE;}
    CloseHandle(h);
    uwa_sha256_mem(buf,size,dig);
    return uwa_digest_is(dig,pre);
}

static int uwa_patch_hdr_win32(int game,const wchar_t *path){
    static const char w6pre[]="04eeb8b38bf969bda4a16c648d3544558f66049cd790259babc7ffbaa472add7";
    static const char w6post[]="d7422139edeed732d16d61c499d98f9b54b84b982447c43ba4c5bdb9ef2d59fe";
    static const char w7pre[]="9c5e480922c79987ed820674357bd4b4fefe72edb5b36b945dbc5618874b434a";
    static const char w7post[]="a4ac9d6a94bf2b2da23cf3381942295d99c9fb54f3537cd18256fe212e61b240";
    static const BYTE w6bef[1]={0x05},w6aft[1]={0x00};
    static const BYTE w7bef[6]={0,0,0,0,0,0},w7aft[6]={0x20,0x02,0x20,0x02,0x04,0x04};
    BYTE buf[UWA_HDR_MAX],dig[32]; DWORD32 got=0,wrote=0,size,off,patchn; HANDLE h;
    const char *pre,*post; const BYTE *bef,*aft; unsigned need;
    if(game==6){pre=w6pre;post=w6post;need=414;off=0x198;patchn=1;bef=w6bef;aft=w6aft;}
    else if(game==7){pre=w7pre;post=w7post;need=844;off=0x33e;patchn=6;bef=w7bef;aft=w7aft;}
    else return UWA_HDR_FAIL;
    h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,(LPVOID)0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
    if(h==INVALID_HANDLE_VALUE)return UWA_HDR_FAIL;
    size=GetFileSize(h,(DWORD32*)0); if(size!=need){CloseHandle(h);return UWA_HDR_FAIL;}
    if(!ReadFile(h,buf,size,&got,(LPVOID)0)||got!=size){CloseHandle(h);return UWA_HDR_FAIL;}
    uwa_sha256_mem(buf,size,dig);
    if(uwa_digest_is(dig,post)){CloseHandle(h);return UWA_HDR_ALREADY;}
    if(!uwa_digest_is(dig,pre)||!uwa_memeq8(buf+off,bef,patchn)){CloseHandle(h);return UWA_HDR_FAIL;}
    if(SetFilePointer(h,(LONG32)off,(LONG32*)0,FILE_BEGIN)==INVALID_SET_FILE_POINTER){CloseHandle(h);return UWA_HDR_FAIL;}
    wrote=0;
    if(!WriteFile(h,aft,patchn,&wrote,(LPVOID)0)||wrote!=patchn){
        SetFilePointer(h,(LONG32)off,(LONG32*)0,FILE_BEGIN); wrote=0; WriteFile(h,bef,patchn,&wrote,(LPVOID)0); FlushFileBuffers(h); CloseHandle(h); return UWA_HDR_FAIL;
    }
    if(!FlushFileBuffers(h)){CloseHandle(h);return UWA_HDR_FAIL;}
    if(SetFilePointer(h,0,(LONG32*)0,FILE_BEGIN)==INVALID_SET_FILE_POINTER){CloseHandle(h);return UWA_HDR_FAIL;}
    got=0;
    if(!ReadFile(h,buf,size,&got,(LPVOID)0)||got!=size){CloseHandle(h);return UWA_HDR_FAIL;}
    uwa_sha256_mem(buf,size,dig);
    if(!uwa_digest_is(dig,post)){
        SetFilePointer(h,(LONG32)off,(LONG32*)0,FILE_BEGIN); wrote=0; WriteFile(h,bef,patchn,&wrote,(LPVOID)0); FlushFileBuffers(h); CloseHandle(h); return UWA_HDR_FAIL;
    }
    CloseHandle(h);return UWA_HDR_PATCHED;
}
static BOOL uwa_append_exit_to_bat(const wchar_t *path){
    BYTE buf[UWA_BAT_MAX]; DWORD32 got=0,wrote=0,size,i,end,line; HANDLE h; BOOL hadCtrlZ=FALSE;
    static const BYTE add[]={13,10,'E','X','I','T',13,10};
    h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,(LPVOID)0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,(HANDLE)0);
    if(h==INVALID_HANDLE_VALUE)return FALSE;
    size=GetFileSize(h,(DWORD32*)0); if(size>=UWA_BAT_MAX-16){CloseHandle(h);return FALSE;}
    if(size && (!ReadFile(h,buf,size,&got,(LPVOID)0)||got!=size)){CloseHandle(h);return FALSE;}
    end=size;
    while(end && (buf[end-1]==' '||buf[end-1]=='\t'||buf[end-1]=='\r'||buf[end-1]=='\n'))end--;
    if(end && buf[end-1]==0x1a){hadCtrlZ=TRUE;end--;while(end&&(buf[end-1]==' '||buf[end-1]=='\t'||buf[end-1]=='\r'||buf[end-1]=='\n'))end--;}
    line=end;while(line&&buf[line-1]!='\r'&&buf[line-1]!='\n')line--;
    i=line;while(i<end&&(buf[i]==' '||buf[i]=='\t'))i++;
    if(end-i==4 && uwa_upper_a((char)buf[i])=='E'&&uwa_upper_a((char)buf[i+1])=='X'&&uwa_upper_a((char)buf[i+2])=='I'&&uwa_upper_a((char)buf[i+3])=='T'){CloseHandle(h);return TRUE;}
    if(end+sizeof(add)+(hadCtrlZ?1:0)>=UWA_BAT_MAX){CloseHandle(h);return FALSE;}
    if(end && buf[end-1]!='\n'&&buf[end-1]!='\r'){buf[end++]=13;buf[end++]=10;}
    /* add[] starts with CRLF; avoid double blank line after the explicit newline */
    if(end>=2 && buf[end-2]==13 && buf[end-1]==10){unsigned j;for(j=2;j<sizeof(add);j++)buf[end++]=add[j];}
    else {unsigned j;for(j=0;j<sizeof(add);j++)buf[end++]=add[j];}
    if(hadCtrlZ)buf[end++]=0x1a;
    if(SetFilePointer(h,0,(LONG32*)0,FILE_BEGIN)==INVALID_SET_FILE_POINTER){CloseHandle(h);return FALSE;}
    if(!WriteFile(h,buf,end,&wrote,(LPVOID)0)||wrote!=end){CloseHandle(h);return FALSE;}
    if(!SetEndOfFile(h)){CloseHandle(h);return FALSE;}
    FlushFileBuffers(h);CloseHandle(h);return TRUE;
}

static void uwa_w67_paths(int game,wchar_t *src,wchar_t *dst,wchar_t *hdr,wchar_t *bat,wchar_t *key){
    const wchar_t *dir=(game==6)?L"BANE":L"DSAVANT";
    const wchar_t *batname=(game==6)?L"PLAYBANE.BAT":L"WIZARDRY.BAT";
    uwa_join(src,UWA_PATH_CAP,g_disc_root,dir);
    uwa_join(dst,UWA_PATH_CAP,g_uwa_game_root,dir);
    uwa_join(hdr,UWA_PATH_CAP,dst,L"SCENARIO.HDR");
    uwa_join(bat,UWA_PATH_CAP,dst,batname);
    uwa_join(key,UWA_PATH_CAP,dst,batname);
}

static void uwa_w67_shared_pif_paths(int game,wchar_t *srcpif,wchar_t *dstpif){
    wchar_t srcw15[UWA_PATH_CAP],dstw15[UWA_PATH_CAP],name[32];
    uwa_join(srcw15,UWA_PATH_CAP,g_disc_root,L"WIZARD15");
    uwa_join(dstw15,UWA_PATH_CAP,g_uwa_game_root,L"WIZARD15");
    wcopy(name,32,L"WIZARDRY ");wappend_char(name,32,(wchar_t)(L'0'+game));wappend(name,32,L".PIF");
    uwa_join(srcpif,UWA_PATH_CAP,srcw15,name);
    uwa_join(dstpif,UWA_PATH_CAP,dstw15,name);
}
static BOOL uwa_w67_copy_shared_pif(int game){
    wchar_t sp[UWA_PATH_CAP],dp[UWA_PATH_CAP],dstw15[UWA_PATH_CAP];
    uwa_w67_shared_pif_paths(game,sp,dp);
    uwa_join(dstw15,UWA_PATH_CAP,g_uwa_game_root,L"WIZARD15");
    if(!uwa_ensure_dir_tree(dstw15))return FALSE;
    if(!CopyFileW(sp,dp,FALSE))return FALSE;
    SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);
    return TRUE;
}
static BOOL uwa_w67_delete_shared_pif(int game){
    wchar_t sp[UWA_PATH_CAP],dp[UWA_PATH_CAP];
    uwa_w67_shared_pif_paths(game,sp,dp);
    if(uwa_path_exists_file(dp)){SetFileAttributesW(dp,FILE_ATTRIBUTE_NORMAL);if(!DeleteFileW(dp))return FALSE;}
    return TRUE;
}

static BOOL uwa_w67_source_preflight(HWND owner,int game){
    wchar_t src[UWA_PATH_CAP],dst[UWA_PATH_CAP],hdr[UWA_PATH_CAP],bat[UWA_PATH_CAP],key[UWA_PATH_CAP];
    wchar_t srchdr[UWA_PATH_CAP],srcbat[UWA_PATH_CAP],srcpif[UWA_PATH_CAP],dstpif[UWA_PATH_CAP];
    const wchar_t *batname=(game==6)?L"PLAYBANE.BAT":L"WIZARDRY.BAT";
    if(game!=6&&game!=7)return FALSE;
    uwa_w67_paths(game,src,dst,hdr,bat,key);
    if(!uwa_path_exists_dir(src)){
        MessageBoxW(owner,L"The required game directory was not found on the UWA CD.",L"Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    uwa_join(srchdr,UWA_PATH_CAP,src,L"SCENARIO.HDR");
    uwa_join(srcbat,UWA_PATH_CAP,src,batname);
    uwa_w67_shared_pif_paths(game,srcpif,dstpif);
    if(!uwa_path_exists_file(srcpif)){
        MessageBoxW(owner,L"The required WIZARD15 PIF file was not found on the UWA CD.",L"Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    if(!uwa_path_exists_file(srcbat)){
        MessageBoxW(owner,L"The required launch BAT file was not found on the UWA CD.",L"Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    if(!uwa_verified_hdr_pre_file(game,srchdr)){
        MessageBoxW(owner,L"The UWA CD SCENARIO.HDR does not match the verified source build. No installed files were changed.",L"Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    return TRUE;
}
static BOOL uwa_confirm_w67_install(HWND owner,int game){
    wchar_t src[UWA_PATH_CAP],dst[UWA_PATH_CAP],hdr[UWA_PATH_CAP],bat[UWA_PATH_CAP],key[UWA_PATH_CAP];
    int answer;
    if(!uwa_w67_source_preflight(owner,game))return FALSE;
    uwa_w67_paths(game,src,dst,hdr,bat,key);
    if(uwa_path_exists_file(key)){
        answer=MessageBoxW(owner,
          game==6?L"Wizardry 6 is already installed. Reinstall the managed game files?\r\n\r\nSaved games and characters will be preserved.":L"Wizardry 7 is already installed. Reinstall the managed game files?\r\n\r\nSaved games and characters will be preserved.",
          L"The Ultimate Wizardry Archives Installer",MB_YESNO|MB_ICONQUESTION);
        if(answer!=IDYES)return FALSE;
    }
    return TRUE;
}
static BOOL uwa_install_w67_after_confirm(HWND owner,int game){
    wchar_t src[UWA_PATH_CAP],dst[UWA_PATH_CAP],hdr[UWA_PATH_CAP],bat[UWA_PATH_CAP],key[UWA_PATH_CAP];
    /* Recheck the verified CD source immediately before mutation. */
    if(!uwa_w67_source_preflight(owner,game))return FALSE;
    uwa_w67_paths(game,src,dst,hdr,bat,key);
    if(!uwa_ensure_dir_tree(g_uwa_root)||!uwa_ensure_dir_tree(g_uwa_game_root)||!uwa_copy_tree_preserving_users(src,dst)){
        MessageBoxW(owner,L"The game files could not be copied.",L"Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    if(!uwa_w67_copy_shared_pif(game)){
        MessageBoxW(owner,L"The Wizardry 6/7 WIZARD15 PIF file could not be copied.",L"Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    if(!uwa_append_exit_to_bat(bat)){
        MessageBoxW(owner,L"The game launch BAT file could not be patched with EXIT.",L"Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    if(uwa_patch_hdr_win32(game,hdr)==UWA_HDR_FAIL){
        MessageBoxW(owner,L"SCENARIO.HDR does not match the verified UWA source, or post-patch verification failed. The installer refused to apply an unsafe patch.",L"Installation Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    return TRUE;
}

static BOOL uwa_uninstall_w67(HWND owner,int game){
    wchar_t src[UWA_PATH_CAP],dst[UWA_PATH_CAP],hdr[UWA_PATH_CAP],bat[UWA_PATH_CAP],key[UWA_PATH_CAP];
    int answer;
    uwa_w67_paths(game,src,dst,hdr,bat,key);
    if(!uwa_path_exists_file(key)){
        MessageBoxW(owner,L"This game does not appear to be installed.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONINFORMATION);return TRUE;
    }
    answer=MessageBoxW(owner,
      game==6?L"Uninstall Wizardry 6?\r\n\r\nSaved games, characters, and unrelated files will be kept.":L"Uninstall Wizardry 7?\r\n\r\nSaved games, characters, and unrelated files will be kept.",
      L"The Ultimate Wizardry Archives Installer",MB_YESNO|MB_ICONQUESTION);
    if(answer!=IDYES)return FALSE;
    if(!uwa_remove_managed_tree_preserving_users(src,dst)){
        MessageBoxW(owner,L"Some installer-managed files could not be removed. Saved games and unrelated files were not intentionally touched.",L"Uninstall Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    RemoveDirectoryW(dst); /* succeeds only if no preserved/user files remain */
    if(!uwa_w67_delete_shared_pif(game)){
        MessageBoxW(owner,L"The shared WIZARD15 PIF file could not be removed.",L"Uninstall Error",MB_OK|MB_ICONERROR);return FALSE;
    }
    MessageBoxW(owner,L"Uninstallation Complete. Saved games and characters were preserved.",L"The Ultimate Wizardry Archives Installer",MB_OK|MB_ICONINFORMATION);
    return TRUE;
}

#endif /* UWA_W67_CORE_INCLUDED */
