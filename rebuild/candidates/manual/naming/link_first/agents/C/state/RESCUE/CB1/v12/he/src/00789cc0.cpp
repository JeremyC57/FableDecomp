// CTCHeroRangedAttacks::GetProjectileWeaponFirstPersonTargetingModeZoomFOV() const -- the angle of view of the present zoom step, in turns
// Leaf: ?GetProjectileWeaponFirstPersonTargetingModeZoomFOV@CTCHeroRangedAttacks@@QBEMXZ
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CHeroCombatDef.h"

float CTCHeroRangedAttacks::GetProjectileWeaponFirstPersonTargetingModeZoomFOV() const
{
    return PHeroCombatDef->ProjectileWeaponFirstPersonModeMaxFOVValues[ProjectileWeaponFirstPersonZoomModeIndex] * (1.0f / 360.0f);
}
