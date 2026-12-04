/* Native, genuine game-file test; game binaries supplied only on the command
   line and NOT included in any distribution. Includes the actual GUI source to
   test its real DSK/executable scanning functions. */
#include "../src/patch_manager.c"
extern int open(const char*,int,...);
extern long read(int,void*,unsigned long);
extern int close(int);
extern int puts(const char*);
static int load(const char*path,BYTE*dst,DWORD32 bytes){
 int fd=open(path,0);long got;DWORD32 p=0;
 if(fd<0)return 0;
 while(p<bytes){got=read(fd,dst+p,bytes-p);if(got<=0){close(fd);return 0;}p+=(DWORD32)got;}
 close(fd);return 1;
}
static BYTE wiz5[15343],wiz5_expected[15343],gold[730624],gold_expected[730624];
static BYTE dsk[327680];
static int fail(const char*s){puts(s);return 1;}
static void apply_manifest(BYTE*d,const ExecByteManifest*m,int apply){
 for(DWORD32 i=0;i<m->span_count;i++){
  const ExecByteSpan*sp=&m->spans[i];
  memcpy(d+sp->offset,apply?sp->after:sp->before,sp->len);
 }
 if(apply)memcpy(d+m->source_len,m->tail,m->tail_len);
}
int main(int argc,char**argv){
 if(argc==1){
  /* Synthetic fixtures: test the real source without distributing game data. */
  memset(wiz5,0,14742);memset(gold,0,729088);
  for(DWORD32 i=0;i<exec_manifest_wiz5.span_count;i++){
   const ExecByteSpan*e=&exec_manifest_wiz5.spans[i];memcpy(wiz5+e->offset,e->before,e->len);
  }
  for(DWORD32 i=0;i<exec_manifest_gold.span_count;i++){
   const ExecByteSpan*e=&exec_manifest_gold.spans[i];memcpy(gold+e->offset,e->before,e->len);
  }
  gold[0]='M';gold[1]='Z';gold[0x3c]=0x80;
  gold[0x80]='P';gold[0x81]='E';gold[0x82]=0;gold[0x83]=0;
  memcpy(wiz5_expected,wiz5,14742);apply_manifest(wiz5_expected,&exec_manifest_wiz5,1);
  memcpy(gold_expected,gold,729088);apply_manifest(gold_expected,&exec_manifest_gold,1);
 }else if(argc==5){
  if(!load(argv[1],wiz5,14742)||!load(argv[2],wiz5_expected,15343)||
    !load(argv[3],gold,729088)||!load(argv[4],gold_expected,730624))return fail("input read failed");
 }else return fail("Optional paths: original WIZ5.COM, patched WIZ5.COM, original Gold EXE, patched Gold EXE");
 PatchRow*w=&rows[11],*g=&rows[12]; /* RC8 row order: Bug Fix tab first */
 if(executable_byte_state(w,wiz5,14742)!=STATE_OFF)return fail("WIZ5 original state incorrect");
 if(executable_byte_state(g,gold,729088)!=STATE_OFF)return fail("GOLD original state incorrect");
 apply_manifest(wiz5,&exec_manifest_wiz5,1);
 apply_manifest(gold,&exec_manifest_gold,1);
 if(memcmp(wiz5,wiz5_expected,15343)||memcmp(gold,gold_expected,730624))return fail("original -> patched not byte-identical to reference");
 if(executable_byte_state(w,wiz5,15343)!=STATE_ON||executable_byte_state(g,gold,730624)!=STATE_ON)return fail("patched state incorrect");
 wiz5[15342]^=0x55;
 if(executable_byte_state(w,wiz5,15343)!=STATE_UNSUPPORTED)return fail("Wiz5 tampered tail not rejected");
 wiz5[15342]^=0x55;
 gold[730623]^=0x55;
 if(executable_byte_state(g,gold,730624)!=STATE_UNSUPPORTED)return fail("Gold tampered tail not rejected");
 gold[730623]^=0x55;
 /* Unrelated modifications must be allowed and preserved by reverse operation. */
 wiz5[0x800]^=0x42;gold[0x2000]^=0x11;
 if(executable_byte_state(w,wiz5,15343)!=STATE_ON||executable_byte_state(g,gold,730624)!=STATE_ON)return fail("unrelated change blocks patch");
 apply_manifest(wiz5,&exec_manifest_wiz5,0);
 apply_manifest(gold,&exec_manifest_gold,0);
 if(executable_byte_state(w,wiz5,14742)!=STATE_OFF||executable_byte_state(g,gold,729088)!=STATE_OFF)return fail("reverse state incorrect");
 if(wiz5[0x800]!=(BYTE)(wiz5_expected[0x800]^0x42)||gold[0x2000]!=(BYTE)(gold_expected[0x2000]^0x11))return fail("other changes were clobbered");
 /* Mixed/unknown target bytes disable both Apply and Remove. */
 wiz5[exec_manifest_wiz5.spans[0].offset]=0x5a;
 if(executable_byte_state(w,wiz5,14742)!=STATE_UNSUPPORTED)return fail("unknown WIZ5 bytes not rejected");
 gold[exec_manifest_gold.spans[0].offset]=0x5a;
 if(executable_byte_state(g,gold,729088)!=STATE_UNSUPPORTED)return fail("unknown Gold bytes not rejected");
 /* All DSK titles/patches: unrelated bytes and other fixes are preserved. */
 for(int game=1;game<=4;game++){
  memset(dsk,0,sizeof(dsk));
  for(SIZE_T j=0;j<ARRAY_SIZE(edits);j++)if(edits[j].game==game)
   memcpy(dsk+edits[j].offset,edits[j].before,edits[j].len);
  dsk[50]=0xBC; /* simulate game-updated non-target sector */
  for(int i=0;i<ROW_COUNT;i++){
   PatchRow*r=&rows[i];if(r->kind!=KIND_DSK||r->game!=game)continue;
   if(dsk_bytes_state(r,dsk,sizeof(dsk))!=STATE_OFF)return fail("DSK OFF mismatch");
   for(SIZE_T j=0;j<ARRAY_SIZE(edits);j++)if(edits[j].game==game&&edits[j].mask==r->mask)
    memcpy(dsk+edits[j].offset,edits[j].after,edits[j].len);
   if(dsk_bytes_state(r,dsk,sizeof(dsk))!=STATE_ON)return fail("DSK ON mismatch");
  }
  if(dsk[50]!=0xBC)return fail("DSK unrelated data overwritten");
  for(int i=0;i<ROW_COUNT;i++){
   PatchRow*r=&rows[i];if(r->kind!=KIND_DSK||r->game!=game)continue;
   for(SIZE_T j=0;j<ARRAY_SIZE(edits);j++)if(edits[j].game==game&&edits[j].mask==r->mask)
    memcpy(dsk+edits[j].offset,edits[j].before,edits[j].len);
   if(dsk_bytes_state(r,dsk,sizeof(dsk))!=STATE_OFF)return fail("DSK remove mismatch");
  }
  for(int i=0;i<ROW_COUNT;i++){
   PatchRow*r=&rows[i];if(r->kind!=KIND_DSK||r->game!=game)continue;
   for(SIZE_T j=0;j<ARRAY_SIZE(edits);j++)if(edits[j].game==game&&edits[j].mask==r->mask){
    dsk[edits[j].offset]=0xff;
    if(dsk_bytes_state(r,dsk,sizeof(dsk))!=STATE_UNSUPPORTED)return fail("DSK unknown bytes not rejected");
    memcpy(dsk+edits[j].offset,edits[j].before,edits[j].len);
   }
  }
 }
 /* Bulk Apply/Remove eligibility includes a selected CRT filter replacement. */
 PatchRow fake=rows[0];fake.state=STATE_OFF;
 if(!eligible(&fake,TRUE)||eligible(&fake,FALSE))return fail("Bulk OFF eligibility");
 fake.state=STATE_ON;
 if(eligible(&fake,TRUE)||!eligible(&fake,FALSE))return fail("Bulk ON eligibility");
 fake.state=STATE_UNSUPPORTED;
 if(eligible(&fake,TRUE)||eligible(&fake,FALSE))return fail("Bulk UNSUPPORTED eligibility");
 fake.kind=KIND_CRT;fake.state=STATE_ON;fake.selected=2;fake.active=0;
 if(!eligible(&fake,TRUE)||!eligible(&fake,FALSE))return fail("Bulk CRT replacement eligibility");
 puts("RC5 native C test: exact real targets, isolated byte checks, tamper rejection, DSK states, bulk eligibility: PASS");
 return 0;
}
