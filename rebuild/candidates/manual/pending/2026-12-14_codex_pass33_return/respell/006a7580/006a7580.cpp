// Leaf: ??RCThingFilter_IsThingAbleToBeEngagedInCombat@@QBE_NABVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_TARGET_FILTER_ENGAGED_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NCreatureMode.h"
#include "engine/CThingFilter_IsThingAbleToBeEngagedInCombat.h"

bool CThingFilter_IsThingAbleToBeEngagedInCombat::operator()(const CThing& thing) const
{
    return NCreatureMode::IsAbleToBeEngagedInCombat(thing);
}
