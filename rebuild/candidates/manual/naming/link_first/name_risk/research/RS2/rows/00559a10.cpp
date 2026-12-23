// NUISystem::CScrollBar::~CScrollBar() -- scroll-bar thumb dtor: delete the two owned action lists (dragged down, then dragged up), then ~CDraggable
// Leaf: ??1CScrollBar@NUISystem@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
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
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CDRAGGABLE
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
void __cdecl operator delete(void* block);                  // 0x00BFE9BC

#include "engine/CCountedPointer.h"

#include "stlport/fable_containers.h"
#include "engine/NUISystem_CScrollBar.h"
class C2DVector; template <class T> class CCountedPointer;
namespace NUISystem { class CAction; enum EEvent; }
// namespace std

namespace NUISystem {
class CAction;
typedef std::list<CCountedPointer<CAction> > CActionListType;   // descriptive typedef only (no symbol); PDB member type list<CCountedPointer<NUISystem::CAction> >


class C2DVector { public:
    float X;                                                // +0x0
    float Y;                                                // +0x4
};

CScrollBar::~CScrollBar()
{
    delete PActionsOnDraggedDown;
    delete PActionsOnDraggedUp;
}
} // namespace NUISystem