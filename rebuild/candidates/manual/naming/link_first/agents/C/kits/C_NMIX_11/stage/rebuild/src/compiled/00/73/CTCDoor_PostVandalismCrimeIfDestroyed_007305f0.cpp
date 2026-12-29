// CTCDoor::PostVandalismCrimeIfDestroyed() const -- whether destroying this door counts as vandalism: the door's definition says so
// Leaf: ?PostVandalismCrimeIfDestroyed@CTCDoor@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007305F0, 20 bytes: PDef +0x20, then CDoorDef::PostVandalismCrimeIfDestroyed +0x38.
// Name: Ego_r.pdb and FableWin.pdb. Shape: FableWin.exe 0x0257FAA0 tests Get() and then the flag through operator->; the two returns are written out.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDOORDEF
#define FABLE_RETAIL_CDOORDEF_MEMBERS
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CTCDOOR_POSTVANDALISMCRIMEIFDESTROYED_DECL
#include "fable_string.h"
#include "engine/CDoorDef.h"
#include "engine/CTCDoor.h"

bool CTCDoor::PostVandalismCrimeIfDestroyed() const
{
    if (PDef.Get() && PDef->PostVandalismCrimeIfDestroyed)
        return true;
    else
        return false;
}
