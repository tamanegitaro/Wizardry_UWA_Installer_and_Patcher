/* Native engine test: runs the real patch_manager.c engine (CRT filter and CGA mode) on Linux
   against a synthetic UWA folder. The Win32 file API used by the engine is
   provided below on top of POSIX.
   build: clang -D__declspec(x)= -DUPM_ENGINE_ONLY -fshort-wchar -std=gnu11 tests/engine_test.c
   run:   engine_test <Release dir> <work dir> <conf fixtures dir>  */
#include "../src/patch_manager.c"
#include <stdio.h>
#include <stdlib.h>
char*strstr(const char*,const char*);char*strchr(const char*,int);int strcmp(const char*,const char*);int strncmp(const char*,const char*,unsigned long);
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <glob.h>

static void u8(const wchar_t*w,char*o){int n=0;for(;*w;w++){unsigned c=*w;if(c=='\\')c='/';if(c<0x80)o[n++]=(char)c;else{o[n++]=(char)(0xC0|(c>>6));o[n++]=(char)(0x80|(c&63));}}o[n]=0;}
static void w16(const char*s,wchar_t*o){int n=0;while(*s)o[n++]=(wchar_t)(unsigned char)*s++;o[n]=0;}
HANDLE GetProcessHeap(void){return (HANDLE)1;}
void*HeapAlloc(HANDLE h,DWORD32 f,SIZE_T n){(void)h;(void)f;return calloc(1,n);}
BOOL HeapFree(HANDLE h,DWORD32 f,void*p){(void)h;(void)f;free(p);return 1;}
HANDLE CreateFileW(LPCWSTR p,DWORD32 acc,DWORD32 sh,LPVOID sa,DWORD32 disp,DWORD32 fl,HANDLE t){char b[4096];int fd;(void)sh;(void)sa;(void)fl;(void)t;u8(p,b);
 if(disp==CREATE_ALWAYS)fd=open(b,O_WRONLY|O_CREAT|O_TRUNC,0644);else fd=open(b,(acc&FILE_WRITE)?O_RDWR:O_RDONLY);
 if(fd<0)return INVALID_HANDLE_VALUE;{struct stat st;fstat(fd,&st);if(S_ISDIR(st.st_mode)){close(fd);return INVALID_HANDLE_VALUE;}}return (HANDLE)(long)(fd+1);}
BOOL ReadFile(HANDLE h,LPVOID p,DWORD32 n,DWORD32*got,LPVOID o){(void)o;long r=read((int)(long)h-1,p,n);if(r<0)return 0;*got=(DWORD32)r;return 1;}
BOOL WriteFile(HANDLE h,LPCVOID p,DWORD32 n,DWORD32*got,LPVOID o){(void)o;long r=write((int)(long)h-1,p,n);if(r<0)return 0;*got=(DWORD32)r;return 1;}
DWORD32 GetFileSize(HANDLE h,DWORD32*hi){struct stat st;(void)hi;if(fstat((int)(long)h-1,&st))return FA_INVALID;return (DWORD32)st.st_size;}
BOOL CloseHandle(HANDLE h){return close((int)(long)h-1)==0;}
BOOL FlushFileBuffers(HANDLE h){(void)h;return 1;}
BOOL CopyFileW(LPCWSTR a,LPCWSTR b,BOOL fail){char x[4096],y[4096];FILE*i,*o;char buf[65536];size_t n;u8(a,x);u8(b,y);if(fail&&access(y,F_OK)==0)return 0;
 i=fopen(x,"rb");if(!i)return 0;o=fopen(y,"wb");if(!o){fclose(i);return 0;}while((n=fread(buf,1,sizeof buf,i))>0)fwrite(buf,1,n,o);fclose(i);fclose(o);return 1;}
BOOL CreateDirectoryW(LPCWSTR p,LPVOID sa){char b[4096];(void)sa;u8(p,b);return mkdir(b,0755)==0;}
BOOL RemoveDirectoryW(LPCWSTR p){char b[4096];u8(p,b);return rmdir(b)==0;}
DWORD32 GetFileAttributesW(LPCWSTR p){char b[4096];struct stat st;u8(p,b);if(stat(b,&st))return FA_INVALID;return S_ISDIR(st.st_mode)?FA_DIRECTORY:0x80u;}
BOOL DeleteFileW(LPCWSTR p){char b[4096];u8(p,b);return unlink(b)==0;}
BOOL MoveFileExW(LPCWSTR a,LPCWSTR b,DWORD32 f){char x[4096],y[4096];(void)f;u8(a,x);u8(b,y);return rename(x,y)==0;}
UINT GetTempFileNameW(LPCWSTR dir,LPCWSTR pre,UINT u,LPWSTR out){static int k=0;char b[4096],t[4200];(void)pre;(void)u;u8(dir,b);snprintf(t,sizeof t,"%s\\UPM%04d.tmp",b,++k);
 for(char*c=t;*c;c++)if(*c=='/')*c='\\';w16(t,out);{char z[4200];u8(out,z);FILE*f=fopen(z,"wb");if(f)fclose(f);}return 1;}

