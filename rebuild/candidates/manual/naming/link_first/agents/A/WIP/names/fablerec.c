/* fablerec.c -- starts Fable (retail or a FableDecomp build) with the game's own input recorder switched on, or plays a recording back.
   The game's file (<name>_<run>.dat) holds the inputs per frame; this program writes a log of the game's state beside it (<name>_<run>.txt).
   Usage: fablerec record <exe> <name>      fablerec play <exe> <recording without .dat>  [-now]   (-now: "present immediately", for Wine) */
#include <windows.h>
#include <math.h>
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
static void line(FILE*f,ST*s,const char*what){ int k; { DWORD c=rd(A[A_COMP]),q[2],sd=rd(c+0x1613c); double g; q[0]=rd(c+0x58); q[1]=rd(c+0x5c); memcpy(&g,q,8); fprintf(f,"%lu\t%lu\t%d\t%d\t%.4f %08lx %s",s->sf,s->wf,s->cut,s->still,bad?0.0:g,sd,what); } { static DWORD last; if(!nh||s->wf<last||s->wf-last>=30){ last=s->wf; bad=0; findhero(); } }
  for(k=0;k<nh;k++){ DWORD p; bad=0; p=rd(hero[k]+0x60); if(!bad&&p){ DWORD x[24]; SIZE_T g; int j; fprintf(f,"\t%lx %.4f %.4f %.4f",rd(hero[k]+0x8c)&0xffff,rf(p+0xc),rf(p+0x10),rf(p+0x14)); if(ReadProcessMemory(H,(void*)p,x,96,&g)) for(j=6;j<24;j++) fprintf(f,j==6?" %lx":",%lx",x[j]); } } fputc('\n',f); fflush(f); }
/* a recording: the packages' frames, and the turning points of the log (cutscene on/off, standstill on/off) */
static int *PT,NP; static DWORD *PS; /* frame and world seed of each package */ static struct { DWORD sf,wf; } *LG; static int NL; static DWORD *PW,*PK; /* world frame of each package, and its distance from the start of a standstill */ static char *ESC; /* package holds the Escape key */ static struct { DWORD sf; int kind; } *TP; static int NT;
/* stamp the packages of the segment that starts at turning point q (up to the next one) with distance d; two packages with one frame number, which the game cannot play, get numbers in a row */
static int release(DWORD v,int i,int q,int d,DWORD now){ int j,first=-1; DWORD end=q+1<NT?TP[q+1].sf:0x7fffffff,prev=now; for(j=i;j<NP;j++) if((DWORD)PT[j]<TP[q].sf) w4(v+0x30*j+12,++prev); /* left over from before the turn: none may be lost, a key would stay down */ else { if((DWORD)PT[j]>=end){ w4(v+0x30*j+12,0x7fffffff); continue; }
    { DWORD x=PT[j]+d; if(x<=prev) x=prev+1; w4(v+0x30*j+12,x); prev=x; } if(first<0) first=j; } return first; }
/* the hero's place per frame of the recording; the walk itself never repeats exactly, not even in the original game, so playback puts the hero back when it strays */
static struct { DWORD sf; float p[3],f[2]; } *HP; static int NH_,HC,fixes,turns; static double maxoff;
static void hpadd(const char*l,DWORD s){ const char*q=strstr(l,"\t6ba "); float a,b,c,fx=2,fy=0; DWORD x[18]; int k; if(!q||sscanf(q+5,"%f %f %f",&a,&b,&c)!=3) return;
  for(k=0,q+=5;k<3&&q;k++) q=strchr(q+1,' '); for(k=0;k<18&&q;k++){ x[k]=strtoul(q+1,0,16); q=k<17?strpbrk(q+1,",\t"):q; if(q&&*q=='\t') q=0; }
  if(k==18){ /* RHSet: the x of the facing vector is recorded, the sign of its y comes from the walk, or stays with the last one */
    float dx=0,dy=0; fx=*(float*)&x[17]; if(fx>1||fx<-1) fx=2; else { fy=(float)sqrt(1-fx*fx); if(NH_){ dx=a-HP[NH_-1].p[0]; dy=b-HP[NH_-1].p[1]; } if(dx*dx+dy*dy>0.005f&&dx*dx+dy*dy<4){ if(fx*dx+fy*dy<fx*dx-fy*dy) fy=-fy; } else if(NH_&&HP[NH_-1].f[1]<0) fy=-fy; } } if(NH_==HC) HP=realloc(HP,(HC=HC*2+4096)*sizeof*HP); HP[NH_].sf=s; HP[NH_].p[0]=a; HP[NH_].p[1]=b; HP[NH_].p[2]=c; HP[NH_].f[0]=fx; HP[NH_].f[1]=fy; NH_++; }
