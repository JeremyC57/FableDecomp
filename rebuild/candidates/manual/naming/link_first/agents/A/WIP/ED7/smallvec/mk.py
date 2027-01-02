"""mk.py : the texts, the header and the tests of C_SMALLVEC_1 into st/, compiled and tested"""
import os,re,sys,glob,subprocess; sys.argv=['x','x','x']; import copies7 as Z7; from lib7 import funcs; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_C_SMALLVEC_1/'
CAT=open(W+'rebuild/build_candidates.ps1',errors='replace').read()
def info(a): i=CAT.index("Address = '%s'"%a); e=CAT[i:CAT.index('\n    }',i)]; return [re.search(r"\b%s = '([^']*)'"%k,e)[1] for k in('Source','TestSource','PassPattern')]
def put(f,x): f=K+'st/rebuild/'+f; os.makedirs(os.path.dirname(f),exist_ok=True); open(f,'w').write(x)
H=open(W+'rebuild/include/engine/CSmallVector.h').read(); a='#else\n    ~CSmallVector() { delete [] Start; Start = 0; Size = 0; }\n#endif\n'; assert H.count(a)==1; b='#ifdef FABLE_RETAIL_CSMALLVECTOR_CLEAR_OUTOFLINE_ONE\n'; assert H.count(b)==1
H=H.replace(b,'''#if defined(FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS) && defined(FABLE_RETAIL_CSMALLVECTOR_CLEAR_OUTOFLINE_ONE)
#error FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS and FABLE_RETAIL_CSMALLVECTOR_CLEAR_OUTOFLINE_ONE are two forms of one destructor
#endif
'''+b)
put('include/engine/CSmallVector.h',H.replace(a,'''#elif defined(FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS)
    // Opt-in (the units 0x0044C160, 0x0066C000 and 0x00A7BF70), two parts, both as in FableWin.exe: the destructor and the public clear call the protected Clear; the release
    // expands Clear in them. Needs FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE, which has the body of Clear. clear: FableWin.pdb ?clear@?$CSmallVector@PBVCANavQuadTreeNode@@$07@@QAEXXZ.
    // With this destructor VC7.1 writes Clear, ~CSmallVector, clear, the order of Fable.exe; with the one below, which has the body itself, ~CSmallVector comes first.
    ~CSmallVector() { Clear(); }
    void clear() { Clear(); }
'''+a))
E8=('CThingComponentSet::CEntry','VCEntry@CThingComponentSet@@$07','definition_manager.obj'); NV=('const CANavQuadTreeNode*','PBVCANavQuadTreeNode@@$07','lib_nav_quad_tree.obj'); EV=('NAnimationEvents::CEvent','VCEvent@NAnimationEvents@@$0CA@','tc_sound_player.obj')
LAW='''//   The bytes are equal, so the choice between the names rests on the order of the functions. In FableWin.exe %s. With these bodies VC7.1 writes
//   %s (five forms compiled: explicit instantiation and plain use). With a destructor that has the body itself it writes ~CSmallVector first.
'''
SETN='// Name: FableWin.pdb has Clear, ~CSmallVector and ~CThingComponentSet of this vector in definition_manager.obj; in Fable.exe three functions with the same 26 bytes stand among\n//   the functions of that object: 0x0044C160, 0x0044F6A0 and 0x00450BA0.\n'+LAW%('~CThingComponentSet calls ~CSmallVector, and that calls Clear','Clear before ~CSmallVector')
NAVN='// Name: FableWin.pdb has ~CSmallVector, clear and Clear of this vector in lib_nav_quad_tree.obj; in Fable.exe three functions with the same 26 bytes stand among the functions of\n//   that object: 0x00A7BF70, 0x00A7DAD0 and 0x00A7DAF0.\n'+LAW%('~CSmallVector and clear both call Clear','Clear, ~CSmallVector, clear')
EVN='// Name: FableWin.pdb has ~CSmallVector and Clear of this vector in tc_sound_player.obj; in Fable.exe two functions with the same 29 bytes stand among the functions of that object:\n//   0x0066C000 and 0x0066C150.\n'+LAW%('the destructor calls Clear','Clear before ~CSmallVector')+'//   The object of 0x0066B370 has them in the same order when it is compiled with that destructor, but its order does not fit Fable.exe everywhere: `size`, `allocate` and\n//   `operator[]` of its vectors stand elsewhere.\n'
T={
'0044c160':(E8,'Clear',SETN+'//   The last of the three is ~CThingComponentSet, known from its caller ~CThingBaseDef 0x00454B4C. So the first is Clear.\n'),
'0044f6a0':(E8,'~',SETN+'//   The last of the three is ~CThingComponentSet, known from its caller ~CThingBaseDef 0x00454B4C. So the second is ~CSmallVector.\n'),
'00a7bf70':(NV,'Clear',NAVN+'//   So the first is Clear.\n'),
'00a7dad0':(NV,'~',NAVN+'//   So the second is ~CSmallVector. It stands right before clear 0x00A7DAF0 and resize 0x00A7DB10, as in FableWin.pdb.\n'),
'00a7daf0':(NV,'clear',NAVN+'//   So the third is clear. It stands between ~CSmallVector 0x00A7DAD0 and resize 0x00A7DB10, as in FableWin.pdb. It was named Clear before.\n'),
'0066c000':(EV,'Clear',EVN+'//   So the first is Clear. It was named ~CSmallVector before, by the order of the debug build, which writes the caller first.\n'),
'0066c150':(EV,'~',EVN+'//   So the second is ~CSmallVector. It was named Clear before, by the order of the debug build, which writes the caller first.\n')}
UNIT={'0044c160':['0044c160','0044f6a0'],'00a7bf70':['00a7bf70','00a7dad0','00a7daf0'],'0066c000':['0066c000','0066c150']}; PAR={x:p for p,R in UNIT.items() for x in R}
NEED={E8[0]:'#include <new>\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES\n',NV[0]:'#define FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE\n',EV[0]:'#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29\n'}
SW='#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE\n#define FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS\n'
INC={E8[0]:'#include "fable_string.h"\n#include "engine/CThingComponentSet.h"\n',NV[0]:'#include "engine/CSmallVector.h"\nclass CANavQuadTreeNode;\n',EV[0]:'#include "engine/CSmallVector.h"\n#include "engine/NAnimationEvents_CEvent.h"\n'}
TEST='''// Behaviour test of 0x%s, %s, run on the row's own object.
// Expected from the code of Fable.exe: the block goes back with delete[], a null pointer too, while the pointer and the size still stand; then both become 0. No other byte changes.
#include <malloc.h>
#include <stdio.h>
#include <string.h>
static int g_frees; static void* g_freed; static char g_object[16];
void __cdecl operator delete[](void* p) { ++g_frees; g_freed = p; if (*(void**)(g_object + 4) != p || g_object[8] == 0) g_frees = 100; }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=%s")
int main()
{
    int fails = 0; static char block[8];
    for (int run = 0; run < 2; ++run) {
        memset(g_object, 0x5B, sizeof g_object); *(void**)(g_object + 4) = run ? block : 0; g_frees = 0;
        char* level = (char*)_alloca(16); Function(g_object + 4); if (level - (char*)_alloca(16) != 16) { ++fails; printf("run %%d: the stack moved\\n", run); }
        if (g_frees != 1 || g_freed != (run ? block : 0)) { ++fails; printf("run %%d: freed %%d times, %%p\\n", run, g_frees, g_freed); }
        for (int i = 0; i < 16; ++i) if (g_object[i] != (i >= 4 && i < %d ? 0 : 0x5B)) { ++fails; printf("run %%d: byte %%d is %%d\\n", run, i, g_object[i]); }
    }
    printf(fails ? "FAIL\\n" : "%s\\n"); return fails ? 1 : 0;
}
'''
LF={'Clear':'?Clear@?$CSmallVector@%s@@IAEXXZ','clear':'?clear@?$CSmallVector@%s@@QAEXXZ','~':'??1?$CSmallVector@%s@@QAE@XZ'}; MEM={'~':'~CSmallVector','Clear':'Clear','clear':'clear'}
LEAF={a:LF[f]%m for a,((t,m,ob),f,why) in T.items()}
def text(a):
    (t,m,ob),f,why=T[a]; N=32 if t==EV[0] else 8; R=UNIT[PAR[a]]
    x='// CSmallVector<%s, %d>::%s() -- release the block with delete[] and clear the pointer and the size\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, thiscall; no caller. Callee: operator delete[] 0x00BFEB1C.\n'%(t,N,MEM[f],LEAF[a],a.upper(),29 if N==32 else 26)+why
    if PAR[a]!=a: return x+'// Option S thin row: VC7.1 writes the function in the object of 0x%s, included below; no code of its own.\n#include "../src/compiled/%s"\n'%(PAR[a].upper(),info(PAR[a])[0])
    return x+'// Unit: '+', '.join('%s 0x%s'%(MEM[T[r][1]],r.upper()) for r in R[1:])+(' is a thin row' if len(R)==2 else ' are thin rows')+' of this file.\n'+NEED[t]+SW+INC[t]+''.join('template %sCSmallVector<%s, %d>::%s();\n'%('' if T[r][1]=='~' else 'void ',t,N,MEM[T[r][1]]) for r in R)
