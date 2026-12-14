// CPhysicsMesh::GetNavigationLevelAt(const C3DVector& position) -- the level number of the first navigation-level record (16 bytes: level, containment volume) whose volume contains the position, else 0
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A73D10, length 88 bytes.
// Callees: the record volume's containment test @ 0x00A2E710 (`__fastcall`, one `const C3DVector&`,
// bool result; the manifest label `_Cons_val<...>` is a propagated template name).
// Shape: the record array lives at +0x54/+0x58 (count = byte difference `sar 4`); the count is
// tested for zero before the counted loop (whose own `jle` entry test survives); the array start
// is re-read from `this` every iteration (the call may change it; `this` spilled to the `push ecx`
// slot under register pressure), while the found record is a reference local so its level is read
// back through the same pointer after the call (`mov eax,[esi]`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a73d10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetNavigationLevelAt@CPhysicsMesh@@QBEJABVC3DVector@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_MESH_VOLUME_POINT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#include "engine/C3DMeshVolume.h"
#include "engine/CContainmentVolume.h"
#include "engine/C3DVector.h"
#include "engine/CPhysicsMesh.h"

long CPhysicsMesh::GetNavigationLevelAt(const C3DVector& position) const
{
    long count = NavigationContainmentVolumes.size();
    if (count) {
        for (long i = 0; i < count; ++i) {
            const std::pair<long, C3DMeshVolume>& level = NavigationContainmentVolumes[i];
            if (level.second.IsContainingPoint(position))
                return level.first;
        }
    }
    return 0;
}
