// CThingObject::IsFrameUpdated() const -- the object needs frame updates when CThing says so, when it is being carried (its CTCCarryable has a
// carrying component), or when its physics is moving. CThingObject vtable 0x01264DCC slot 44.
// Leaf: ?IsFrameUpdated@CThingObject@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007040E0, length 106 bytes (+ int3 padding). Name: Ego_r.pdb + FableWin.pdb
//   ?IsFrameUpdated@CThingObject@@UBE_NXZ, declared by engine/CThingObject.h FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED (agent BEH15, add-only).
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const @ 0x004365B0 (the expanded PeekTC<const CTCCarryable>, interface 71
//   TCI_CARRYABLE = bit 7 of the UsingComponents dword +0x28), ?IsFrameUpdated@CThing@@UBE_NXZ @ 0x004C7BF0 (the qualified base call).
// Agent BEH15 port (R522-7, run rs44 with the slot-44 owner): the row-local CThing (no vptr), CTC47 and CTCPhysicsBase stand-ins and the
//   GetInterface template are gone: engine/CThingObject.h over engine/CThing.h FABLE_RETAIL_CTHING_ORIGINAL_VTABLE + _GETTC_EXPANDED (PeekTC),
//   engine/CTCCarryable.h IsCarried (PCarryingTC +0x10, FABLE_RETAIL_CTCCARRYABLE_ISCARRIED), engine/CTCPhysicsBase.h _MOVE_ACCESSORS IsMoving (FableWin inline, Moving +0x3c bit 0).
// Shape: the carried test is a bool local computed first (bl: `mov bl,1 ; jmp` / `xor bl,bl`); the result is one `||` return.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_MOVE_ACCESSORS
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCCARRYABLE_ISCARRIED
#define FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCarryable.h"
#include "engine/CThingObject.h"

bool CThingObject::IsFrameUpdated() const
{
    const CTCCarryable* carryable;
    bool carried = PeekTC(&carryable) && carryable->IsCarried();
    return CThing::IsFrameUpdated() || carried || PhysicsTC->IsMoving();
}
