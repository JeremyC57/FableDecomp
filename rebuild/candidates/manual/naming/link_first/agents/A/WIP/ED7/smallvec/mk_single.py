"""mk.py : the texts, the header and the tests of C_SMALLVEC_1 into st/, compiled and tested"""
import os,re,sys,glob,subprocess; sys.argv=['x','x','x']; import copies7 as Z7; from lib7 import funcs; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_C_SMALLVEC_1/'
CAT=open(W+'rebuild/build_candidates.ps1',errors='replace').read()
def info(a): i=CAT.index("Address = '%s'"%a); e=CAT[i:CAT.index('\n    }',i)]; return [re.search(r"\b%s = '([^']*)'"%k,e)[1] for k in('Source','TestSource','PassPattern')]
def put(f,x): f=K+'st/rebuild/'+f; os.makedirs(os.path.dirname(f),exist_ok=True); open(f,'w').write(x)
H=open(W+'rebuild/include/engine/CSmallVector.h').read(); a='    T* begin() { return Start; }\n'; assert H.count(a)==1
put('include/engine/CSmallVector.h',H.replace(a,'''#ifdef FABLE_RETAIL_CSMALLVECTOR_PUBLIC_CLEAR
    // Opt-in (row 0x00A7DAF0): FableWin.pdb ?clear@?$CSmallVector@PBVCANavQuadTreeNode@@$07@@QAEXXZ; in FableWin.exe (0x03295DF0) it only calls the protected Clear; the release expands Clear in it.
    // Needs FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE, which has the body of Clear.
    void clear() { Clear(); }
#endif
'''+a))
E8=('CThingComponentSet::CEntry','VCEntry@CThingComponentSet@@$07','definition_manager.obj'); NV=('const CANavQuadTreeNode*','PBVCANavQuadTreeNode@@$07','lib_nav_quad_tree.obj'); EV=('NAnimationEvents::CEvent','VCEvent@NAnimationEvents@@$0CA@','tc_sound_player.obj')
LAW='//   In FableWin.exe the destructor calls Clear, and VC7.1 writes the function that is called before its caller (compiled and read, also in the object of 0x0066B370).\n'
T={
'0044c160':(E8,'Clear','''// Name: FableWin.pdb has Clear, ~CSmallVector and ~CThingComponentSet of this vector in definition_manager.obj; in Fable.exe three functions with the same 26 bytes stand among
//   the functions of that object: 0x0044C160, 0x0044F6A0 and 0x00450BA0. The bytes are equal, so the choice between the names rests on the order.
//   In FableWin.exe ~CThingComponentSet calls ~CSmallVector, and that calls Clear; VC7.1 writes the function that is called before its caller (compiled and read).
//   The last of the three is ~CThingComponentSet, known from its caller ~CThingBaseDef 0x00454B4C. So the first is Clear.
'''),
'0044f6a0':(E8,'~','''// Name: FableWin.pdb has Clear, ~CSmallVector and ~CThingComponentSet of this vector in definition_manager.obj; in Fable.exe three functions with the same 26 bytes stand among
//   the functions of that object: 0x0044C160, 0x0044F6A0 and 0x00450BA0. The bytes are equal, so the choice between the names rests on the order.
//   In FableWin.exe ~CThingComponentSet calls ~CSmallVector, and that calls Clear; VC7.1 writes the function that is called before its caller (compiled and read).
//   The last of the three is ~CThingComponentSet, known from its caller ~CThingBaseDef 0x00454B4C. So the second is ~CSmallVector.
'''),
'00a7bf70':(NV,'Clear','''// Name: FableWin.pdb has ~CSmallVector, clear and Clear of this vector in lib_nav_quad_tree.obj; in Fable.exe three functions with the same 26 bytes stand among the functions of
//   that object: 0x00A7BF70, 0x00A7DAD0 and 0x00A7DAF0. The bytes are equal, so the choice between the names rests on the order.
//   In FableWin.exe ~CSmallVector and clear both call Clear; VC7.1 writes the function that is called before its callers (compiled and read). So the first is Clear.
'''),
'00a7daf0':(NV,'clear','''// Name: FableWin.pdb has ~CSmallVector, clear and Clear of this vector in lib_nav_quad_tree.obj; in Fable.exe three functions with the same 26 bytes stand among the functions of
//   that object: 0x00A7BF70, 0x00A7DAD0 and 0x00A7DAF0. The bytes are equal, so the choice between the names rests on the order.
//   FableWin.pdb has ~CSmallVector, clear and resize in this order; here 0x00A7DAD0, this function and resize 0x00A7DB10 stand one behind the other, and Clear comes first (0x00A7BF70).
'''),
'0066c000':(EV,'Clear','''// Name: FableWin.pdb has ~CSmallVector and Clear of this vector in tc_sound_player.obj; in Fable.exe two functions with the same 29 bytes stand among the functions of that object:
//   0x0066C000 and 0x0066C150. The bytes are equal, so the choice between the names rests on the order.
'''+LAW+'''//   So the first is Clear. It was named ~CSmallVector before, by the order of the debug build, which writes the caller first.
//   The order of our object of 0x0066B370 does not fit Fable.exe everywhere: `size`, `allocate` and `operator[]` of its vectors stand elsewhere.
'''),
'0066c150':(EV,'~','''// Name: FableWin.pdb has ~CSmallVector and Clear of this vector in tc_sound_player.obj; in Fable.exe two functions with the same 29 bytes stand among the functions of that object:
//   0x0066C000 and 0x0066C150. The bytes are equal, so the choice between the names rests on the order.
'''+LAW+'''//   So the second is ~CSmallVector. It was named Clear before, by the order of the debug build, which writes the caller first.
//   The order of our object of 0x0066B370 does not fit Fable.exe everywhere: `size`, `allocate` and `operator[]` of its vectors stand elsewhere.
''')}
NEED={E8[0]:'#include <new>\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES\n',NV[0]:'#define FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE\n',EV[0]:'#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29\n'}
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
NM={}
if __name__=='__main__':
    only=os.environ.get('ONLY','').split()
    for a,((t,m,ob),f,why) in T.items():
        if only and a not in only: continue
        N=32 if t==EV[0] else 8; S,TS,P=info(a); leaf={'Clear':'?Clear@?$CSmallVector@%s@@IAEXXZ','clear':'?clear@?$CSmallVector@%s@@QAEXXZ','~':'??1?$CSmallVector@%s@@QAE@XZ'}[f]%m; NM[a]=leaf
        mem={'~':'~CSmallVector'}.get(f,f); sz=29 if N==32 else 26
        x='// CSmallVector<%s, %d>::%s() -- release the block with delete[] and clear the pointer and the size\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, thiscall; no caller. Callee: operator delete[] 0x00BFEB1C.\n'%(t,N,mem,leaf,a.upper(),sz)+why
        x+=NEED[t]+('' if f=='~' else '#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE\n')+('#define FABLE_RETAIL_CSMALLVECTOR_PUBLIC_CLEAR\n' if f=='clear' else '')+INC[t]+'template %sCSmallVector<%s, %d>::%s();\n'%('' if f=='~' else 'void ',t,N,mem)
        if f=='~' and t==EV[0]: x=x.replace(NEED[t],'')
        put('src/compiled/'+S,x); put('tests/'+TS,TEST%(a.upper(),'CSmallVector<%s, %d>::%s'%(t,N,mem),leaf,12 if N==32 else 9,P)); o=K+'o/%s.obj'%a; os.path.exists(o) and os.remove(o)
        r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',K+'st/rebuild/src/compiled/'+S,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],FABLE_HDR_OVERLAY=K+'st/rebuild/include'),capture_output=True,text=True)
        if not os.path.exists(o): print(a,'NO OBJECT',(r.stdout+r.stderr)[-500:]); continue
        F=funcs(o); q=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',o,K+'st/rebuild/tests/'+TS,P,K+'w_'+a],capture_output=True,text=True); print(a,Z7.eq(F[leaf][1],F[leaf][2],int(a,16)) or 'EQ','sel',F[leaf][0],'of',len(F),[k[:60] for k in F if k!=leaf],(q.stdout+q.stderr)[:300].strip())
