// NUISystem::CSpellContainerList::SetNextSpellContainerAlpha(float alpha) -- store the alpha the next spell container fades to
// Leaf: ?SetNextSpellContainerAlpha@CSpellContainerList@NUISystem@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005455A0, 13 bytes (+ int3 padding), virtual thiscall, `ret 4`; no direct callers.
// Identity: slot 149 of NUISystem::CSpellContainerList's vtable 0x012475C4 (RTTI COL); the Leaf name is the same slot in the Ego_r.pdb and FableWin.pdb vtables of
//   class, with neighbouring slots agreeing; member NextSpellContainerAlpha +0x18C, header opt-in FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS.
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS
#include "engine/NUISystem_CSpellContainerList.h"

void NUISystem::CSpellContainerList::SetNextSpellContainerAlpha(float alpha)
{
    NextSpellContainerAlpha = alpha;
}
