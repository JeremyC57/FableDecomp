// NUISystem::CSpellContainer::AddChildDynamically(CCountedPointer<CComponent>& child, unsigned long index) -- give the new child the per-state position and colour of the child currently in slot index, then insert it there
// Leaf: ?AddChildDynamically@CSpellContainer@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00545F00, 332 bytes (+ int3 padding), `ret 8`. Slot 142 of the CSpellContainer
//   vtable 0x0124786C (absolute ref 0x01247AA4); Ego_r.pdb / FableWin.pdb spell the function as above.
// Callees: the components' virtual slots 82 (+0x148, GetStates: the state map by reference), 51 (+0xcc, SetParent), 43
//   (+0xac, Initialise), 86 (+0x158, GetCurrentStateIndex) and 48 (+0xc0, ChangeState); map<unsigned long, CUIState>::operator[](const unsigned long&)
//   0x0042D5B1; STLport vector<CCountedPointer<CComponent>>::insert(iterator, const value_type&) 0x00535B10 (its iterator result unused).
// Layout: Children (8-byte counted pointers) +0xb0; CUIState Position +0x08, Zoom +0x10, Colour +0x18.
// Shape: the walk keeps the child's state map in a local (header re-read for each end() test); each copy evaluates the
//   slot child's state (right-hand side) before the new child's operator[]; the STLport increment is inline; the
//   insert position is begin() + index.
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_STLP_VECTOR_INSERT_OUTOFLINE
#define FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
#define FABLE_RETAIL_CSPELLCONTAINER_OVERRIDES
#include "engine/NUISystem_CSpellContainer.h"
// Scaffolding: the shared text of the map iterator's operator++, specialized only to give its copy in this object the size shape it has in Fable.exe (0x00429CFB).
#pragma optimize("s", on)
template <> inline std::_Rb_tree_iterator<std::pair<const unsigned long,NUISystem::CUIState>,std::_Nonconst_traits<std::pair<const unsigned long,NUISystem::CUIState> > >&
std::_Rb_tree_iterator<std::pair<const unsigned long,NUISystem::CUIState>,std::_Nonconst_traits<std::pair<const unsigned long,NUISystem::CUIState> > >::operator++()
{
    _M_node = _Rb_global_inst::_M_increment(_M_node);
    return *this;
}
#pragma optimize("", on)
namespace NUISystem {
void CSpellContainer::AddChildDynamically(CCountedPointer<CComponent>& child, unsigned long index)
{
    std::map<unsigned long, CUIState>& states = child->GetStates();
    for (std::map<unsigned long, CUIState>::iterator it = states.begin(); it != states.end(); ++it) {
        states[it->first].Position = Children[index]->GetStates()[it->first].Position;
        states[it->first].Colour = Children[index]->GetStates()[it->first].Colour;
    }
    if (index < Children.size()) {
        Children.insert(Children.begin() + index, child);
        child->SetParent(this);
        child->Initialise();
        child->ChangeState(Children[index]->GetCurrentStateIndex());
    }
}
}
