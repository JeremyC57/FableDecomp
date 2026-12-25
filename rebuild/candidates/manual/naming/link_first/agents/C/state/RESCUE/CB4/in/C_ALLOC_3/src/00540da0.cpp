// NUISystem::CEditBox::AddActionOnEscape(CCountedPointer<CAction>& action) -- append an action to the list run when the edit box gets Escape
// Leaf: ?AddActionOnEscape@CEditBox@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00540DA0, 35 bytes (`ret 4`, +13 int3 padding); vtable 0x01246B8C slot 149.
// Identity: FableWin.pdb ?AddActionOnEscape@CEditBox@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z.
// Callees: STLport list<CCountedPointer<CAction>>::insert(iterator, const value_type&) @ 0x005355C0 (the inline
//          push_back = insert(end(), x); the end() iterator is built straight into its push slot and the dead `action`
//          argument slot receives the discarded hidden result).
// Layout: retail CEditBox ActionsOnEnter +0x15C, ActionsOnEscape +0x160 (STLport lists: the 4-byte sentinel pointer), Text
//          +0x164, CursorPos +0x168, LeftMostCharacter +0x16C -- Ego_r.pdb +0x18C/+0x198/+0x1A4/+0x1A8/+0x1AC less a 0x30
//          base shift and 8 bytes per 12-byte debug list; no engine/ header exists for NUISystem::CEditBox.
// Shape: the sentinel word (+0x160) is read before the list address is formed in ecx; the iterator needs
//          STLport's user copy constructor to be built in its push slot (`push ecx ; mov eax,esp ; mov [eax],edx`).
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#include "engine/NUISystem_CEditBox.h"

namespace NUISystem {
void CEditBox::AddActionOnEscape(CCountedPointer<CAction>& action)
{
    // push_back(action), written out: a copy of push_back from here would differ from retail's own at 0x00535710, which holds the insert in place.
    std::list<CCountedPointer<CAction> >& actions = ActionsOnEscape;
    actions.insert(actions.end(), action);
}
}
