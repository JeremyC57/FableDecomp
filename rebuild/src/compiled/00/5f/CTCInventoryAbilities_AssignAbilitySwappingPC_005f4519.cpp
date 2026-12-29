// CTCInventoryAbilities::AssignAbilitySwappingPC(long, unsigned long, long, NUISystem::CComponent*, NUISystem::CComponent*) -- assigns an ability to a PC quick slot, swapping with the slot it was dragged from and clearing a duplicate in the paired slot
// Leaf: ?AssignAbilitySwappingPC@CTCInventoryAbilities@@QAEXJKJPAVCComponent@NUISystem@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F4519, 156 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`), `ret 14h`.
// Callees: UnAssignAbilityPC(unsigned long slot, CComponent*) @ 0x005F1320, AssignAbilityPC(long,
//          unsigned long slot, CComponent*) @ 0x005F0DC5.
// Shape: slots pair up (0/1, 2/3, ...): an even slot with a partner looks at slot + 1, otherwise a non-zero slot
// looks at slot - 1 (unsigned `jae` / `jbe`). Dropping into an empty slot from its own partner just unassigns the
// partner; otherwise a partner already holding this ability is cleared. The ability previously in the slot moves
// to the source slot, then the new ability is assigned (VC threads the unassign-the-partner arm past the
// `if (current)` test because current is known to be zero there). The slot's element address is formed once
// (`lea eax,[eax+ebx*4]`) and the partner read as [eax+4] / [eax-4].
// Layout: retail CTCInventoryAbilities AssignedAbilities vector<EHeroAbility> {first, last} +0x17C (PDB +0x1A4).
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ASSIGN
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ASSIGNABILITYSWAPPINGPC
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCInventoryAbilities.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

void CTCInventoryAbilities::AssignAbilitySwappingPC(long ability, unsigned long slot, long fromSlot,
                                                    NUISystem::CComponent* slotComponent, NUISystem::CComponent* fromComponent)
{
    long current = AssignedAbilities[slot];
    if (!(slot & 1) && slot < AssignedAbilities.size() - 1) {
        if (current == 0 && fromSlot == slot + 1)
            UnAssignAbilityPC(fromSlot, fromComponent);
        else if (AssignedAbilities[slot + 1] == ability)
            UnAssignAbilityPC(slot, slotComponent);
    } else if (slot > 0) {
        if (current == 0 && fromSlot == slot - 1)
            UnAssignAbilityPC(fromSlot, fromComponent);
        else if (AssignedAbilities[slot - 1] == ability)
            UnAssignAbilityPC(slot, slotComponent);
    }
    if (current)
        AssignAbilityPC(current, fromSlot, fromComponent);
    AssignAbilityPC(ability, slot, slotComponent);
}
