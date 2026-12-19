// NUISystem::CSpellContainerList::AddChild(CCountedPointer<CComponent>& child) -- add the child through CComponent, then remember it as a spell container
// Leaf: ?AddChild@CSpellContainerList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00545370, 87 bytes (+ int3 padding), virtual thiscall, `ret 4`; no direct callers.
// Identity: slot 59 of CSpellContainerList's vtable 0x012475C4 (CComponent slot 59 AddChild); the same slot of the class's Ego_r.pdb and
// FableWin.pdb vtables names the Leaf (neighbours 4/4). Callees: NUISystem::CComponent::AddChild 0x00533B50 (qualified base call; no class
// between overrides it), std::vector<CComponent*>::_M_insert_overflow (via 0x00485DBC). SpellContainers +0x170 (STLport vector) from the
// shared header; header opt-in FABLE_RETAIL_CSPELLCONTAINERLIST_ADDCHILD.
#define FABLE_RETAIL_CSPELLCONTAINERLIST_ADDCHILD
#include "engine/NUISystem_CSpellContainerList.h"
namespace NUISystem {
void CSpellContainerList::AddChild(CCountedPointer<CComponent>& child)
{
    CComponent::AddChild(child);
    CComponent* component = child.Data;
    SpellContainers.push_back(component);
}
}
