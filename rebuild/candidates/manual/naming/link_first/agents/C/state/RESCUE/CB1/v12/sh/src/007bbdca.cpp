// NThingShot::CTCShotDefinitionTearInGround::UpdateMovement() -- keeps the shot on the ground: gravity off, height of the ground at its place
// Leaf: ?UpdateMovement@CTCShotDefinitionTearInGround@NThingShot@@MAEXXZ
// Retail: Fable.exe 0x007BBDCA, 90 bytes. Slot 35 of the class table 0x0123CF9C (CTCShotDefinitionTearInGround).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CTCBase::GetWorldMap 0x00686D30, CWorldMap::GetGroundSizeZAt 0x0063A300.
// Slots 38 and 30 of the thing's physics component are EnableGravity(bool) and SetPosition(const C3DVector&).
// Size mode with a frame pointer (`#pragma optimize("y", off)` and `("s", on)`), as the entry at an odd address and `leave` show.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CWORLDMAP
#include "engine/NThingShot_CTCShotDefinitionTearInGround.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorldMap.h"
#pragma optimize("s", on)

void NThingShot::CTCShotDefinitionTearInGround::UpdateMovement()
{
    ParentThing->GetPhysicsTC()->EnableGravity(false);
    C3DVector position = ParentThing->GetPhysicsTC()->GetPosition();
    position.Z = GetWorldMap().GetGroundSizeZAt(position);
    ParentThing->GetPhysicsTC()->SetPosition(position);
}
