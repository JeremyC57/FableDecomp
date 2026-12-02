// Leaf: ?SetLeaveExperienceOrbsOverride@CThingCreatureBase@@QAEX_N@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEAVEORBS
#include "engine/CThingCreatureBase.h"

// The original spell scripts odr-use this shared inline member. Its address
// gives this owner the same 28-byte pick-any definition as those compilands.
#if defined(__GNUC__)
__attribute__((used))
#endif
static void (CThingCreatureBase::*SetLeaveExperienceOrbsOverride)(bool) =
    &CThingCreatureBase::SetLeaveExperienceOrbsOverride;
