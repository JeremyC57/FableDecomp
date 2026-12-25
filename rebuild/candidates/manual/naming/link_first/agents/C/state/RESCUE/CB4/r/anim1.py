import glob,re
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/O_ANIM/'
B=['FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR','FABLE_RETAIL_C3DANIMATIONSTATE','FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS','FABLE_RETAIL_C3DANIMATIONSTATEALPHA','FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32']
def H(extra=(),inc='engine/C3DAnimationStateAlpha.h'):
    d=''.join('#define %s%s\n'%(x,'   // C3DAnimationStateAlpha\'s own slots 2 and 5' if x.endswith('PASS32') else '') for x in B+list(extra))
    return d+'#include "fable_compiler.h"\n#include "rebuild_abi.h"\n#include "engine/CIVCountedPointeeBase.h"\n#include "%s"\n'%inc
def src(a): return open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read()
def cut(a,extra=(),end='namespace std {'):
    t=src(a); i=t.index('class CIVCountedPointeeBase {'); j=t.index(end,i)
    pre=t[:i].replace('#include "fable_compiler.h"\n','')
    k=pre.index('\n',pre.rindex('\n//')+1 if '\n//' in pre else 0)+1
    # defines go above the first code line
    lines=pre.split('\n'); n=0
    while n<len(lines) and (lines[n].startswith('//') or not lines[n].strip()): n+=1
    t='\n'.join(lines[:n])+('\n' if n else '')+H(extra)+'\n'.join(lines[n:])+t[j:]
    open(K+'src/%s.cpp'%a,'w').write(t)
