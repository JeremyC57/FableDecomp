// CTCWeapon::IsCapableOfStealthAttackBy(const CThing& thing) const: only a melee weapon (definition type 0) can make a stealth attack, and only for a thing that may use it.
// Leaf: ?IsCapableOfStealthAttackBy@CTCWeapon@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DAD60, length 58 bytes. Name: all three PDBs.
// Callee: IsUsableBy 0x005DAB10. Layout: CTCWeapon::WeaponDef +0x0C, CWeaponDef::Type +0x28.
// Shape: FableWin.pdb asks `GetWeaponType() == 0`; the compiler has expanded GetWeaponType (0x005DA7D0) here, so its counted copy stands in the row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_MEMBERS
#define FABLE_RETAIL_CTCWEAPON_ONCREATE
#define FABLE_RETAIL_CTCWEAPON_ISCAPABLEOFSTEALTHATTACKBY_DECL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CWeaponDef.h"
#include "engine/CTCWeapon.h"

bool CTCWeapon::IsCapableOfStealthAttackBy(const CThing& thing) const
{
    long weapon_type;
    {
        CDefPointer<const CWeaponDef> weapon_def(WeaponDef);
        weapon_type = weapon_def->Type;
    }
    if (weapon_type == 0)
        return IsUsableBy(thing);
    return false;
}
