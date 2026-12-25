// Grade: RELOCATION_MATCH
// NUISystem::CScrollableList::~CScrollableList() -- mark both scroll arrows for deletion using method 2 and an empty associated-parent list
// Leaf: ??1CScrollableList@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00555390, 174 bytes through the ret at 0x0055543D; the two int3 bytes behind it are alignment.
// Identity: RTTI COL 0x0133AC88 / CHD 0x0133AC78 give the bases CUIInterface, CObserver and CActionParam (+0, +4, +0x18); the adjustor thunks 0x005562D0 and
//   0x005562E0 jump to the deleting destructor 0x005562F0, which calls this function.
// Members: PUpArrow +0x170 and PDownArrow +0x174 (Ego_r.pdb has them at +0x1A0 / +0x1A4), CDeletion::Method +0 and AssociatedParents +4 (Ego_r.pdb).
// Callees: CDeletion's copy constructor 0x0042CD84, ~_List_base<CComponent*> 0x0042ABCA, ~CChangingStateComponent 0x0052CCF0; the list's head node comes from
//   the CRT malloc import thunk 0x00BFEA0E. The default constructor of CDeletion is expanded here.
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_CSCROLLABLELIST_OVERRIDES
#include "engine/NUISystem_CScrollableList.h"
#include "engine/NUISystem_CDeletion.h"
// Scaffolding: CDeletion's two constructors with the shared texts, in the size shape they have in Fable.exe (0x0042BED4, 0x0042CD84). The destructor below expands
// the first and calls the second. The pragma at the end of the file gives the list<CComponent*> templates (0x0042ABCA ...) their size shape.
#pragma optimize("s", on)
inline NUISystem::CDeletion::CDeletion() { }
__declspec(noinline) inline NUISystem::CDeletion::CDeletion(const CDeletion& other) : Method(other.Method), AssociatedParents(other.AssociatedParents) { }
#pragma optimize("", on)
NUISystem::CScrollableList::~CScrollableList() {
    CDeletion deletion;
    deletion.Method = CDeletion::UI_DELETE_ALL_INSTANCES;
    if (PUpArrow) { PUpArrow->SetDeletion(deletion); PUpArrow=0; }
    if (PDownArrow) { PDownArrow->SetDeletion(deletion); PDownArrow=0; }
}
#pragma optimize("s", on)
