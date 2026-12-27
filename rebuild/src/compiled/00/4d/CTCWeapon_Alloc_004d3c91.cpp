// CTCWeapon::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCWeapon@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D3C91, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x005DA6A0.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_MEMBERS
#define FABLE_RETAIL_CTCWEAPON_ONCREATE
#define FABLE_RETAIL_CTCWEAPON_VSLOTS
#define FABLE_RETAIL_CTCWEAPON_VSLOTS3
#define FABLE_RETAIL_CTCWEAPON_LIFETIME
#include "fable_string.h"
#include "engine/CTCWeapon.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCWeapon::Alloc(CThing& thing)
{
    return new CTCWeapon(thing);
}
