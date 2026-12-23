// NUISystem::CScrollBar::CScrollBar(long owner) -- CDraggable(owner), the three vtables of this class, the two dragged-action list pointers and the four action counters cleared, then GetDataFromDef()
// Retail: Fable.exe (TLC, VC7.1) @ 0x00559830, 84 bytes.
// Callees: NUISystem::CDraggable::CDraggable(long) @ 0x0055A9C0 (landed; manifest "CClickable" label is
// propagated), GetDataFromDef @ 0x00559700 (on `this`, in the body; manifest "CScrollBar::Initialize").
// Vtables 0x0124B7E4 / 0x0124B7BC / 0x0124B7B4 = NUISystem::CScrollBar (rtti-vtables.tsv).
//
// Shape: base constructor, `xor eax,eax`, the three vtable stores (primary at +0, the CObserver base at
// +4, the third interface at +0x18), then the zero stores from the shared register in declaration order
// -- the NUISystem module schedules init-list members after the vtable stores (as the landed CDraggable
// 0x0055A9C0 and CParticleEffect 0x00544010) -- and the body call. The three C2DVector deltas between the
// list pointers and the counters (+0x1B4..+0x1CB) have no initialiser (plain POD members).
// Retail layout = Ego_r.pdb minus 0x30 (the retail CHoverable is 0x16C bytes, the PDB's 0x19C): CScrollBar
// PDB 0x20C -> retail 0x1DC; members PActionsOnDraggedUp +0x1AC .. MaxAmountActionsDown +0x1D8. No engine
// header exists for the NUISystem chain at retail offsets, so the bases are modelled as in the landed
// CNavButton constructor (0x00558B90).
// Leaf: ??0CScrollBar

#define FABLE_RETAIL_CDRAGGABLE
#include "engine/NUISystem_CScrollBar.h"
class C2DVector; template <class T> class CCountedPointer;
namespace NUISystem { class CAction; enum EEvent; }
namespace NUISystem {




struct CActionList;                              // std::list<CCountedPointer<NUISystem::CAction>>

struct C2DVector {
    float X, Y;
};



CScrollBar::CScrollBar(long owner)
    : CDraggable(owner)
    , PActionsOnDraggedUp(0)
    , PActionsOnDraggedDown(0)
    , AmountActionsUp(0)
    , AmountActionsDown(0)
    , MaxAmountActionsUp(0)
    , MaxAmountActionsDown(0)
{
    GetDataFromDef();
}

}