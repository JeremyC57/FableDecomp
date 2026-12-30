// CCreatureInteraction::RemoveParticipant(CThingCreatureBase&) -- drops a creature from the interaction's participant list
// Leaf: ?RemoveParticipant@CCreatureInteraction@@QAEXAAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008631B0, length 21 bytes (the 32-byte catalog row ends in int3 padding).
// Callees: std::list<CThing*>::remove(CThing* const&) @ 0x00863130 (the list sits at +0 of `this`).
// Callers: CThingCreatureBase::RemoveFromCreatureInteraction @ 0x006629B0 (`mov ecx,[esi+12Ch] ; push esi ;
//          call`): the interaction object the creature is registered with removes the creature.
// Label: the manifest's "CTCInventoryAbilities::AddLearnedExpression" is propagated over the landed 0x006404B0
//        shape (that one adds 4 to ecx); the caller names the owner, so the class name is descriptive.
// Shape: the argument is converted to the list's value type (derived-to-base pointer, offset 0), so VC builds
//        the conversion temporary in the argument's own slot (`mov eax,[esp+4] ; ... ; mov [esp+8],eax`) and
//        passes its address.

#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#define FABLE_RETAIL_CCREATUREINTERACTION_REMOVEPARTICIPANT_ONE
#include "engine/CCreatureInteraction.h"
class CThing;

void CCreatureInteraction::RemoveParticipant(CThingCreatureBase& creature)
{
    reinterpret_cast<std::list<CThing*>&>(Participants).remove(reinterpret_cast<CThing*>(&creature));          // 0x00863130 is the instance over CThing*
}