static double follow(DWORD sf){ float at[3]; int lo=0,hi=NH_,k; double d=0; if(!nh) return -1; while(lo<hi){ int m=(lo+hi)/2; if(HP[m].sf<sf) lo=m+1; else hi=m; } if(lo>=NH_||(HP[lo].sf!=sf&&(!lo||HP[lo].sf-HP[lo-1].sf>8))) return -1;
  { DWORD s1=HP[lo].sf,s0=s1==sf?s1:HP[lo-1].sf; for(k=0;k<3;k++) at[k]=s1==sf?HP[lo].p[k]:HP[lo-1].p[k]+(HP[lo].p[k]-HP[lo-1].p[k])*(float)(sf-s0)/(float)(s1-s0); }
  for(k=0;k<nh;k++){ DWORD p; float v[3]; int j; bad=0; if((rd(hero[k]+0x8c)&0xffff)!=0x6ba) continue; p=rd(hero[k]+0x60); if(bad||!p) return -1; for(j=0;j<3;j++){ double q; v[j]=rf(p+0xc+4*j); q=v[j]-at[j]; d+=q*q; } if(bad) return -1; if(d>0.0625&&d<2500){ { BYTE fl; wr(p+0xa1,at,12); fl=(rb(p+0xad)&~2)|1; wr(p+0xad,&fl,1); } /* CTCPhysicsNavigator: ForcedMoveToPos and ForcedMoveToPosSet, without physics; the game moves the hero itself in its next step */ fixes++; } if(HP[lo].f[0]<=1&&d<2500){ float u=rf(p+0x5c)*HP[lo].f[0]+rf(p+0x60)*HP[lo].f[1]; if(u<0.98f){ float f[3]; f[0]=HP[lo].f[0]; f[1]=HP[lo].f[1]; f[2]=0; wr(p+0x5c,f,12); turns++; } }
    if(d<2500&&d>maxoff) maxoff=d; return d; } return -1; }
static int loadrec(const char*n){ char fn[600],l[2000]; FILE*f; int v[2],cap=0,pc=-1,ps=-1,k; DWORD e[13]; sprintf(fn,"%s.dat",n); f=fopen(fn,"rb"); if(!f){ printf("Cannot open %s\n",fn); return 0; } fseek(f,12,SEEK_SET);
  while(fread(v,4,2,f)==2){ if(NP==cap){ cap=cap*2+4096; PT=realloc(PT,cap*4); ESC=realloc(ESC,cap); PS=realloc(PS,cap*4); } { DWORD h[8]; fread(h,4,8,f); PS[NP]=h[1]; } ESC[NP]=0; for(k=0;k<v[0];k++) if(fread(e,4,13,f)==13&&e[0]==1&&e[8]==2) ESC[NP]=1; PT[NP++]=v[1]; } fclose(f);
  sprintf(fn,"%s.txt",n); f=fopen(fn,"r"); if(!f){ printf("Cannot open %s\n",fn); return 0; } cap=0;
  while(fgets(l,2000,f)){ unsigned long s,w; int c,z; if(sscanf(l,"%lu\t%lu\t%d\t%d",&s,&w,&c,&z)!=4) continue; hpadd(l,s); { static int lc; if(NL==lc) LG=realloc(LG,(lc=lc*2+4096)*sizeof*LG); if(!NL||LG[NL-1].sf<s){ LG[NL].sf=s; LG[NL].wf=w; NL++; } } if(pc>=0&&(c!=pc||z!=ps)){ if(NT==cap) TP=realloc(TP,(cap=cap*2+256)*sizeof*TP); TP[NT].sf=s; TP[NT].kind=c*2+z; NT++; } pc=c; ps=z; } fclose(f); printf("%d input packages, %d turning points\n",NP,NT); return 1; }
