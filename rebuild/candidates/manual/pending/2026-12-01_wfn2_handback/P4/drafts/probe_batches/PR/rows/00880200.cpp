// CTCPhysicsBase::GetGroundHeight(const C3DVector& pos) -- the landscape height under a position: the world map's ground height
// Leaf: ?GetGroundHeight@CTCPhysicsBase@@QAEMABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00880200, 20 bytes, `ret 4`: the argument pushed first, then the const GetWorldMap call and the
//   ground-height call on its result.
// Identity (WN2D, 2026-12-01, wfn2 pool 4): Ego_r.pdb / FableWin.pdb ?GetGroundHeight@CTCPhysicsBase@@QAEMABVC3DVector@@@Z, the spelling
//   the landed 0x008E5480 (CTCPhysicsStandard::GetOnSurfaceParameters) and 0x007243C0 already bind here, and engine/CTCPhysicsBase.h's
//   FABLE_RETAIL_CTCPHYSICSBASE_GROUNDHEIGHT declaration (0x00880200). It was landed as CSpellContainerList::AddChild over two free
//   stubs; the PDB AddChild is NUISystem::CSpellContainerList's virtual (Ego_r 0x005BED50), not this body.
// Callees: ?GetWorldMap@CTCPhysicsBase@@IBEABVCWorldMap@@XZ 0x006AF630 (Ego_r.pdb, the const overload; engine/CTCPhysicsBase.h
//   FABLE_RETAIL_CTCPHYSICSBASE_WORLDMAP) and ?GetGroundSizeZAt@CWorldMap@@QBEMABVC3DVector@@@Z 0x0063A300 (Ego_r.pdb, engine/CWorldMap.h).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_WORLDMAP
#define FABLE_RETAIL_CTCPHYSICSBASE_GROUNDHEIGHT
#define FABLE_RETAIL_CWORLDMAP
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CWorldMap.h"
#include "engine/CTCPhysicsBase.h"

float CTCPhysicsBase::GetGroundHeight(const C3DVector& pos)
{
    const CTCPhysicsBase* self = this;   // the const GetWorldMap overload (0x006AF630, PeekWorld + CWorld slot 13)
    return self->GetWorldMap().GetGroundSizeZAt(pos);
}
