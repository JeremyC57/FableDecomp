// CCombatManager::UpdateCurrentAction(CThingCreatureBase*) -- finish the given creature's action once it is free to do so
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E8400, length 38 bytes, `ret 4` with ecx unused.
// Leaf: ?UpdateCurrentAction@CCombatManager@@QAEXPAVCThingCreatureBase@@@Z
// Callees on the argument: IsPerformingAnyAction @ 0x006622A0, IsFreeToFinishAction @ 0x006621C0,
// FinishCurrentAction @ 0x00662650. The body 0x0093D140 has the same logic on
// PBrain->Creature. This member does not use its object; it pops the creature, its only argument, so the call is no sibling jump.
// Name: descriptive, in no PDB. The only caller, the member 0x006EABB0 of CCombatManager, passes its own object in ecx.
// Name fix (agentNF24): 0x006621C0 respelled CThingCreatureBase::IsFreeToFinishAction() const (Ego_r/FableWin ?IsFreeToFinishAction@CThingCreatureBase@@QBE_NXZ; was non-const)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOMBATMANAGER_UPDATECURRENTACTION
#include "engine/CCombatManager.h"
class CThingCreatureBase { public:
    bool IsFreeToFinishAction() const;            // 0x006621C0
    void FinishCurrentAction();             // 0x00662650
public:
    bool IsPerformingAnyAction() const;   // 0x006622A0
};


void CCombatManager::UpdateCurrentAction(CThingCreatureBase* creature)
{
    if (creature->IsPerformingAnyAction() && creature->IsFreeToFinishAction())
        creature->FinishCurrentAction();
}
