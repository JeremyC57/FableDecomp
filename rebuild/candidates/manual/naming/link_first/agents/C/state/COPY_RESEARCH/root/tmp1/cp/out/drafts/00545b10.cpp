// NUISystem::CSpellContainer::UnAssignSpell(unsigned long slot) -- undoes a spell assignment in a slot: a pending new spell there is deleted and the slot's base spell restored; otherwise the slot's child is deleted and replaced (also as the base spell) by a fresh empty-slot component that copies the old child's per-state position and colour
// Leaf: ?UnAssignSpell@CSpellContainer@NUISystem@@UAEXK@Z
// Port: the shared engine and STLport headers in the form of the neighbour 0x005458A0 (AssignSpell) replace the row's own std, CCountedPointer, CComponent
//   and CDeletion models and the stand-in of the range insert; the copies of 0x0042B4C3 and 0x0042CD84 are then the bodies of their homes.
// Inline-budget: `#pragma inline_depth(0)` round the first SetDeletion only -- retail calls the CDeletion copy constructor 0x0042CD84 there and expands it
//   in the other branch; without it 778 bytes for 730.
// Fidelity: scaffolding, not retail -- the row-end `#pragma optimize("s", on)` gives the end-of-file template copies the size-mode bodies of their owners; it covers no row text.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00545B10, 730 bytes (0x2DA + int3 padding to 736), thiscall `ret 4`, /O2 esp frame
//   (sub esp,18h). Slot 144 of the CSpellContainer vtable 0x0124786C (absolute ref 0x01247AAC). Identity: Ego_r.pdb
//   ?UnAssignSpell@CSpellContainer@NUISystem@@UAEXK@Z (slot 145 is SetEmptySlotDef 0x00546060, 143 AssignSpell 0x005458A0,
//   146 AcceptAssignments 0x00545670); the catalog's "AnimationEntry_ProcessLoad" is wrong.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (list header nodes, 0xc bytes), CDeletion(const CDeletion&) 0x0042CD84 and
//   ~list<CComponent*> 0x0042ABCA (the pending-spell branch; the other branch inlines both),
//   list<CComponent*>::_M_insert_dispatch(iterator, const_iterator, const_iterator, const __false_type&) 0x0042B4C3,
//   CManager::GetInstance 0x0041E5F2 (__fastcall) / CreateComponent(long) 0x0041D21B, operator new 0x00BFEA1A /
//   delete 0x00BFE9BC, CCountedPointer delete function 0x00428B10, map<unsigned long, CUIState>::operator[] 0x0042D5B1;
//   virtual slots: CComponent SetDeletion(CDeletion) 62 (+0xf8) / GetStates 82 (+0x148), CSpellContainer
//   AddChildDynamically 142 (+0x238).
// Layout: retail CComponent Children (vector<CCountedPointer<CComponent>>) +0xb0; CSpellContainer (Ego_r.pdb - 0x30)
//   BaseSpells +0x15c, NewSpell (pair<CComponent*, unsigned long>) +0x168, EmptySlot +0x170; CDeletion {Method,
//   list<CComponent*> AssociatedParents} (8 bytes, passed by value); CUIState Position +0x08, Colour +0x18.
// Shape: both branches build a CDeletion local (STLport list ctor: header node malloc + self-link) with Method 1 and pass
//   it by value: VC7.1 calls the copy ctor / ~list out of line in the first branch and inlines them in the second (the
//   list copy is the range insert 0x0042B4C3).
//   The pending branch restores BaseSpells[NewSpell.second]. The counted-pointer ctor tests the stored Data (the GetStates
//   call then reuses eax on the null path); the vector index is STLport `*(begin() + n)`; the per-state copy evaluates the
//   old child's state first; the map's operator[] 0x0042D5B1 is declared only (called).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
#define FABLE_RETAIL_CSPELLCONTAINER_VIRTUALS
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_MEMBERS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CDELETION_SIZE_BODIES
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_NUISYSTEM_CCOMPONENT_SPEED_BODY
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "engine/NUISystem_CSpellContainer.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
void CSpellContainer::UnAssignSpell(unsigned long slot)
{
    if (NewSpell.first != 0 && NewSpell.second == slot) {
        CDeletion deletion;
        deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        NewSpell.first->SetDeletion(deletion);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        AddChildDynamically(BaseSpells[NewSpell.second], NewSpell.second);
        NewSpell.first = 0;
    }
    else {
        CDeletion deletion;
        deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
        Children[slot]->SetDeletion(deletion);
        CCountedPointer<CComponent> emptySlot(CManager::GetInstance()->CreateComponent(EmptySlot));
        std::map<unsigned long, CUIState>& states = emptySlot->GetStates();
        for (std::map<unsigned long, CUIState>::iterator it = states.begin(); it != states.end(); ++it) {
            states[it->first].Position = Children[slot]->GetStates()[it->first].Position;
            states[it->first].Colour = Children[slot]->GetStates()[it->first].Colour;
        }
        AddChildDynamically(emptySlot, slot);
        BaseSpells[slot] = emptySlot;
    }
}
}
// End-of-TU template instances take the size-optimised bodies of their owners (Fidelity line above).
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif