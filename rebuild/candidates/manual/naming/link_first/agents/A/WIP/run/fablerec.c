/* fablerec.c -- starts Fable (retail or a FableDecomp build) with the game's own input recorder switched on, or plays a recording back.
   The game's file (<name>_<run>.dat) holds the inputs per frame; this program writes a log of the game's state beside it (<name>_<run>.txt).
   Usage: fablerec record <exe> <name>      fablerec play <exe> <recording without .dat>  [-now]   (-now: "present immediately", for Wine) */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum { A_COMP, A_WFRAME, A_INPUT, A_NAME, A_SAVE, A_LOAD, A_NOW, A_GUI, A_FREE, A_N };
static DWORD A[A_N]; static HANDLE H; static int bad;
static DWORD rd(DWORD a){ DWORD v=0; SIZE_T n; if(!a||!ReadProcessMemory(H,(void*)a,&v,4,&n)) { bad=1; return 0; } return v; }
static BYTE rb(DWORD a){ BYTE v=0; SIZE_T n; if(!a||!ReadProcessMemory(H,(void*)a,&v,1,&n)) bad=1; return v; }
static float rf(DWORD a){ DWORD v=rd(a); return *(float*)&v; }
static void wr(DWORD a,const void*p,DWORD n){ SIZE_T k; if(!WriteProcessMemory(H,(void*)a,(void*)p,n,&k)) bad=1; }
static void w4(DWORD a,DWORD v){ wr(a,&v,4); }
static void setname(const char*full){ WCHAR w[600]; DWORD n=MultiByteToWideChar(CP_ACP,0,full,-1,w,600),h[4]; wr(A[A_FREE]+0x20,w,n*2);
  h[0]=A[A_FREE]+0x20; h[1]=h[0]+(n-1)*2; h[2]=h[0]+n*2; h[3]=1000000; wr(A[A_FREE],h,16); w4(A[A_NAME],A[A_FREE]); }
static int addresses(const char*exe){ FILE*f=fopen(exe,"rb"),*t; BYTE b[0x400]; DWORD stamp,size; char l[400]; int i;
  if(!f){ printf("Cannot open %s\n",exe); return 0; } fread(b,1,0x400,f); fseek(f,0,SEEK_END); size=ftell(f); fclose(f); stamp=*(DWORD*)(b+*(DWORD*)(b+0x3c)+8);
  t=fopen("fablerec.tab","r"); if(!t){ printf("fablerec.tab is missing\n"); return 0; }
  while(fgets(l,400,t)){ char*p=l; DWORD s=strtoul(p,&p,16),z=strtoul(p,&p,10); if(s!=stamp||z!=size) continue; for(i=0;i<A_N;i++) A[i]=strtoul(p,&p,16); fclose(t); return 1; }
  fclose(t); printf("This version of %s is not known (%08lx %lu).\n",exe,stamp,size); return 0; }
/* the state: server frame, world frame, 1 = in a cutscene, 2 = the world stands still */
typedef struct { DWORD sf,wf; int cut,still; } ST;
static int state(ST*s,int*stillfor,DWORD*lastwf,DWORD*lastsf){ DWORD c,g; bad=0; c=rd(A[A_COMP]); if(!c||bad) return 0; s->sf=rd(c+0x48); s->wf=rd(A[A_WFRAME]); g=rd(A[A_GUI]); s->cut=g?rb(g+0xf6)!=0:0; if(bad) return 0;
  if(s->wf!=*lastwf) *stillfor=0; else if(s->sf!=*lastsf) *stillfor+=s->sf-*lastsf; *lastwf=s->wf; *lastsf=s->sf; s->still=*stillfor>=5; return 1; }
