// NUISystem::CClickable::~CClickable() -- delete the four owned action lists (left-clicked, right-clicked, left-held, left-unclicked: each an STLport list<CCountedPointer<CAction> >), then ~CHoverable
// Leaf: ??1CClickable
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055B760, 197 bytes. Callers: the ??_G 0x0055B850 (slot 0 of the CClickable vtable
//   0x0124BD2C) and the derived clickables' destructors (four calls, four tail jumps: 0x0053E739, 0x0054DF47, 0x00558697 ..).
// Identity: the stores are the three CClickable vtables 0x0124BD2C (+0), 0x0124BD08 (+4, the CObserver subobject) and
//   0x0124BD00 (+0x18, CActionParam) -- RTTI .?AVCClickable@NUISystem@@ : CHoverable : CChangingStateComponent : CComponent :
//   CUIInterface, CObserver (mdisp 4), CActionParam (mdisp 0x18); Ego_r.pdb ??1CClickable@NUISystem@@UAE@XZ (user-declared:
//   the stores stay). The tail jump is ~CHoverable 0x0055BC30 (landed, ??1CHoverable@NUISystem@@UAE@XZ).
// Callees: std::_List_base<CCountedPointer<NUISystem::CAction> >::clear 0x005356A0 (kept out of line by VC7.1 from the _list.c
//   body in this TU, as retail; bound spelling ?clear@?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@..@std@@QAEXXZ);
//   free 0x00BFEA14 (the list sentinel); operator delete 0x00BFE9BC (the list object); ~CHoverable 0x0055BC30.
// Layout (Ego_r.pdb less the retail container growth: CHoverable 0x19C -> 0x16C): StateBeforeLeftClicked +0x16C,
//   WasLeftClicked +0x170, PActionsOnLeftClicked +0x174, PActionsOnLeftHeld +0x178, PActionsOnLeftUnclicked +0x17C,
//   StateBeforeRightClicked +0x180, WasRightClicked +0x184, PActionsOnRightClicked +0x188, InputDelay, LastInputTime.
// Shape: the body deletes in retail's order LeftClicked, RightClicked, LeftHeld, LeftUnclicked; each `delete` is the null
//   test, the inline ~list (= ~_List_base: clear() + free of the sentinel), then operator delete.
// Label: manifest "_global::CHoverable_destructor" named the base; this is the derived CClickable destructor.
// Header debt: engine/CHoverable.h / CObserver.h are flattened (vptr words + pads); the NUISystem chain is a local
//   polymorphic model with the RTTI base order (only the subobject offsets +4 / +0x18 and the CClickable members matter here).
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CHOVERABLE
extern "C" void __cdecl free(void* block);                                       // 0x00BFEA14
#include "engine/CCountedPointer.h"

#include "stlport/fable_containers.h"
#include "engine/NUISystem_CClickable.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CAction; enum EEvent; }
// namespace std

namespace NUISystem {
class CAction;
CClickable::~CClickable()
{
    delete PActionsOnLeftClicked;
    delete PActionsOnRightClicked;
    delete PActionsOnLeftHeld;
    delete PActionsOnLeftUnclicked;
}
} // namespace NUISystem