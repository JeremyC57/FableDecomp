// Leaf: ??$UpdateScan@V?$list@VCPhysicsMeshObject@@V?$allocator@VCPhysicsMeshObject@@@std@@@std@@@CPhysicsForceModelBase@NCameraModes@@IAEXAAVCPhysicsCollisionPointsObject@1@AAV?$list@VCPhysicsMeshObject@@V?$allocator@VCPhysicsMeshObject@@@std@@@std@@ABVC3DVector@@JM@Z
// Retail-asm: 0x008FC050, Fable.exe, 984 bytes. The next eight bytes are INT3 alignment.
// Inline-budget: T143 leaves the mesh intersection out of line (935 bytes). T144 expands the 108-byte 008FBCB0 copy.
// Flags: /Gr /d2inlT144
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_PASS30
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_UNITSET_ANONYMOUS
#include "engine/NCameraModes_CPhysicsForceModelBase.h"

namespace NCameraModes {
template void CPhysicsForceModelBase::UpdateScan<std::list<CPhysicsMeshObject> >(
    CPhysicsCollisionPointsObject&, std::list<CPhysicsMeshObject>&, const C3DVector&, long, float);
}