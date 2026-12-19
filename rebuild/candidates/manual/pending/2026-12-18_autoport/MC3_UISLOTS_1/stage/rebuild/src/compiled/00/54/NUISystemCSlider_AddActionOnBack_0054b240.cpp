// NUISystem::CSlider::AddActionOnBack(CCountedPointer<NUISystem::CAction>& action) -- lazily create the PActionsOnBack list, then append the action
// Leaf: ?AddActionOnBack@CSlider@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054B240, 136 bytes (+ int3 padding), virtual thiscall, `ret 4`; no direct callers.
// Identity: slot 68 of NUISystem::CSlider's vtable 0x01248D04 (RTTI COL); the Leaf name is the same slot in the Ego_r.pdb and FableWin.pdb vtables of
//   the class, with neighbouring slots agreeing in both; member PActionsOnBack +0x1CC from the shared header.
//   Shape: STLport 4.6 lazy list: `new list` (operator new 4, header node from the node allocator, self-linked) when null, then the inline push_back (node copy-constructs the counted pointer).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CSlider.h"

void NUISystem::CSlider::AddActionOnBack(CCountedPointer<CAction>& action)
{
    if (!PActionsOnBack)
        PActionsOnBack = new std::list<CCountedPointer<CAction> >;
    PActionsOnBack->push_back(action);
}
