// NUISystem::CSpellContainerList::AddChild(CCountedPointer<CComponent>& child) -- add the child through CComponent, then remember it as a spell container
// Leaf: ?AddChild@CSpellContainerList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00545370, 87 bytes (+ int3 padding), virtual thiscall, `ret 4`; no direct callers.
// Identity: slot 59 of CSpellContainerList's vtable 0x012475C4 (CComponent slot 59 AddChild); the same slot of the class's Ego_r.pdb and
// FableWin.pdb vtables names the Leaf (neighbours 4/4). Callees: NUISystem::CComponent::AddChild 0x00533B50 (qualified base call; no class
// between overrides it), std::vector<CComponent*>::_M_insert_overflow (via 0x00485DBC). SpellContainers +0x170 (STLport vector) from the
// shared header; header opt-in FABLE_RETAIL_CSPELLCONTAINERLIST_ADDCHILD.
#define FABLE_RETAIL_STLP_COMPONENT_FILL_N_VISIBLE_PASS26   // fill_n 0x0048514C, its body visible: the pushed pointer does not escape
#define FABLE_RETAIL_STLP_COMPONENT_OVERFLOW_ALLOCATE_INLINE_PASS26
// Inline-budget: FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE (noinline in fable_containers.h) -- _M_insert_overflow 0x00485DBC calls __copy_trivial
//   0x00405BA0; without it the copy is 143 bytes and differs at 0x37.
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY   // _M_insert_overflow 0x00485DBC (frame-pointer size body)
#define FABLE_RETAIL_CSPELLCONTAINERLIST_ADDCHILD
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CSpellContainerList.h"
namespace NUISystem {
void CSpellContainerList::AddChild(CCountedPointer<CComponent>& child)
{
    CComponent::AddChild(child);
    CComponent* component = child.Data;
    SpellContainers.push_back(component);
}
}
