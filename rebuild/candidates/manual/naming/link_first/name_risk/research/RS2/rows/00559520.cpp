// NUISystem::CScrollBarOutside::~CScrollBarOutside() -- scroll-bar track dtor: delete the two owned action lists (clicked above, clicked under the thumb), then ~CClickable
// Leaf: ??1CScrollBarOutside@NUISystem@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00559520, 115 bytes, tail jump to the base destructor.
// Identity: the three vtable stores 0x0124B54C / 0x0124B528 / 0x0124B520 all carry RTTI `.?AVCScrollBarOutside@NUISystem@@`
//   (CUIInterface @0, CObserver @4, CActionParam @0x18); rtti_bases: CScrollBarOutside : CClickable : CHoverable :
//   CChangingStateComponent; Ego_r.pdb has `??1CScrollBarOutside@NUISystem@@UAE@XZ`. The catalog label
//   `CScrollableList::VectorDtor` is wrong twice (class and kind: there is no flag test, this is the plain `??1`).
// Callees: std::_List_base<CCountedPointer<NUISystem::CAction> >::clear 0x005356A0 (out of line), free 0x00BFEA14 (the list's
//   header node), operator delete 0x00BFE9BC (the list object), NUISystem::CClickable::~CClickable 0x0055B760 (tail jump;
//   bound so by the landed CKeyRedefiner deleting destructor 0x00558B30).
// Layout: Ego_r.pdb CScrollBarOutside (0x1D0): PScrollBar +0x1C4, PActionsOnLeftClickedAbove +0x1C8, PActionsOnLeftClickedUnder
//   +0x1CC; retail is 0x30 lower (the Dinkumware containers inside CComponent): +0x194 / +0x198 / +0x19C. No engine header
//   exists for the NUISystem component chain (header debt), so the polymorphic bases are modelled here.
// Shape: the landed CDraggable::~CDraggable 0x0055ABA0 shape: `delete PActionsOnLeftClickedAbove; delete PActionsOnLeftClickedUnder;`
//   -- the first member is loaded and null-tested around the vtable stores; each delete inlines the implicit ~list
//   (STLport ~_List_base: out-of-line clear, then free the header node under its null test) and operator delete.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCLICKABLE
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
void __cdecl operator delete(void* block);                  // 0x00BFE9BC

#include "engine/CCountedPointer.h"

#include "stlport/fable_containers.h"
#include "engine/NUISystem_CClickable.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CAction; class CComponent; }
// namespace std

namespace NUISystem {
class CAction;
typedef std::list<CCountedPointer<CAction> > CActionListType;   // descriptive typedef only (no symbol); PDB member type list<CCountedPointer<NUISystem::CAction> >


class CScrollBarOutside : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CScrollBarOutside();
    virtual void Initialise();
    virtual void AddActionOnLeftClickedAbove(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnLeftClickedUnder(CCountedPointer<NUISystem::CAction> &);
    virtual void OnLeftClicked();
    virtual void SetScrollBar(NUISystem::CComponent *);
 public:
    CComponent*      PScrollBar;                            // +0x194
    CActionListType* PActionsOnLeftClickedAbove;            // +0x198
    CActionListType* PActionsOnLeftClickedUnder;            // +0x19C
};

CScrollBarOutside::~CScrollBarOutside()
{
    delete PActionsOnLeftClickedAbove;
    delete PActionsOnLeftClickedUnder;
}
} // namespace NUISystem