// CTCHeroRangedAttacks::IncrementProjectileWeaponMode() -- the next zoom step of the first-person mode; after the last one the mode ends
// Leaf: ?IncrementProjectileWeaponMode@CTCHeroRangedAttacks@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789C90, 39 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: ResetProjectileWeaponMode 0x00789B30 (a jump).
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CHeroCombatDef.h"

void CTCHeroRangedAttacks::IncrementProjectileWeaponMode()
{
    ++ProjectileWeaponFirstPersonZoomModeIndex;
    if (ProjectileWeaponFirstPersonZoomModeIndex == PHeroCombatDef->ProjectileWeaponFirstPersonModeMaxFOVValues.size())
        ResetProjectileWeaponMode();
}