if __name__=='__main__':
    only=os.environ.get('ONLY','').split()
    for a,((t,m,ob),f,why) in T.items():
        if only and a not in only: continue
        N=32 if t==EV[0] else 8; S,TS,P=info(a); put('src/compiled/'+S,text(a)); put('tests/'+TS,TEST%(a.upper(),'CSmallVector<%s, %d>::%s'%(t,N,MEM[f]),LEAF[a],12 if N==32 else 9,P))
    if os.environ.get('TEXT'): sys.exit()
    for a in T:
        if only and a not in only: continue
        S,TS,P=info(PAR[a])[0],*info(a)[1:]; o=K+'o/%s.obj'%PAR[a]
        if PAR[a]==a:
            os.path.exists(o) and os.remove(o); r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',K+'st/rebuild/src/compiled/'+S,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],FABLE_HDR_OVERLAY=K+'st/rebuild/include'),capture_output=True,text=True)
        if not os.path.exists(o): print(a,'NO OBJECT',(r.stdout+r.stderr)[-500:]); continue
        F=funcs(o); q=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',o,K+'st/rebuild/tests/'+TS,P,K+'w_'+a],capture_output=True,text=True); print(a,Z7.eq(F[LEAF[a]][1],F[LEAF[a]][2],int(a,16)) or 'EQ','sel',F[LEAF[a]][0],'of',len(F),'| order',' '.join(k[1:7] for k in F),'|',(q.stdout+q.stderr)[:200].strip())
