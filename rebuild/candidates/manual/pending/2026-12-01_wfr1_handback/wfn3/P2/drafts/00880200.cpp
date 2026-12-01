// CTCPhysicsBase::GetGroundSizeZAt(const C3DVector& pos) const -- the landscape height under a position: the world map's ground height
// Leaf: ?GetGroundSizeZAt@CTCPhysicsBase@@IBEMABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00880200, 20 bytes, `ret 4`: the argument pushed first, then the const GetWorldMap call and the
//   ground-height call on its result.
// Identity (wfn3, 2026-12-01): Ego_r.pdb / FableWin.pdb ?GetGroundSizeZAt@CTCPhysicsBase@@IBEMABVC3DVector@@@Z (protected const), the
//   forwarder to CWorldMap::GetGroundSizeZAt. It was landed as CSpellContainerList::AddChild over two free stubs; the PDB AddChild is
//   NUISystem::CSpellContainerList's virtual (Ego_r 0x005BED50), not this body. The landed callers 0x008E5480 and 0x007243C0 bound it as
//   ?GetGroundHeight@CTCPhysicsBase@@QAEMABVC3DVector@@@Z (in no PDB set); they and engine/CTCPhysicsBase.h's
//   FABLE_RETAIL_CTCPHYSICSBASE_GROUNDHEIGHT declaration are respelled in the same unit.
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

float CTCPhysicsBase::GetGroundSizeZAt(const C3DVector& pos) const
{
    return GetWorldMap().GetGroundSizeZAt(pos);
}
