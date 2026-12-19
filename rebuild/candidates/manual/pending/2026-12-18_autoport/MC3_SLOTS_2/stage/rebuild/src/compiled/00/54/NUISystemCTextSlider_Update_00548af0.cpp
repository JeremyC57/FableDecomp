// NUISystem::CTextSlider::Update(float time) -- run the changing-state update, then, when the selection moved, highlight the new child and reset the old one
// Leaf: ?Update@CTextSlider@NUISystem@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00548AF0, 84 bytes (+ int3 padding), virtual thiscall, `ret 4`; no direct callers.
// Identity: slot 1 of NUISystem::CTextSlider's vtable 0x01248A8C (RTTI COL); the same slot in the Ego_r.pdb and FableWin.pdb vtables of the class
//   names ?Update@CTextSlider@NUISystem@@UAEXM@Z (neighbour slots agree). Callees: CChangingStateComponent::Update 0x0052C7E0 (direct), each
//   child's ChangeState(unsigned long) (slot 48, +0xC0). Members SelectedChild +0x15C, PreviouslySelectedChild +0x160, Move +0x168 and the
//   CComponent Children vector (+0xB0, CCountedPointer elements) from the shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_LIST
#include "engine/NUISystem_CTextSlider.h"
namespace NUISystem {
void CTextSlider::Update(float time)
{
    CChangingStateComponent::Update(time);
    if (Move) {
        Children[SelectedChild]->ChangeState(3);
        Children[PreviouslySelectedChild]->ChangeState(1);
        Move = false;
    }
}
}
