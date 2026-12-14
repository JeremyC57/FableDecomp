// CThingFilter_HasBuildingAsHome::operator()  @ 006a7f70
// bool __fastcall op()(CThingFilter_HasBuildingAsHome* this, CThingAICreature* creature)
//   push esi; mov esi,ecx; mov ecx,[esp+8]; add ecx,0x168; call 0xa01b50
//   sub eax,[esi]; neg;sbb;inc  -> (call(creature+0x168) == this->field0)
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   the __fastcall member at 0xa01b50 on the object living at creature+0x168
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a7f70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??RCThingFilter_HasBuildingAsHome@@QBE_NABVCThingAICreature@@@Z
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
#include "engine/CThingFilter_HasBuildingAsHome.h"

bool CThingFilter_HasBuildingAsHome::operator()(const CThingAICreature& creature) const
{
    return creature.GetHomeBuilding() == &HomeBuilding;
}