static DWORD hero[3]; static int nh;
static void findhero(void){ DWORD c=rd(A[A_COMP]),w=rd(c+0x24),t=rd(w+0x50),h=rd(t+0x18),i=rd(h); int k=0; nh=0; while(i&&i!=h&&!bad&&k++<6000){ DWORD o=rd(i+8); if(!bad&&rb(o+0x90)==0&&rb(o+0x10)==1&&rd(o+0x60)&&nh<3) hero[nh++]=o; i=rd(i); } }
static void line(FILE*f,ST*s,const char*what){ int k; { DWORD c=rd(A[A_COMP]),q[2]; double g; q[0]=rd(c+0x58); q[1]=rd(c+0x5c); memcpy(&g,q,8); fprintf(f,"%lu\t%lu\t%d\t%d\t%.4f %s",s->sf,s->wf,s->cut,s->still,bad?0.0:g,what); } if(s->wf%30==0||!nh){ bad=0; findhero(); }
  for(k=0;k<nh;k++){ DWORD p; bad=0; p=rd(hero[k]+0x60); if(!bad&&p){ DWORD x[24]; SIZE_T g; int j; fprintf(f,"\t%lx %.4f %.4f %.4f",rd(hero[k]+0x8c)&0xffff,rf(p+0xc),rf(p+0x10),rf(p+0x14)); if(ReadProcessMemory(H,(void*)p,x,96,&g)) for(j=6;j<24;j++) fprintf(f,j==6?" %lx":",%lx",x[j]); } } fputc('\n',f); fflush(f); }
/* a recording: the packages' frames, and the turning points of the log (cutscene on/off, standstill on/off) */
static int *PT,NP; static struct { DWORD sf; int kind; } *TP; static int NT;
static int loadrec(const char*n){ char fn[600],l[600]; FILE*f; int v[2],cap=0,pc=-1,ps=-1; sprintf(fn,"%s.dat",n); f=fopen(fn,"rb"); if(!f){ printf("Cannot open %s\n",fn); return 0; } fseek(f,12,SEEK_SET);
  while(fread(v,4,2,f)==2){ if(NP==cap) PT=realloc(PT,(cap=cap*2+4096)*4); PT[NP++]=v[1]; fseek(f,32+52*v[0],SEEK_CUR); } fclose(f);
  sprintf(fn,"%s.txt",n); f=fopen(fn,"r"); if(!f){ printf("Cannot open %s\n",fn); return 0; } cap=0;
  while(fgets(l,600,f)){ unsigned long s,w; int c,z; if(sscanf(l,"%lu\t%lu\t%d\t%d",&s,&w,&c,&z)!=4) continue; if(pc>=0&&(c!=pc||z!=ps)){ if(NT==cap) TP=realloc(TP,(cap=cap*2+256)*sizeof*TP); TP[NT].sf=s; TP[NT].kind=c*2+z; NT++; } pc=c; ps=z; } fclose(f); printf("%d input packages, %d turning points\n",NP,NT); return 1; }
