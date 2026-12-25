# mksrc2.py : sources of the camera-physics rows on the shared headers
import re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_h/'; C=S+'lanes/CB2/r/C_CAMTAB_1/'
fs={re.search(r'_([0-9a-f]{8})\.cpp$',l)[1]:l for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.splitlines() if re.search(r'_[0-9a-f]{8}\.cpp$',l)}
DEF='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
'''
def head(a):
    out=[]
    for l in open(W+fs[a],encoding='latin-1').read().replace('\r\n','\n').split('\n'):
        if not l.startswith('//'): break
        out.append(l)
    return out
B={}

LEAF='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_SUBCOMPONENT_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR
'''
NM='NCameraModes::'
for a,f,c in (('00850580','GotoOutsideSimple','Cartesian'),('0085c950','Rigid','Rigid')):
    h=[l for l in head(a) if not l.startswith('// Leaf:')]; h.insert(1,f'// Leaf: ??0?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModel{f}@2@VCPhysicsCoord{c}@2@@NCameraModes@@QAE@AAVCBase@1@ABVCGameCameraManager@@@Z')
    B[a]='\n'.join(h)+'\n'+LEAF+f'''#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_DECL_PASS30
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_ATTRACTORS
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_POTENTIAL_OUT_OF_CLASS
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CPhysicsForceModel{f}.h"
#include "engine/NCameraModes_CPhysicsCoord{c}.h"
#include "engine/NCameraModes_CPhysicsLeaf.h"

template NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModel{f},
    NCameraModes::CPhysicsCoord{c}>::CPhysicsLeaf(NCameraModes::CBase&, const CGameCameraManager&);

namespace {{
// Scaffolding, not retail: with this explicit call the compiler emits the destructor and expands it in the deleting destructor.
// Internal to this file; never called.
typedef NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModel{f}, NCameraModes::CPhysicsCoord{c}> CLeaf;
void ReferenceDestructor(CLeaf& a) {{ a.CLeaf::~CLeaf(); }}
}}
'''
for a,t in B.items(): open(C+'e/%s.cpp'%a,'w',encoding='latin-1').write(t)
print(' '.join(B))
