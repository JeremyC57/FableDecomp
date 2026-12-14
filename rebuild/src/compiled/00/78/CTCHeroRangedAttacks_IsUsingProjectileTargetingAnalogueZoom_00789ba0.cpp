//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00789ba0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