/* the saves and settings of the game as they are before the recording */
static void keepsaves(const char*name){ char d[MAX_PATH],c[1200]; typedef HRESULT (WINAPI*GFP)(HWND,int,HANDLE,DWORD,LPSTR); HMODULE m=LoadLibrary("shell32.dll"); GFP g=m?(GFP)GetProcAddress(m,"SHGetFolderPathA"):0; if(!g||g(0,5 /* CSIDL_PERSONAL */,0,0,d)!=S_OK) return; sprintf(c,"xcopy \"%s\\My Games\\Fable\" \"%s_saves\" /E /I /Y /Q > nul",d,name); if(system(c)) printf("The saves could not be copied; please copy the folder My Games\\Fable yourself.\n"); else printf("Your saves are copied to %s_saves.\n",name); }
int main(int n,char**a){ STARTUPINFO si; PROCESS_INFORMATION pi; char full[600],nm[600],fn[600],rec[600]; int play,now=0,run=0,still=0,k,pc=-1,ps=-1,seg=0,hold=0; DWORD lw=0,ls=0,comp=0,lastlog=0; FILE*L=0; ST s;
  if(n<4){ printf("fablerec record <exe> <name>\nfablerec play <exe> <recording>\n"); return 1; } play=!strcmp(a[1],"play"); for(k=4;k<n;k++) if(!strcmp(a[k],"-now")) now=1;
  if(!addresses(a[2])||(play&&!loadrec(a[3]))) return 1;
  if(!play){ for(k=1;k<1000;k++){ sprintf(rec,"%s%02d",a[3],k); sprintf(fn,"%s_saves",rec); if(GetFileAttributes(fn)!=INVALID_FILE_ATTRIBUTES) continue; sprintf(fn,"%s_1.dat",rec); if(GetFileAttributes(fn)==INVALID_FILE_ATTRIBUTES) break; } keepsaves(rec); }
  memset(&si,0,sizeof si); si.cb=sizeof si; if(!CreateProcess(a[2],0,0,0,0,0,0,0,&si,&pi)){ printf("Cannot start %s (error %lu)\n",a[2],GetLastError()); return 1; } H=pi.hProcess;
  printf("The game runs. %s\n",play?"The recording is played back; leave mouse and keyboard alone once the game world loads.":"Everything you do in the game world is recorded.");
  for(;;){ DWORD c; if(WaitForSingleObject(H,2)==WAIT_OBJECT_0) break; bad=0; if(!rd(A[A_INPUT])||bad) continue;
    c=rd(A[A_COMP]); if(now&&!rb(A[A_NOW])){ BYTE o=1; wr(A[A_NOW],&o,1); }
    if(!c){ comp=0; if(L){ fclose(L); L=0; } hold=0; continue; }
    if(!hold){ BYTE o=1; /* a new main game is being built: name the next file and set the switch before it runs */
      run++; if(play){ if(run>1) break; sprintf(nm,"%s",a[3]); } else sprintf(nm,"%s_%d",rec,run); sprintf(fn,"%s.dat",nm); GetFullPathName(fn,600,full,0); setname(full); wr(A[play?A_LOAD:A_SAVE],&o,1); hold=1;
      sprintf(fn,"%s%s.txt",nm,play?"_play":""); L=fopen(fn,"w"); if(!L) printf("Cannot write %s\n",fn); nh=0; pc=ps=-1; still=0; seg=0; printf("Run %d: %s\n",run,fn); }
    if(!state(&s,&still,&lw,&ls)||!L) continue;
    if(play){ DWORD im=rd(A[A_INPUT]); if(rb(im+0x38)){ DWORD v=rd(im+0x4c),i=rd(im+0x58); int turn=pc>=0&&(s.cut!=pc||s.still!=ps);
        if(turn&&seg<NT){ /* the same turning point as in the recording: everything recorded after it moves by the same distance */
          int kind=s.cut*2+s.still,q; for(q=seg;q<NT&&q<seg+4&&TP[q].kind!=kind;q++); if(q<NT&&q<seg+4){ int d=(int)s.sf-(int)TP[q].sf,j,first=-1; DWORD end=q+1<NT?TP[q+1].sf:0x7fffffff;
            for(j=0;j<NP;j++) if((DWORD)PT[j]>=TP[q].sf&&(DWORD)PT[j]<end){ w4(v+0x30*j+12,PT[j]+d); if(first<0) first=j; } else if((DWORD)PT[j]>=end) w4(v+0x30*j+12,0x7fffffff);
            seg=q+1; if(first>=0&&(DWORD)first>i) w4(im+0x58,first); sprintf(fn,"turn %d of %d, shift %d, package %d",q+1,NT,d,first); line(L,&s,fn); } }
        i=rd(im+0x58); if(i<(DWORD)NP){ DWORD due=rd(v+0x30*i+12),fr=rd(im+0x5c); if(due<fr&&s.sf>due+1) w4(im+0x58,i+1); } /* a package whose frame is over would hold up the rest */ } }
    if(s.sf!=lastlog||s.cut!=pc||s.still!=ps){ line(L,&s,""); lastlog=s.sf; } pc=s.cut; ps=s.still; }
  if(L) fclose(L); printf("The game has ended.\n"); return 0; }
