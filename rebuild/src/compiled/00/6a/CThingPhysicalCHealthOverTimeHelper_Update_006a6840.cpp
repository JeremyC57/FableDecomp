// Leaf: ?Update@CHealthOverTimeHelper@CThingPhysical@@QAEXAAV2@@Z
// Flags: /O2 /Oy /W3
// Same per-frame share as the inlined call in WorldUpdate at 006A6880.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_INTERNALMODIFYHEALTH
#define FABLE_RETAIL_HEALTH_HELPER_UPDATE_PASS33
#include "fable_string.h"
#include "engine/CThingPhysical.h"
FABLE_STATIC_ASSERT_AT(14, sizeof(CThingPhysical::CHealthOverTimeHelper) == 8);

void CThingPhysical::CHealthOverTimeHelper::Update(CThingPhysical& thing)
{
    float share = HealthLeftToAdd / FramesLeftForAddingHealth;
    thing.InternalModifyHealth(share, true);
    HealthLeftToAdd -= share;
    --FramesLeftForAddingHealth;
}
