// NUISystem::CDraggable::~CDraggable() -- destroy a draggable control: delete its two owned action lists (on dropped, on dropped nowhere), then the CClickable base destructor (tail jump)
// Leaf: ??1CDraggable@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055ABA0, 115 bytes; ends in `jmp` to the base destructor.
// Callees: _List_base<CCountedPointer<NUISystem::CAction> >::clear() 0x005356A0, free 0x00BFEA14 (each list's sentinel),
//   operator delete 0x00BFE9BC (each list object), NUISystem::CClickable::~CClickable 0x0055B760 (as named by the landed
//   CKeyRedefiner deleting destructor 0x00558B30).
// Callers: NUISystem::CDraggable's scalar deleting destructor 0x0055AC70 (vtable 0x0124BA94 slot 0) and 0x00559A7E (a jmp).
// Label correction: catalogued as "CHoverable_VectorDeleting_Destructor"; it is the plain destructor (`??1`) of
//   NUISystem::CDraggable (vtables 0x0124BA94 / 0x0124BA70 / 0x0124BA68 in rtti-vtables.tsv).
// Layout: the three-vptr component bases (+0x00, +0x04, +0x18) of the landed CClickable model; Ego_r.pdb CDraggable
//   (0x1dc): PositionBeforeDrag +0x1c4, WasDragged +0x1cc, PActionsOnDropped +0x1d0, PActionsOnDroppedNowhere +0x1d4,
//   SnapBackIfDroppedNowhere +0x1d8, ChangeLayer +0x1d9 -> retail 0x30 lower (the lists at +0x1a0 / +0x1a4).
// Shape: `delete PActionsOnDropped; delete PActionsOnDroppedNowhere;` -- each member loaded into edi and null-tested around
//   the derived vtable stores (the first) / on its own (the second), the inline STLport list destructor (out-of-line
//   clear, `if (_M_node) free`) and operator delete inlined; the base destructor is a tail jump.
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
CDraggable::~CDraggable()
{
    delete PActionsOnDropped;
    delete PActionsOnDroppedNowhere;
}
}
