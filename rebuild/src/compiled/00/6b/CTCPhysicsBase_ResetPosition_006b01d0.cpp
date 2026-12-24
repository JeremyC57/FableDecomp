// CTCPhysicsBase::ResetPosition(const C3DVector&) -- sets the position and the old one (no interpolation), and marks the thing as moved
// Leaf: ?ResetPosition@CTCPhysicsBase@@UAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B01D0, 54 bytes, thiscall; slot 31 of the class tables of the physics components.
// Name: Ego_r.pdb and FableWin.pdb. The row had a derived class of its own.
// Callees: SetPosition (slot 30, here 0x006B0C10) through the class table, CThing::SetAsFrameUpdated @ 0x004C7C40.
// Shape: the argument kept in edi across the virtual call; the flag set as mov al / or al,1 / mov around the epilogue pops.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"

void CTCPhysicsBase::ResetPosition(const C3DVector& pos)
{
    SetPosition(pos);
    OldPosition = pos;
    ParentThing->SetAsFrameUpdated();
    Moving = true;
}