if __name__=='__main__':
    for a in '00a3cb90 00a3cbe0 00a3cc30 00a3d060 00a3d190'.split(): cut(a)
    cut('00a3d570',['FABLE_RETAIL_C3DANIMATIONSTATE_DEFAULT','FABLE_RETAIL_C3DANIMATIONSTATEALPHA_CTOR'])
    cut('00a9f0d0',['FABLE_RETAIL_C3DANIMATIONSTATEALPHA_INDEX_CTOR'],'class C3DAnimationBlendState { public:')
    t=src('00a3c3b0'); a='#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA_CTOR\n'; assert a in t
    open(K+'src/00a3c3b0.cpp','w').write(t.replace(a,a+"#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32   // C3DAnimationStateAlpha's own slots 2 and 5\n"))
    # 0070c900: the shared headers, as in the drafts of 0070cad0 / 0070cc70
    t=src('0070c900'); i=t.index('#define CIVCountedPointeeBase CIVCountedPointeeBaseLayout'); j=t.index('CIVCountedPointer<C3DAnimationStateBase> CAnimSet::GetMeshAnim(float fraction) const\n')
    d=open(K+'src/0070cad0.cpp').read(); inc=d[d.index('#define FABLE_RETAIL_DEF'):d.index('CIVCountedPointer<C3DAnimationStateBase> CAnimSet::GetStart')].replace('#define FABLE_RETAIL_CANIMSET_START_END_MESH_PASS33\n','')
    open(K+'src/0070c900.cpp','w').write(t[:i]+inc+t[j:])
    # 00a3c260
    t=src('00a3c260'); i=t.index('#include <stddef.h>')
    sw='''FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR FABLE_RETAIL_CIVCOUNTEDPOINTER FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT FABLE_RETAIL_C3DANIMATIONSTATE FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS FABLE_RETAIL_C3DANIMATIONSTATEALPHA FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA'''.split()
    open(K+'src/00a3c260.cpp','w').write(t[:i]+''.join('#define %s\n'%x for x in sw)+'''#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/C3DAnimationState.h"
#include "engine/C3DAnimationBlendState.h"

void C3DAnimationBlendState::SetBaseAnimation(const C3DAnimationState& state)
{
    MakeOwnCopyOfData();
    Data->BaseAnimation.Reset(new C3DAnimationState(state));
}
''')
    h=open('rebuild/include/engine/C3DAnimationBlendState.h').read(); a='    class CSharedData : public CIVCountedPointeeBase {\n'; assert h.count(a)==1
    open(K+'hdr/C3DAnimationBlendState.h','w').write(h.replace(a,'#ifdef FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA_ACCESS   // opt-in (row 0x00A3D460): its emission helper names the private class\npublic:\n#endif\n'+a))
    u=src('00a3d460'); c=[l for l in u[:u.index('#include')].split('\n') if l.startswith('//')]
    n=[i for i,l in enumerate(c) if l.startswith('// Shape')][0]
    c=c[:n]+['// Shape: the implicit destructor (compiler-made in Ego_r.pdb and FableWin.pdb), so no store of its own class table; the order is SkeletalMorph, CombinationBlends, BaseAnimation, base.',
      '// Leaf: ??1CSharedData@C3DAnimationBlendState@@UAE@XZ']
    sw='''FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR FABLE_RETAIL_CIVCOUNTEDPOINTER FABLE_RETAIL_C3DANIMATIONSTATE FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS FABLE_RETAIL_C3DANIMATIONSTATEALPHA FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32 FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA_ACCESS'''.split()
    open(K+'src/00a3d460.cpp','w').write('\n'.join(c)+'\n'+''.join('#define %s\n'%x for x in sw)+'''#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/C3DAnimationBlendState.h"

// Emission harness (not retail code, not graded): destroying the object by name makes VC7.1 emit the out-of-line implicit destructor.
void DestroyOne(C3DAnimationBlendState::CSharedData* data)
{
    data->C3DAnimationBlendState::CSharedData::~CSharedData();
}
''')
    open(K+'src/00a3d440.cpp','w').write('''// C3DAnimationBlendState::CSharedData's deleting destructor: slot 0 of the class table 0x0129D1F8.
// Leaf: ??_GCSharedData@C3DAnimationBlendState@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3D440, length 30 bytes (+ int3 padding).
// Evidence: Ego_r.pdb 0x00B97B40 (FableWin.pdb has the vector form 0x031FFD90); it calls ~CSharedData 0x00A3D460.
// Thin row: the function stands in the unit of 0x00A3C1A0, which writes the class table; no code of its own here.
#include "../src/compiled/%s"
'''%glob.glob('rebuild/src/compiled/*/*/*_00a3c1a0.cpp')[0][len('rebuild/src/compiled/'):])
    open(K+'src/00710900.cpp','w').write('''// C3DAnimationTransitionState::~C3DAnimationTransitionState() -- release EndState (+0x0C) and StartState (+0x08), then the CIVCountedPointeeBase part stores its class table 0x012354D0
// Leaf: ??1C3DAnimationTransitionState@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00710900, length 59 bytes. Its one caller is the deleting destructor 0x007108E0, slot 0 of the class table 0x01265144.
// Evidence: FableWin.pdb 0x01E96070 has the name; Ego_r.pdb and FableWin.pdb record the destructor as compiler-made.
// Shape: the implicit destructor, so no store of its own class table; the two releases with `mov dword ptr [esi+N],0`.
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#include "engine/C3DAnimationTransitionState.h"

// Emission harness (not retail code, not graded): destroying the object by name makes VC7.1 emit the out-of-line implicit destructor.
void DestroyOne(C3DAnimationTransitionState* state)
{
    state->C3DAnimationTransitionState::~C3DAnimationTransitionState();
}
''')
    open(K+'src/007108e0.cpp','w').write('''// C3DAnimationTransitionState's deleting destructor: slot 0 of the class table 0x01265144.
// Leaf: ??_GC3DAnimationTransitionState@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007108E0, length 30 bytes (+ int3 padding).
// Evidence: Ego_r.pdb 0x005791F0; it calls ~C3DAnimationTransitionState 0x00710900.
// Thin row: the function stands in the unit of 0x00A3BE70, which writes the class table; no code of its own here.
#include "../src/compiled/%s"
'''%glob.glob('rebuild/src/compiled/*/*/*_00a3be70.cpp')[0][len('rebuild/src/compiled/'):])
