// CTCHeroRangedAttacks::ResetProjectileTargetingZoomParameter() -- the zoom starts at 0 when the definition has the analogue zoom, else at 1
// Leaf: ?ResetProjectileTargetingZoomParameter@CTCHeroRangedAttacks@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789B00, 33 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CHeroCombatDef.h"

void CTCHeroRangedAttacks::ResetProjectileTargetingZoomParameter()
{
    if (!PHeroCombatDef.IsNull() && PHeroCombatDef->ProjectileTargetingUseAnalogueZoom) {
        ProjectileWeaponZoomParameter = 0.0f;
        return;
    }
    ProjectileWeaponZoomParameter = 1.0f;
}
