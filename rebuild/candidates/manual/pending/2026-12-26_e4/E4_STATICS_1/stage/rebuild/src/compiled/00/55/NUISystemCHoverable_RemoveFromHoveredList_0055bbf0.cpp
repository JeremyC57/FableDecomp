// NUISystem::CHoverable::RemoveFromHoveredList() -- take this component out of the shared hovered-component list
// Leaf: ?RemoveFromHoveredList@CHoverable@NUISystem@@UAEXXZ
// Naming (NF524, 2026-11-30; RHP28-2 local-model respell, DEBT: engine/CHoverable.h is a generated flat global `struct CHoverable` with no
//   virtuals and no NUISystem namespace, so it cannot model NUISystem::CHoverable's vftable slot (R520-2 (ii)'s checkable reason)): `virtual` on
//   RemoveFromHoveredList (slot 133). The local model is empty (no data member; the body uses only `this` and the static list), so the
//   vfptr it takes moves no offset (sizeof 1 -> 4, R488-1 as NF520 B1's COpinionDeedMaskDef); no vftable is emitted, no ctor.
//   Self ?RemoveFromHoveredList@CHoverable@NUISystem@@QAEXXZ -> ?RemoveFromHoveredList@CHoverable@NUISystem@@UAEXXZ (Ego_r.pdb + FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055BBF0, 52 bytes (plain `ret`).
// Callee: free @ 0x00BFEA14 (the list node).
// Label: the catalog "NUISystem::CMenuEntry::vfunc_133" is the first vtable listing this body; the CHoverable vtable
// 0x0124BFB4 holds it at slot 133 and Ego_r.pdb names ?RemoveFromHoveredList@CHoverable@NUISystem@@UAEXXZ (CHoverable::
// IgnoreEvent 0x0055BD50 calls it through slot 133).
// Layout: the static list<CComponent*> of hovered components at 0x013B8AD4 (STLport, the sentinel pointer; read by the
// hover code 0x0055A6CD..0x0055C0ED); the name is descriptive.
// Shape: STLport `std::find(begin, end, this)` inlined (`this` stays in ecx, the loop aligned with `lea esp,[esp]`); the
// not-found loop exit returns at once, the found arm re-tests against end and erases the node (unlink, free).
#define FABLE_RETAIL_STLP_FIND_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

namespace NUISystem {
enum EEvent { EVENT_NONE };
class CObserver {                                  // vtable 0x01246020
public:
    virtual ~CObserver();                          // slot 0
    virtual void ProcessEvent(EEvent event) = 0;   // slot 1 (+0x04)
    virtual bool IsObservingEvent(EEvent event);   // slot 2 (+0x08), 0x0052D900
    virtual void ObserveEvent(EEvent event);       // slot 3 (+0x0c), 0x0052DA20
    virtual void IgnoreEvent(EEvent event);        // slot 4 (+0x10), 0x0052D940
    virtual void IgnoreAllEvents();                // slot 5 (+0x14), 0x0052D9A0
};
}

namespace NUISystem {
class CComponent;
class CHoverable {
protected:
    static std::list<CHoverable*> GAlreadyHovered;      // 0x013B8AD4
public:
    virtual void RemoveFromHoveredList();
};

void CHoverable::RemoveFromHoveredList()
{
    std::list<CHoverable*>::iterator it = std::find(GAlreadyHovered.begin(), GAlreadyHovered.end(), this);
    if (it != GAlreadyHovered.end())
        GAlreadyHovered.erase(it);
}
}