// CThingFilter_IsCreatureType::operator()(const CThingCreatureBase& test_thing) const -- whether the creature's type is the filter's
// Leaf: ??RCThingFilter_IsCreatureType@@QBE_NABVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00982DB0, 23 bytes; no code refers to it.
// Callee: CThingCreatureBase::GetCreatureType() const 0x00662000 (Ego_r.pdb 0x0053CE50 / FableWin.pdb 0x01D9A450).
// Identity: Ego_d.pdb and FableWin.pdb have ??RCThingFilter_IsCreatureType@@QBE_NABVCThingCreatureBase@@@Z, a compare of GetCreatureType with the
//   filter's one member. Both have it in ai_state_group_opinion_reaction_behaviours.obj, and in retail it stands directly before that object's
//   functions (0x00982DD0 HeroImitationPlayIsRunnable). Was CThingFilter_HasBuildingAsHome::operator()(const CThingAICreature&), a copied label.
// Pick-any form: the shared header defines operator() in the class, so the copy is pick-any, as retail's is.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATURETYPE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingFilter_IsCreatureType.h"

namespace {
// Fidelity: scaffolding, not retail: the address of the class-inline operator(), so this unit emits it out of line. Internal to this unit.
typedef bool (CThingFilter_IsCreatureType::*TIsCreatureTypeCall)(const CThingCreatureBase&) const;
TIsCreatureTypeCall ReferenceIsCreatureTypeCall()
{
    return &CThingFilter_IsCreatureType::operator();
}
}
