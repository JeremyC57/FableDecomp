// NUISystem::CScrollBar::~CScrollBar() -- scroll-bar thumb dtor: delete the two owned action lists (dragged down, then dragged up), then ~CDraggable
// Leaf: ??1CScrollBar@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00559A10, 115 bytes, tail jump to the base destructor.
// Identity: the vtable stores 0x0124B7E4 / 0x0124B7BC / 0x0124B7B4 carry RTTI `.?AVCScrollBar@NUISystem@@` (CUIInterface @0,
//   CObserver @4, CActionParam @0x18); rtti_bases: CScrollBar : CDraggable : CClickable : CHoverable : CChangingStateComponent;
//   Ego_r.pdb has `??1CScrollBar@NUISystem@@UAE@XZ`. The catalog label `CScrollableListWithButton::VectorDtor` is wrong (class and
//   kind: no flag test, this is the plain `??1`).
// Callees: std::_List_base<CCountedPointer<NUISystem::CAction> >::clear 0x005356A0 (out of line), free 0x00BFEA14, operator delete
//   0x00BFE9BC, NUISystem::CDraggable::~CDraggable 0x0055ABA0 (tail jump; landed, stores the CDraggable vtables).
// Layout: Ego_r.pdb CScrollBar (0x20C): PActionsOnDraggedUp +0x1DC, PActionsOnDraggedDown +0x1E0, DeltaBeforeAction +0x1E4,
//   DeltaForActionUp +0x1EC, DeltaForActionDown +0x1F4, AmountActionsUp/Down +0x1FC/+0x200, MaxAmountActionsUp/Down
//   +0x204/+0x208; retail 0x30 lower (+0x1AC ...). CDraggable (landed 0x0055ABA0): PositionBeforeDrag +0x194, WasDragged +0x19C,
//   PActionsOnDropped +0x1A0, PActionsOnDroppedNowhere +0x1A4, SnapBackIfDroppedNowhere +0x1A8, ChangeLayer +0x1A9.
// Shape: `delete PActionsOnDraggedDown; delete PActionsOnDraggedUp;` (retail frees +0x1B0 first): each delete inlines the
//   implicit ~list (STLport ~_List_base: out-of-line clear, free the header node) and operator delete.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CSCROLLBAR_OVERRIDES
#include "engine/NUISystem_CScrollBar.h"
// Scaffolding: the shared texts of ~CCountedPointer and ReleaseData, specialized only to give their copies in this object the size shape they have in Fable.exe
// (0x00429B72, 0x00429160). The state at the end of a file holds for all template members alike, and the others here are in the speed state.
#pragma optimize("s", on)
template <> inline void CCountedPointer<NUISystem::CAction>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template <> inline CCountedPointer<NUISystem::CAction>::~CCountedPointer()
{
    ReleaseData();
}
#pragma optimize("", on)
namespace NUISystem {
CScrollBar::~CScrollBar()
{
    delete PActionsOnDraggedDown;
    delete PActionsOnDraggedUp;
}
}
