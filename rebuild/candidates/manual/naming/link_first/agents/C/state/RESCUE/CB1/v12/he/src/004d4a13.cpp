// CTCHeroRangedAttacks::Alloc(CThing& thing) -- a new component for the thing
// Leaf: ?Alloc@CTCHeroRangedAttacks@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4A13, 29 bytes, __fastcall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: operator new 0x00BFEA1A, the constructor 0x00789BB0.
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"

#pragma optimize("s", on)
CTCBase* FABLE_FASTCALL CTCHeroRangedAttacks::Alloc(CThing& thing)
{
    return new CTCHeroRangedAttacks(thing);
}
