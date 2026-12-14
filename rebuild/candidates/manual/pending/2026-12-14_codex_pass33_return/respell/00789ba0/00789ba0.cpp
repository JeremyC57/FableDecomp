// Leaf: ?IsUsingProjectileTargetingAnalogueZoom@CTCHeroRangedAttacks@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHERORANGEDATTACKS_GETSHOTBUILDUPTIME_OUT_OF_LINE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CHeroCombatDef.h"

bool CTCHeroRangedAttacks::IsUsingProjectileTargetingAnalogueZoom() const
{
    return PHeroCombatDef->ProjectileTargetingUseAnalogueZoom ? true : false;
}
