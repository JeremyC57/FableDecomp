"""w12/d4.py : UnitSet of NCameraModes::CPhysicsForceModelBase"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
SW='FABLE_RETAIL_CPHYSICSFORCEMODELBASE_UNITSET_ANONYMOUS'
hdr('engine/NCameraModes_CPhysicsForceModelBase.h',('extern const C3DVector UnitSet[4];\n','''#ifdef %s
// Opt-in (rows that read 0x013893AC): UnitSet stands in the unnamed namespace, as FableWin.pdb has it (its dynamic initializer names it so; a file static
// in Ego_r.pdb and Ego_d.pdb). The four vectors are 0, X, Y, Z. Declaration only.
namespace { extern const C3DVector UnitSet[4]; }                       // 0x013893AC
#else
extern const C3DVector UnitSet[4];
#endif
'''%SW))
D='#define %s\n'%SW
put('008fadb0',('#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_WORLDMAP_SCAN_BODY\n','#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_WORLDMAP_SCAN_BODY\n'+D))
put('008faf70',('#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_CALLER_PASS30\n','#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_CALLER_PASS30\n'+D))
put('008fc050',('#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_PASS30\n','#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_PASS30\n'+D))
for a in ('008fac30','008fbb90'): out(a,get(a))
t=get('008fc430'); h=t[:t.index('#include "rebuild_abi.h"')]
out('008fc430',h+'''#include "rebuild_abi.h"
#pragma intrinsic(sin, cos)
extern "C" double FABLE_CDECL sin(double);
extern "C" double FABLE_CDECL cos(double);
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_WORLDMAP_SCAN_BODY
'''+D+''.join('#define %s\n'%x for x in 'FABLE_RETAIL_CPHYSICSFORCEMODELBASE_POTENTIAL_OUT_OF_CLASS FABLE_RETAIL_C3DVECTOR FABLE_RETAIL_STLP_LIST FABLE_RETAIL_NCAMERAMODES_CBASE_POSITION FABLE_RETAIL_CWORLD FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS'.split())+'''#include "engine/NCameraModes_CPhysicsForceModelBase.h"
#include "engine/CWorld.h"

namespace NCameraModes {
template void CPhysicsForceModelBase::UpdateScan<const CWorldMap>(CPhysicsCollisionPointsObject&, const CWorldMap&, const C3DVector&, long, float);
}
''')
