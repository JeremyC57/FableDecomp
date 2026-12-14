// CThingFilter_HasBuildingAsWorkPlace::operator()  @ 006a7f90
// return ((CBaseIntelligentPointer*)((char*)creature + 0x170))->GetId() == this->m_expected;
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a7f90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
