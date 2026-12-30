// CTCWeapon::GetAnimationSpeedValue() const: the animation speed of the weapon definition, read through a counted copy of the definition pointer.
// Leaf: ?GetAnimationSpeedValue@CTCWeapon@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DA850, length 32 bytes. Name: all three PDBs.
// Layout: CTCWeapon::WeaponDef +0x0C, CWeaponDef::AnimationSpeedVal +0x40. Same form as the sibling row 0x005DA920 (FableWin.pdb: GetWeaponDef()->AnimationSpeedVal).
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
#define FABLE_RETAIL_CTCWEAPON_GETANIMATIONSPEEDVALUE_DECL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CWeaponDef.h"
#include "engine/CTCWeapon.h"

float CTCWeapon::GetAnimationSpeedValue() const
{
    CDefPointer<const CWeaponDef> weapon_def(WeaponDef);
    return weapon_def->AnimationSpeedVal;
}
