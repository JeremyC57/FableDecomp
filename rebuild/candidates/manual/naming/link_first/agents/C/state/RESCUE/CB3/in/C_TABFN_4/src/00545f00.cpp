// NUISystem::CSpellContainer::AddChildDynamically(CCountedPointer<CComponent>& child, unsigned long index) -- give the new child the per-state position and colour of the child currently in slot index, then, when index is a valid slot, insert the child there, parent it to the container, initialise it and re-apply the state of the component now in that slot (the new child itself)
// Leaf: ?AddChildDynamically@CSpellContainer@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00545F00, 332 bytes (+ int3 padding), `ret 8`. Slot 142 of the CSpellContainer
//   vtable 0x0124786C (absolute ref 0x01247AA4); Ego_r.pdb
//   ?AddChildDynamically@CSpellContainer@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@K@Z.
// Callees: the components' virtual slots 82 (+0x148, GetStates: the state map by reference), 51 (+0xcc, SetParent), 43
//   (+0xac, Initialise), 86 (+0x158, GetState) and 48 (+0xc0, ChangeState) as named by the landed CSpellContainer /
//   CComponentContainer rows; map<unsigned long, CUIState>::operator[](const unsigned long&) @ 0x0042D5B1 (manifest
//   "CPersistTraits::Transfer" is propagated); STLport vector<CCountedPointer<CComponent>>::insert(iterator, const
//   value_type&) @ 0x00535B10 (its iterator result unused).
// Layout: Children (+0xb0) and CUIState from the shared headers.
// Shape: the walk keeps the child's state map in a local (header re-read for each end() test); each copy evaluates the
//   slot child's state (right-hand side) before the new child's operator[]; the STLport increment is inline; the
//   insert position is begin() + index.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_CSPELLCONTAINER_VIRTUALS
#include "stlport/fable_map.h"
#include "engine/NUISystem_CSpellContainer.h"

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
