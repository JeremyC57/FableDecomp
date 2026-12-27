// CTCWeapon::CTCWeapon(CThing&) -- the component of a thing: not loaded, never aimed, nothing killed, not wielded
// Leaf: ??0CTCWeapon@@AAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DA6A0, 52 bytes, `ret 4`. Class table: 0x012554FC (RTTI .?AVCTCWeapon@@). One call, at 0x004D3CA3 in Alloc 0x004D3C91.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb; private in the class records.
// Callee: CTCBase::CTCBase 0x00686800.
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

CTCWeapon::CTCWeapon(CThing& thing)
    : CTCBase(thing)
    , ProjectileWeaponLoaded(false)
    , AimingTimeOverride(false)
    , NumThingsKilled(0)
    , TimeWielded(0)
    , Wielded(false)
{
    AimingTime = -1;
}
