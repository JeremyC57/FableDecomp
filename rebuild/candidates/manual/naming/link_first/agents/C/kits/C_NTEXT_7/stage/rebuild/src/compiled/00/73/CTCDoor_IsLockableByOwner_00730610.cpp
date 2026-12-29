// CTCDoor::IsLockableByOwner() const -- false when the door's definition forbids its owner to lock it
// Leaf: ?IsLockableByOwner@CTCDoor@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00730610.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDOORDEF
#define FABLE_RETAIL_CDOORDEF_MEMBERS
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CTCDOOR_ISLOCKABLEBYOWNER_DECL
#include "engine/CDoorDef.h"
#include "engine/CTCDoor.h"

bool CTCDoor::IsLockableByOwner() const
{
    if (PDef.Get() != 0)
        return !PDef->PreventLockingByOwner;
    return true;
}
