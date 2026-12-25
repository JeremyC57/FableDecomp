// CTCPhysicsBase::SetThingStandingOn(const CTCPhysicsBase* other) const -- tell the parent thing which thing it stands on: the other body's parent thing, or none
// Leaf: ?SetThingStandingOn@CTCPhysicsBase@@QBEXPBV1@@Z
// Name: Ego_r.pdb and FableWin.pdb.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AF6D0, 40 bytes. Callee: CThing::SetThingStandingOn, slot 37 (+0x94) of the parent thing.
// Shape: VC7.1 turns both calls into an overwrite of the argument slot and a tail jump through the class table.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SETTHINGSTANDINGON
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"

void CTCPhysicsBase::SetThingStandingOn(const CTCPhysicsBase* other) const
{
    if (other)
        ParentThing->SetThingStandingOn(other->ParentThing);
    else
        ParentThing->SetThingStandingOn(0);
}