typedef struct {glob_t g;size_t i;} FindH;
static void fill(FindH*f,WIN32_FIND_DATAW*d){const char*p=f->g.gl_pathv[f->i];const char*b=p;struct stat st;memset(d,0,sizeof *d);for(const char*c=p;*c;c++)if(*c=='/')b=c+1;w16(b,d->cFileName);if(!stat(p,&st)&&S_ISDIR(st.st_mode))d->dwFileAttributes=FA_DIRECTORY;}
HANDLE FindFirstFileW(LPCWSTR pat,WIN32_FIND_DATAW*d){char b[4096];FindH*f=calloc(1,sizeof *f);u8(pat,b);if(glob(b,0,NULL,&f->g)||!f->g.gl_pathc){free(f);return INVALID_HANDLE_VALUE;}fill(f,d);return f;}
BOOL FindNextFileW(HANDLE h,WIN32_FIND_DATAW*d){FindH*f=h;if(++f->i>=f->g.gl_pathc)return 0;fill(f,d);return 1;}
BOOL FindClose(HANDLE h){FindH*f=h;globfree(&f->g);free(f);return 1;}
static int fails=0,checks=0;
static void check(int ok,const char*why){checks++;if(!ok){fails++;printf("FAIL: %s\n",why);}}
static char*slurp(const char*p,long*n){FILE*f=fopen(p,"rb");char*b;if(!f){*n=-1;return NULL;}fseek(f,0,2);*n=ftell(f);fseek(f,0,0);b=malloc(*n+1);if(fread(b,1,*n,f)!=(size_t)*n){fclose(f);*n=-1;return NULL;}b[*n]=0;fclose(f);return b;}
static void put(const char*p,const void*d,long n){FILE*f=fopen(p,"wb");fwrite(d,1,n,f);fclose(f);}
static void sh(const char*c){if(system(c)){}}
static int exists(const char*p){return access(p,F_OK)==0;}
static int row_of(int kind,int game){for(int i=0;i<ROW_COUNT;i++)if(rows[i].kind==kind&&rows[i].game==game)return i;return -1;}
int main(int argc,char**argv){
 char root[1024],buf[2048],ref[2048];long n;
 if(argc<4){puts("usage: engine_test <Release> <work> <conf fixtures>");return 2;}
 snprintf(root,sizeof root,"%s/UWA",argv[2]);
 snprintf(buf,sizeof buf,"rm -rf '%s' && mkdir -p '%s/Drive/WIZARD15' '%s/Config' '%s/DOSBox-X'",root,root,root,root);sh(buf);
 w16(argv[1],exe_dir);w16(root,root_dir);
 for(int i=0;i<(int)wlen(exe_dir);i++)if(exe_dir[i]=='/')exe_dir[i]='\\';
 for(int i=0;i<(int)wlen(root_dir);i++)if(root_dir[i]=='/')root_dir[i]='\\';
 snprintf(buf,sizeof buf,"%s/DOSBox-X/dosbox.exe",root);put(buf,"MZ",2);
 for(int g=1;g<=7;g++){snprintf(buf,sizeof buf,"cp '%s/Wizardry%d_dosbox-x.conf' '%s/Config/'",argv[3],g,root);sh(buf);}
 snprintf(buf,sizeof buf,"cp '%s/'Wizardry\\ \\#*.conf '%s/Config/'",argv[3],root);sh(buf);
 /* Wizardry 2's launcher is customised by the user: must stay untouched */
 snprintf(buf,sizeof buf,"sed -i 's/^Executable=.*/Executable=D:\\\\MyDOSBox\\\\dosbox.exe/' '%s/Config/Wizardry #2 Knight of Diamonds.conf'",root);sh(buf);

 /* ---- CRT filter: normal2x, legacy hardware_none upgrade, removal */
 int c1=row_of(KIND_CRT,1);
 check(detect_row(c1)==STATE_OFF,"CRT: original conf is Not Applied");
 rows[c1].selected=2;check(change_crt(c1,TRUE),"CRT: apply crt-geom.tweaked");
 snprintf(buf,sizeof buf,"%s/Config/Wizardry1_dosbox-x.conf",root);char*conf=slurp(buf,&n);
 check(conf&&strstr(conf,"\nscaler         = normal2x")&&strstr(conf,"\nglshader       = crt-geom.tweaked")&&strstr(conf,"\noutput            = openglnb"),"CRT: conf has normal2x + crt-geom.tweaked + openglnb");
 check(detect_row(c1)==STATE_ON&&!rows[c1].update&&rows[c1].active==2,"CRT: detected as applied, no update");
 free(conf);
 /* simulate an RC7 installation */
 {/* rebuild the RC7 conf cleanly */
  snprintf(buf,sizeof buf,"sed -i 's/^scaler         = [^\\r]*/scaler         = hardware_none/' '%s/Config/Wizardry1_dosbox-x.conf'",root);sh(buf);}
 snprintf(buf,sizeof buf,"%s/Config/Wizardry1_dosbox-x.conf",root);conf=slurp(buf,&n);
 check(conf&&strstr(conf,"\nscaler         = hardware_none\r\n"),"CRT: RC7 conf prepared");free(conf);
 rows[c1].state=detect_row(c1);
 check(rows[c1].state==STATE_ON&&rows[c1].update==1,"CRT: RC7 hardware_none detected as applied + update");
 check(eligible(&rows[c1],TRUE),"CRT: RC7 setting can be re-applied");
 rows[c1].selected=rows[c1].active;check(change_crt(c1,TRUE),"CRT: re-apply upgrades the RC7 setting");
 conf=slurp(buf,&n);check(conf&&strstr(conf,"\nscaler         = normal2x"),"CRT: scaler upgraded to normal2x");free(conf);
 check(detect_row(c1)==STATE_ON&&!rows[c1].update,"CRT: no update after upgrade");
 check(change_crt(c1,FALSE),"CRT: remove");
 {char orig[2048];long m;snprintf(orig,sizeof orig,"%s/Wizardry1_dosbox-x.conf",argv[3]);char*a=slurp(orig,&m),*b=slurp(buf,&n);
  check(a&&b&&m==n&&!memcmp(a,b,n),"CRT: remove restores the conf byte for byte");free(a);free(b);}

 /* ---- CGA mode (Display tab) */
 {int g1=row_of(KIND_CGA,1),g2=row_of(KIND_CGA,2);char orig[2048],cur[2048];long a,b;
  snprintf(orig,sizeof orig,"%s/Wizardry1_dosbox-x.conf",argv[3]);snprintf(cur,sizeof cur,"%s/Config/Wizardry1_dosbox-x.conf",root);
  check(g1>=0&&row_tab(&rows[g1])==1&&!in_bulk(&rows[g1]),"CGA: row in the Display tab, not in bulk");
  check(detect_row(g1)==STATE_OFF&&!strcmp(cga_cur[0],"svga_s3"),"CGA: UWA conf (svga_s3) -> Off");
  check(change_cga(g1,TRUE),"CGA: check -> apply");
  {char*x=slurp(cur,&a),*y=slurp(orig,&b);check(x&&strstr(x,"\nmachine                   = cga\r\n")&&a==b-4,"CGA: machine = cga written, only the value changed");free(x);free(y);}
  check(detect_row(g1)==STATE_ON,"CGA: detected On");
  check(change_cga(g1,FALSE),"CGA: uncheck -> remove");
  {char*x=slurp(cur,&a),*y=slurp(orig,&b);check(x&&y&&a==b&&!memcmp(x,y,a),"CGA: remove restores the conf byte for byte");free(x);free(y);}
  /* already cga without a record (set by hand): remove -> svga_s3 */
  snprintf(cur,sizeof cur,"sed -i 's/^machine                   = svga_s3/machine                   = cga/' '%s/Config/Wizardry2_dosbox-x.conf'",root);sh(cur);
  check(detect_row(g2)==STATE_ON,"CGA: hand-set cga detected On");
  check(change_cga(g2,FALSE),"CGA: remove without record");
  snprintf(cur,sizeof cur,"%s/Config/Wizardry2_dosbox-x.conf",root);snprintf(orig,sizeof orig,"%s/Wizardry2_dosbox-x.conf",argv[3]);
  {char*x=slurp(cur,&a),*y=slurp(orig,&b);check(x&&y&&a==b&&!memcmp(x,y,a),"CGA: no record -> UWA default svga_s3");free(x);free(y);}
 }

 printf("engine checks: %d, passed: %d, failed: %d\n",checks,checks-fails,fails);
 return fails?1:0;
}
