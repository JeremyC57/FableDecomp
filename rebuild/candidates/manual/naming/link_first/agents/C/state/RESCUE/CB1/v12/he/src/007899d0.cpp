// CTCHeroRangedAttacks::AttemptToLoadRangedWeapon() -- the fire cycle begins and the hero aims
// Leaf: ?AttemptToLoadRangedWeapon@CTCHeroRangedAttacks@@QAEXXZ
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"

void CTCHeroRangedAttacks::AttemptToLoadRangedWeapon()
{
    FireCycleInProgress = true;
    Aiming = true;
}
