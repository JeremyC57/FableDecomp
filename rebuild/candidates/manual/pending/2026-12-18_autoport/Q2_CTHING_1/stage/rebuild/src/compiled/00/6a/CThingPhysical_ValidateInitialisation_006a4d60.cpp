// CThingPhysical::ValidateInitialisation() -- when virtual slot 17 holds and the thing has a physics component, the component's position must lie inside the world map; true otherwise
// Leaf: ?ValidateInitialisation@CThingPhysical@@IAE_NXZ
// NF236 (2026-11-22, q12667): leaf-only self respell onto the Ego_r.pdb + FableWin.pdb spelling (access); 0x00666310 / 0x007032F0 bind it; 0x006A9EF0 / 0x00833A70 still bind a CThingCreatureBase stand-in (NAME_FIXES).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A4D60, length 47 bytes (called from 0x006665DA, 0x006AA0D4, 0x00703356, 0x00833A9B).
// Callees: this's virtual slot 17 (+0x44), CThing::GetWorldMap() @ 0x004C79D0 (the definition manager's +0xd0
// world map; manifest "CViewBase::GetDisplayEngine" is propagated), CWorldMap::IsPosInMap(const C3DVector&) @ 0x004FC600.
// Layout: PhysicsTC +0x60 (PDB +0x70), its position (C3DVector) at +0xc.
// Shape: the position argument is pushed before the world-map fetch; the failing test returns the
// callee's own zero `al` (`if (!x) return false;` lets VC reuse it), the shared `mov al,1` tail
// serves both skipped tests.
// Naming (PLAN7 Q2 class:CThing): was a row-local CThingPhysical / CWorldMap / CTCPhysicsBase model. Now on the shared headers (the
//   0x006A5D90 recipe), so the callee is CThing's protected ?GetWorldMap@CThing@@IAEAAVCWorldMap@@XZ (0x004C79D0, Ego_r.pdb) and
//   slot 17 is CThing::IsToBePlacedInMap (FABLE_RETAIL_CTHING_ISPLACED).
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_LEVELSCRIPT
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_ISPLACED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorldMap.h"

bool CThingPhysical::ValidateInitialisation()
{
    if (IsToBePlacedInMap() && PhysicsTC != 0) {
        if (!GetWorldMap().IsPosInMap(PhysicsTC->GetPosition()))
            return false;
    }
    return true;
}
