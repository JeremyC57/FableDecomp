// CTCBerserk::IncreaseBerserkDamageToMeMultiplier() -- one more hit: the def's addition per hit goes onto the damage-to-enemy multiplier
// Leaf: ?IncreaseBerserkDamageToMeMultiplier@CTCBerserk@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078BEC0, length 16 bytes.
// Name: both PDBs have only this one Increase.. member, and Ego_r has it at the same place of the class (before GetWeaponTrailAttack); the bytes add to +0x28,
// which is BerserkDamageToEnemy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBERSERK_HIT_EFFECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#include "engine/CThing.h"
#include "engine/CTCBerserk.h"
#include "engine/CSpecialAbilitiesBerserkDef.h"

void CTCBerserk::IncreaseBerserkDamageToMeMultiplier()
{
    BerserkDamageToEnemy += PDef->BerserkDamageToEnemyMultiplierAdditionPerHit;
}
