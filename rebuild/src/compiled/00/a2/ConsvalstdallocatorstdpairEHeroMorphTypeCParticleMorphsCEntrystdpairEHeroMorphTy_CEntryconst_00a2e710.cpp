// Retail 00a2e710: mov ecx,[ecx+4]; jmp 0xa75430
// VOID tail-jmp forwarder: forwards *(void**)(self+4) to an extern __fastcall target.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a2e710 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsContainingPoint@C3DMeshVolume@@QBE_NABVC3DVector@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_MESH_VOLUME_POINT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#include "engine/C3DMeshVolume.h"
#include "engine/CContainmentVolume.h"
#include "engine/C3DVector.h"

bool C3DMeshVolume::IsContainingPoint(const C3DVector& point) const
{
    return ConvexVolume->IsContainingPoint(point);
}
