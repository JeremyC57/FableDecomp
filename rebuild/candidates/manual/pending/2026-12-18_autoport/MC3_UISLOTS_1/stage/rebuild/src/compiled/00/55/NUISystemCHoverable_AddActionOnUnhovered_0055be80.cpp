// NUISystem::CHoverable::AddActionOnUnhovered(CCountedPointer<NUISystem::CAction>& action) -- lazily create the PActionsOnUnhovered list, then append the action
// Leaf: ?AddActionOnUnhovered@CHoverable@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055BE80, 136 bytes (+ int3 padding), virtual thiscall, `ret 4`; no direct callers.
// Identity: slot 79 of NUISystem::CHoverable's vtable 0x0124BFB4 (RTTI COL); the Leaf name is the same slot in the Ego_r.pdb and FableWin.pdb vtables of
//   the class, with neighbouring slots agreeing in both; member PActionsOnUnhovered +0x168 from the shared header.
//   Shape: STLport 4.6 lazy list: `new list` (operator new 4, header node from the node allocator, self-linked) when null, then the inline push_back (node copy-constructs the counted pointer).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

void NUISystem::CHoverable::AddActionOnUnhovered(CCountedPointer<CAction>& action)
{
    if (!PActionsOnUnhovered)
        PActionsOnUnhovered = new std::list<CCountedPointer<CAction> >;
    PActionsOnUnhovered->push_back(action);
}
