// CTCWeapon::GetWeaponClass() const: the class of the weapon definition, read through a counted copy of the definition pointer.
// Leaf: ?GetWeaponClass@CTCWeapon@@QBE?AW4EWeaponClass@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DA7F0, length 32 bytes. Name: all three PDBs.
// Layout: CTCWeapon::WeaponDef +0x0C, CWeaponDef::Class +0x2C. Same form as the sibling row 0x005DA920.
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
#define FABLE_RETAIL_CTCWEAPON_GETWEAPONCLASS_DECL
#include "fable_string.h"
#include "engine/EWeaponClass.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CWeaponDef.h"
#include "engine/CTCWeapon.h"

EWeaponClass CTCWeapon::GetWeaponClass() const
{
    CDefPointer<const CWeaponDef> weapon_def(WeaponDef);
    return weapon_def->Class;
}

// 0x005DAA40 (its row includes this file); the call above is expanded there.
bool CTCWeapon::IsProjectileWeapon() const
{
    return GetWeaponClass() == WC_PROJECTILE;
}
