// Leaf: ??RCThingFilter_HasBuildingAsWorkPlace@@QBE_NABVCThingAICreature@@@Z
// Flags: /O2 /Oy /W3
// FableWin distinguishes the two filters by the accessor they call.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_BUILDING_FILTERS_PASS33
#include "engine/CThingAICreature.h"
#include "engine/CThingFilter_HasBuildingAsWorkPlace.h"

bool CThingFilter_HasBuildingAsWorkPlace::operator()(const CThingAICreature& creature) const
{
    return creature.GetWorkBuilding() == &WorkBuilding;
}