/* the saves and settings of the game as they are before the recording */
static void keepsaves(const char*name){ char d[MAX_PATH],c[1200]; typedef HRESULT (WINAPI*GFP)(HWND,int,HANDLE,DWORD,LPSTR); HMODULE m=LoadLibrary("shell32.dll"); GFP g=m?(GFP)GetProcAddress(m,"SHGetFolderPathA"):0; if(!g||g(0,5 /* CSIDL_PERSONAL */,0,0,d)!=S_OK) return; sprintf(c,"xcopy \"%s\\My Games\\Fable\" \"%s_saves\" /E /I /Y /Q > nul",d,name); if(system(c)) printf("The saves could not be copied; please copy the folder My Games\\Fable yourself.\n"); else printf("Your saves are copied to %s_saves.\n",name); }
/* the world frame at frame sf of the recording; a gap in the log counts as running first, then standing */
static DWORD recwf(DWORD sf){ int lo=0,hi=NL-1; DWORD w; if(NL<1) return 0; while(lo<hi){ int m=(lo+hi+1)/2; if(LG[m].sf<=sf) lo=m; else hi=m-1; } w=LG[lo].wf+(sf-LG[lo].sf); if(lo+1<NL&&w>LG[lo+1].wf) w=LG[lo+1].wf; return lo+1<NL?w:LG[lo].wf; }
static void clock_(void){ int j; DWORD k; PW=malloc(NP*4+4); PK=malloc(NP*4+4); for(j=0;j<NP;j++){ PW[j]=recwf(PT[j]); for(k=0;k<(DWORD)PT[j]&&recwf(PT[j]-k-1)==PW[j];k++); PK[j]=k; } }
/* date the coming packages by the world clock: world frame W of the recording is world frame W here, wherever the frame counter stands */
static int date(DWORD v,int i,DWORD sf,DWORD wf,DWORD since){ int j,n=0; DWORD prev=sf-1; for(j=i;j<NP&&n<48;j++,n++){ DWORD x; if(PW[j]<=wf) x=sf>since&&PW[j]==wf?since+PK[j]:sf; else x=sf+(PW[j]-wf); if(x<=prev) x=prev+1; w4(v+0x30*j+12,x); prev=x; } if(j<NP) w4(v+0x30*j+12,0x7fffffff); return n; }
int main(int n,char**a){ STARTUPINFO si; PROCESS_INFORMATION pi; char full[600],nm[600],fn[600],rec[600]; DWORD retry=0; int over=0,late=0,play,now=0,free_=1,lock=1,shift=0,synced=0,differ=0,run=0,still=0,k,pc=-1,ps=-1,seg=0,hold=0; DWORD lw=0,ls=0,comp=0,lastlog=0; FILE*L=0; ST s;
  if(n<4){ printf("fablerec record <exe> <name>\nfablerec play <exe> <recording>\n"); return 1; } play=!strcmp(a[1],"play"); for(k=4;k<n;k++) if(!strcmp(a[k],"-now")) now=1; else if(!strcmp(a[k],"-follow")) free_=0; else if(!strcmp(a[k],"-turns")) lock=0;   /* -follow: put the hero back when it strays; -turns: the older way, by turning points instead of the world clock */
  if(!addresses(a[2])||(play&&!loadrec(a[3]))) return 1; if(play) clock_();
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
    if(play&&lock){ DWORD im=rd(A[A_INPUT]); if(rb(im+0x38)){ static DWORD since,swf,oldsf,oldseed; DWORD v=rd(im+0x4c),i=rd(im+0x58),c2=rd(A[A_COMP]),seed=rd(c2+0x1613c);
        if(!rb(c2+0x34)&&!bad){ float one=1,fps=15; BYTE b=1; wr(c2+0x38,&one,4); wr(c2+0x3c,&fps,4); w4(c2+0x40,0); wr(c2+0x34,&b,1); } /* CMainGameComponent::ForceUpdateTick: one world step per pass and no catching up after a load */
        if(s.wf!=swf){ swf=s.wf; since=s.sf; }
        date(v,i,s.sf,s.wf,since);
        if(i<(DWORD)NP&&PW[i]==s.wf&&PK[i]==0&&s.sf==oldsf&&seed==oldseed&&rd(c2+0x48)==s.sf){ static DWORD last=~0u; if(last!=i){ last=i; synced++; if(seed!=PS[i]){ differ++; w4(c2+0x1613c,PS[i]); sprintf(fn,"seed %08lx was %08lx package %lu",PS[i],seed,i); line(L,&s,fn); } } }
        oldsf=s.sf; oldseed=seed;
        if(s.sf-since>90&&s.sf>retry&&!s.cut){ int j,m=0; for(j=i-1;j>=0&&PW[j]==s.wf&&PK[j]>0;j--) m++; if(m){ w4(im+0x58,i-m); sprintf(fn,"the message is still open, %d packages again",m); line(L,&s,fn); since=s.sf-PK[i-m]; } retry=s.sf+90; }
        if(!over&&i>=(DWORD)NP){ over=1; line(L,&s,"the recording is over"); printf("The recording is over. Seeds set %d of %d\n",differ,synced); } } }
    else if(play){ DWORD im=rd(A[A_INPUT]); if(rb(im+0x38)){ DWORD v=rd(im+0x4c),i=rd(im+0x58); int turn=pc>=0&&(s.cut!=pc||s.still!=ps);
        if(turn&&seg<NT){ /* the same turning point as in the recording: everything recorded after it moves by the same distance */
          int kind=s.cut*2+s.still,q; for(q=seg;q<NT&&q<seg+4&&TP[q].kind!=kind;q++); if(q<NT&&q<seg+4){ int d=(int)s.sf-(int)TP[q].sf,first=release(v,i,q,d,s.sf);
            shift=d; seg=q+1;  sprintf(fn,"turn %d of %d, shift %d, package %d",q+1,NT,d,first); line(L,&s,fn); } }
        if(s.cut&&seg>0&&seg<NT&&(int)s.sf-shift>(int)TP[seg].sf+30&&s.sf>retry){ /* the film goes on although it was skipped in the recording: press Escape again */
          int j,m=0; DWORD first=0; for(j=0;j<NP&&PT[j]<(int)TP[seg].sf;j++) if(ESC[j]&&PT[j]>=(int)TP[seg-1].sf){ if(!m) first=j; w4(v+0x30*j+12,s.sf+3+m++); } else if(m) break;
          if(m){ w4(im+0x58,first); sprintf(fn,"Escape again, package %d to %d",first,first+m-1); line(L,&s,fn); } retry=s.sf+90; }
        if(!over&&NP&&seg==NT&&(int)s.sf-shift>PT[NP-1]+30){ over=1; line(L,&s,"the recording is over"); printf("The recording is over.\n"); }
        if(seg>0&&seg<NT&&!s.cut&&TP[seg].kind<2&&(int)s.sf-shift>(int)TP[seg].sf+45){ int first=release(v,rd(im+0x58),seg,shift,s.sf); sprintf(fn,"turn %d of %d did not come, going on, package %d",seg+1,NT,first); line(L,&s,fn); seg++; }
        i=rd(im+0x58); if(i<(DWORD)NP){ DWORD due=rd(v+0x30*i+12); if(due+1<s.sf){ DWORD x=s.sf+2; int j; for(j=i;j<NP;j++){ DWORD o=rd(v+0x30*j+12); if(o>=x) break; w4(v+0x30*j+12,x++); } late++; } } /* a package whose frame is over would hold up the rest: it comes two frames from now */ } }
    if(s.sf!=lastlog||s.cut!=pc||s.still!=ps){ char w[60]=""; if(play&&!free_&&!s.cut&&!s.still){ DWORD at=s.sf-shift; double d; if(seg<NT&&at>=TP[seg].sf) at=TP[seg].sf-1; d=follow(at); if(d>0.0625) sprintf(w,"off %.3f",d); } line(L,&s,w); lastlog=s.sf; } pc=s.cut; ps=s.still; }
  if(L) fclose(L); if(play) printf("Facing set %d times\n",turns); if(play) printf("Packages that came late: %d\n",late); if(play) printf("Hero put back %d times, largest distance squared %.3f\n",fixes,maxoff); printf("The game has ended.\n"); return 0; }
