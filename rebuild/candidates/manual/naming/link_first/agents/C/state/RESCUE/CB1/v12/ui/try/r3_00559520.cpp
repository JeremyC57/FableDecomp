// NUISystem::CScrollBarOutside::~CScrollBarOutside() -- scroll-bar track dtor: delete the two owned action lists (clicked above, clicked under the thumb), then ~CClickable
// Leaf: ??1CScrollBarOutside@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00559520, 115 bytes, tail jump to the base destructor.
// Identity: the three vtable stores 0x0124B54C / 0x0124B528 / 0x0124B520 all carry RTTI `.?AVCScrollBarOutside@NUISystem@@`
//   (CUIInterface @0, CObserver @4, CActionParam @0x18); rtti_bases: CScrollBarOutside : CClickable : CHoverable :
//   CChangingStateComponent; Ego_r.pdb has `??1CScrollBarOutside@NUISystem@@UAE@XZ`. The catalog label
//   `CScrollableList::VectorDtor` is wrong twice (class and kind: there is no flag test, this is the plain `??1`).
// Callees: std::_List_base<CCountedPointer<NUISystem::CAction> >::clear 0x005356A0 (out of line), free 0x00BFEA14 (the list's
//   header node), operator delete 0x00BFE9BC (the list object), NUISystem::CClickable::~CClickable 0x0055B760 (tail jump;
//   bound so by the landed CKeyRedefiner deleting destructor 0x00558B30).
// Layout: Ego_r.pdb CScrollBarOutside (0x1D0): PScrollBar +0x1C4, PActionsOnLeftClickedAbove +0x1C8, PActionsOnLeftClickedUnder
//   exists for the NUISystem component chain (header debt), so the polymorphic bases are modelled here.
// Shape: the landed CDraggable::~CDraggable 0x0055ABA0 shape: `delete PActionsOnLeftClickedAbove; delete PActionsOnLeftClickedUnder;`
//   -- the first member is loaded and null-tested around the vtable stores; each delete inlines the implicit ~list
//   (STLport ~_List_base: out-of-line clear, then free the header node under its null test) and operator delete.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CSCROLLBAROUTSIDE_OVERRIDES
#include "engine/NUISystem_CScrollBarOutside.h"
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
CScrollBarOutside::~CScrollBarOutside()
{
    delete PActionsOnLeftClickedAbove;
    delete PActionsOnLeftClickedUnder;
}
}
