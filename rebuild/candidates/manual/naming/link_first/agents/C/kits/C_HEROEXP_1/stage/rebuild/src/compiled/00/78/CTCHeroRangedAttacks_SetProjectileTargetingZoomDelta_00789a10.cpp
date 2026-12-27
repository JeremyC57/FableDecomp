// CTCHeroRangedAttacks::SetProjectileTargetingZoomDelta(float delta) -- moves the zoom by half of delta, within 0 and 1
// Leaf: ?SetProjectileTargetingZoomDelta@CTCHeroRangedAttacks@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789A10, 64 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"

void CTCHeroRangedAttacks::SetProjectileTargetingZoomDelta(float delta)
{
    ProjectileWeaponZoomParameter += delta * 0.5f;
    if (ProjectileWeaponZoomParameter < 0.0f)
        ProjectileWeaponZoomParameter = 0.0f;
    else if (ProjectileWeaponZoomParameter > 1.0f)
        ProjectileWeaponZoomParameter = 1.0f;
}
