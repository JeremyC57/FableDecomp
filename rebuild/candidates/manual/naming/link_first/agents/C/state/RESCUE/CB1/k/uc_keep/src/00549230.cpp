// NUISystem::CTextSlider::Initialise() -- the draggable-base initialisation; hand the right and left arrows to the parent (add as child, re-parent, initialise); put the selected child into state 3; append a ULONG action parameter holding the selection to every action; reset the input timer
// Leaf: ?Initialise@CTextSlider@NUISystem@@UAEXXZ
// Name fix (NF380): the base at 0x0052C730 is NUISystem::CChangingStateComponent (retail RTTI base list (ghidra_out/rtti_bases.tsv) and the FableWin (debug) caller agree; was CDraggableInto, which retail RTTI puts under CHoverable).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00549230, length 528 bytes, `ret`.
// Callees: CChangingStateComponent::Initialise @ 0x0052C730 (manifest "CChangingStateComponent::Initialise" is propagated),
//          CCountedPointer<CComponent>::CCountedPointer(CComponent*) @ 0x00429C15, operator delete @ 0x00BFE9BC,
//          operator new @ 0x00BFEA1A, malloc @ 0x00BFEA0E (the STLport list node); component virtual slots 43
//          Initialise (+0xAC), 48 (+0xC0, descriptive SetState), 51 SetParent (+0xCC), 52 GetParent (+0xD0), 59 AddChild (+0xEC).
// Layout: the landed CTextSlider ctor 0x00549F60 / RevertValue 0x005491A0 model (retail = PDB - 0x30 up to Actions,
//         - 0x34 after): SelectedChild +0x15c, Actions +0x16c, LastInputTime +0x180, PLeftArrow +0x18c, PRightArrow
//         +0x190. The draggable base keeps the children vector (CCountedPointer<CComponent>, 8 bytes each) at +0xb0
//         and the frame-time float at +0x30. CActionParamULONG (vtable 0x0122F844, type 5) is 12 bytes; CAction keeps
//         its UI parameter list (list<CActionParam*>) at +4 (landed CManager::AddActionsListenIgnoreOnList model).
// Shape: the arrow blocks are the landed CSlider::Initialise 0x0054A5D0 ones (right arrow first); the parameter append
//        is STLport list::push_back inlined in its real shape (push_back -> insert(end(), x) with a copy-ctor iterator
//        -> _M_create_node: malloc'd node, placement copy of the pointer; prev read into a local before linking) --
//        a flattened push_back shrink-wraps the ebp push into the parameter branch.
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
void operator delete(void* p);                         // 0x00BFE9BC

// Inline-budget: /d2inlT39 (smallest; T39 to T61 are right) -- the size-compiled constructor of the component pointer 0x00429C15 is called at 0x0054924D and 0x005492CD; from T62 on and with
// the default it is expanded there (595 bytes for 515), at T38 and below more of the row is called (451). /d2inlS4 and S10 change nothing.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR
#define FABLE_RETAIL_CACTION_ADDPARAM_INLINE
#pragma optimize("s", on)
#include "engine/NUISystem_CTextSlider.h"
#include "engine/NUISystem_CActionParamULONG.h"
#pragma optimize("", on)
#include "engine/NUISystem_CAction.h"

namespace NUISystem {
void CTextSlider::Initialise()
{
    CChangingStateComponent::Initialise();
    if (PRightArrow) {
        CCountedPointer<CComponent> child(PRightArrow);
        GetParent()->AddChild(child);
        PRightArrow->SetParent(GetParent());
        PRightArrow->Initialise();
    }
    if (PLeftArrow) {
        CCountedPointer<CComponent> child(PLeftArrow);
        GetParent()->AddChild(child);
        PLeftArrow->SetParent(GetParent());
        PLeftArrow->Initialise();
    }
    if (SelectedChild < Children.size())
        Children[SelectedChild]->ChangeState(3);
    if (!Actions.empty()) {
        CActionParam* param = new CActionParamULONG(SelectedChild);
        for (unsigned int i = 0; i < Actions.size(); ++i)
            Actions[i]->AddParam(param);
    }
    LastInputTime = Time;
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's constructor and destructor are size-shaped in Fable.exe.
#pragma optimize("s", on)
