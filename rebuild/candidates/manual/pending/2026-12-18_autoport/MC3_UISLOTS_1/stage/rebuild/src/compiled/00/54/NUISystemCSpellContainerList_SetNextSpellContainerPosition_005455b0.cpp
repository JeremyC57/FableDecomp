// NUISystem::CSpellContainerList::SetNextSpellContainerPosition(C2DVector& position) -- store the position the next spell container moves to
// Leaf: ?SetNextSpellContainerPosition@CSpellContainerList@NUISystem@@UAEXAAVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005455B0, 24 bytes (+ int3 padding), virtual thiscall, `ret 4`; no direct callers.
// Identity: slot 150 of NUISystem::CSpellContainerList's vtable 0x012475C4 (RTTI COL); FableWin.pdb names the slot (Ego_r.pdb's slot holds a folded body
//   named CDraggable::SetPositionBeforeDrag); member NextSpellContainerPosition +0x190, header opt-in FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS.
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS
#include "engine/NUISystem_CSpellContainerList.h"

void NUISystem::CSpellContainerList::SetNextSpellContainerPosition(C2DVector& position)
{
    NextSpellContainerPosition = position;
}
