// NUISystem::CSpellContainer::AssignSpell(CCountedPointer<CComponent>& pchild, unsigned long spell_index) -- puts a spell in a slot: the first time, the base spell whose graphic matches the new one is remembered as the pending spell and its slot gets an empty-slot component; a pending spell elsewhere is deleted and its base spell re-added; then the target slot's child is deleted, the new spell added there and remembered as pending. Returns the slot the spell came from, or -1
// Leaf: ?AssignSpell@CSpellContainer@NUISystem@@UAEJAAV?$CCountedPointer@VCComponent@NUISystem@@@@K@Z
// Flags: none
// Inline-budget: `#pragma inline_depth(0)` round the first SetDeletion only -- retail calls the CDeletion copy constructor 0x0042CD84 at 0x00545A0B in that branch and expands it in the second (0x00545A53..0x00545AA3); plain inline expands both (DIFF 303 bytes), and the flag route fails too (/d2inlT60 and /d2inlT45 on the pragma-free text: DIFF 307 bytes) (wfm4 SPELL g24; AUTH30 LOG).
// Pick-any: ??1?$_List_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@XZ -- this object's copy is the 62-byte /O2 body; retail kept the 23-byte size-mode body of owner 0x0042ABCA (landed). The copy is identical (bytes, relocations, selection ANY) to landed 0x00545B10's HEAD copy; no single-TU text gives both this leaf and the 23-byte copy (wfm4 SPELL NOTES, probes g6..g22 and h1; AUTH30 g1..g5).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005458A0, 621 bytes (0x26D + int3 padding to 624), thiscall `ret 8`, /O2 esp frame (sub esp,14h).
//   Slot 143 of the CSpellContainer vtable 0x0124786C. Identity: Ego_r.pdb / FableWin.pdb
//   ?AssignSpell@CSpellContainer@NUISystem@@UAEJAAV?$CCountedPointer@VCComponent@NUISystem@@@@K@Z (same-TU neighbours: UnAssignSpell 0x00545B10, slot 144).
// Callees: CSprite::GetGraphicIndex slot 146 (+0x248, both operands), CManager::GetInstance 0x0041E5F2 (__fastcall) / CreateComponent(long) 0x0041D21B,
//   CCountedPointer<CComponent>::CCountedPointer(CComponent*) 0x00429C15, operator delete 0x00BFE9BC (counted-pointer info release), malloc 0x00BFEA0E /
//   free 0x00BFEA14 (list sentinel nodes), CDeletion(const CDeletion&) 0x0042CD84 and ~_List_base<CComponent*> 0x0042ABCA (first branch; the second
//   expands both), list<CComponent*>::_M_insert_dispatch 0x0042B4C3 (the list copy), CComponent::SetDeletion slot 62 (+0xF8),
//   CSpellContainer::AddChildDynamically slot 142 (+0x238).
// Layout: CComponent Children +0xB0; CSpellContainer BaseSpells +0x15C, NewSpell (pair<CComponent*, unsigned long>) +0x168, EmptySlot +0x170;
//   CDeletion {Method, list<CComponent*> AssociatedParents} 8 bytes, passed by value (engine headers).
// Fidelity: scaffolding, not retail -- the row-end `#pragma optimize("s", on)` gives the end-of-TU template instances (CCountedPointer
//   ReleaseData / DeleteData / ~CCountedPointer, list insert / clear / _M_create_node, ...) the size-mode bodies of their owners in the
//   0x0042xxxx UI TUs; it covers no row text (without it 12 more copies go NEQ, two of them leaf-referenced, 0x00429C15 and 0x0042B4C3: wfm4 SPELL h2). Two header opt-ins
//   (R-WM4SPELL-2): FABLE_RETAIL_CDELETION_SIZE_BODIES (engine/NUISystem_CDeletion.h) gives the two CDeletion constructors their
//   size-mode bodies, and FABLE_RETAIL_STLP_LIST_BASE_DTOR_NUISYSTEM_CCOMPONENT_SPEED_BODY (stlport/fable_containers.h) keeps
//   ~_List_base<CComponent*> an ordinary /O2 inline definition, as in retail's own TU, so the leaf's expand / call split stays (as an
//   end-of-TU instance under the row-end pragma the leaf calls ~CDeletion instead: AUTH30 g4, wfm4 g6 / g13 / h1).
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE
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
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CDELETION_SIZE_BODIES
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_NUISYSTEM_CCOMPONENT_SPEED_BODY
#include "engine/NUISystem_CSpellContainer.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
long CSpellContainer::AssignSpell(CCountedPointer<CComponent>& pchild, unsigned long spell_index)
{
    unsigned long where_to_insert = spell_index;
    long result = -1;
    if (NewSpell.first == 0) {
        for (unsigned long count = 0; count < BaseSpells.size(); ++count) {
            CSprite* pchild_real = static_cast<CSprite*>(pchild.Get());
            CSprite* pbase_real = static_cast<CSprite*>(BaseSpells[count].Get());
            if (pchild_real->GetGraphicIndex() == pbase_real->GetGraphicIndex()) {
                NewSpell.first = pbase_real;
                NewSpell.second = count;
                CCountedPointer<CComponent> pempty(CManager::GetInstance()->CreateComponent(EmptySlot));
                BaseSpells[count] = pempty;
                result = count;
            }
        }
    }
    if (NewSpell.first != 0) {
        if (NewSpell.second == spell_index)
            return result;
        CDeletion deletion;
        deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
// Inline-budget: the branch calls the CDeletion copy constructor at 00545a0b.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        NewSpell.first->SetDeletion(deletion);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        AddChildDynamically(BaseSpells[NewSpell.second], NewSpell.second);
        if (spell_index >= NewSpell.second)
            where_to_insert = spell_index + 1;
        result = NewSpell.second;
    }
    CDeletion deletion;
    deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
    Children[where_to_insert]->SetDeletion(deletion);
    AddChildDynamically(pchild, where_to_insert);
    NewSpell.first = pchild.Get();
    NewSpell.second = spell_index;
    return result;
}

}
// End-of-TU template instances take the size-optimised bodies of their owners (Fidelity line above).
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
