// Leaf: ?PerformCurrentActionReset@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z
// CAIStateGroup_MeleeCombatNearbyBase::UpdateCurrentAction(CThingCreatureBase*) -- the static form of the
// creature-finish helper: finish the given creature's action once it is free to do so.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E8400, length 38 bytes, `ret 4` with ecx unused.
// Callees on the argument: IsPerformingAnyAction @ 0x006622A0, IsFreeToFinishAction @ 0x006621C0,
// FinishCurrentAction @ 0x00662650. The manifest module label is propagated from the 0x0093D140 body
// (same logic on PBrain->Creature); this copy takes the creature as its only argument and pops it itself,
// so it is a static member compiled __stdcall (no sibling jump: the callee cannot pop the caller's slot).
// Name fix (agentNF24): 0x006621C0 respelled CThingCreatureBase::IsFreeToFinishAction() const (Ego_r/FableWin ?IsFreeToFinishAction@CThingCreatureBase@@QBE_NXZ; was non-const)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_FREETOFINISH
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CCOMBATMANAGER_PERFORMCURRENTACTIONRESET_ONE
#include <new>
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatManager.h"

void CCombatManager::PerformCurrentActionReset(CThingCreatureBase& creature)
{
    if (creature.IsPerformingAnyAction() && creature.IsFreeToFinishAction())
        creature.FinishCurrentAction();
}
