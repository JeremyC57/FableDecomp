// NUISystem::CTextSlider::AddActionOnSelected(CCountedPointer<NUISystem::CAction>& action) -- lazily create the PActionsOnSelect list, then append the action
// Leaf: ?AddActionOnSelected@CTextSlider@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00549970, 136 bytes (+ int3 padding), virtual thiscall, `ret 4`; no direct callers.
// Identity: slot 67 of NUISystem::CTextSlider's vtable 0x01248A8C (RTTI COL); the Leaf name is the same slot in the Ego_r.pdb and FableWin.pdb vtables of
//   the class, with neighbouring slots agreeing in both; member PActionsOnSelect +0x17C from the shared header.
//   Shape: STLport 4.6 lazy list: `new list` (operator new 4, header node from the node allocator, self-linked) when null, then the inline push_back (node copy-constructs the counted pointer).
#include "engine/NUISystem_CTextSlider.h"

void NUISystem::CTextSlider::AddActionOnSelected(CCountedPointer<CAction>& action)
{
    if (!PActionsOnSelect)
        PActionsOnSelect = new std::list<CCountedPointer<CAction> >;
    PActionsOnSelect->push_back(action);
}
