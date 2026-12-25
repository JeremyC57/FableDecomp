// NUISystem::CDynamicList::InsertChild(unsigned long index, CCountedPointer<CComponent>& child) -- add the child to the component, enter it into ScrollingChildren at the index and keep the selection on its entry
// Leaf: ?InsertChild@CDynamicList@NUISystem@@UAEXKAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005414A0. Identity: slot 147 of the NUISystem::CDynamicList vtable 0x01246E44; Ego_r.pdb / FableWin.pdb spell the function as above.
// Flags: /d2inlS12
// Inline-budget: /d2inlS12 -- only the size-optimised scaffolding COMDATs see it (the row body is /O2 and grades RELOCATION_MATCH from
//   S10 up): it expands allocator::allocate -> malloc in the _M_insert_overflow copy as the owner 0x00485DBC does (S11 and below call
//   ?allocate@?$allocator@PAVCComponent@NUISystem@@... out of line: 135 v 137 bytes); smallest N.
// NF213 (2026-11-21, q6333 / q6342): the header-less ChildVector stand-in (Insert @ 0x005418C0, Grow @ 0x00485DBC with an EmptyTag,
//   and a same-TU noinline Grow body) is the STLport vector<NUISystem::CComponent*> it stood for (Ego_r.pdb CDynamicList::
//   ScrollingChildren, +0x174). The calls now bind the two landed self leaves: vector::insert 0x005418C0 (declaration-only,
//   FABLE_RETAIL_STLP_VECTOR_INSERT_OUTOFLINE; was ?Insert@ChildVector@...) and the protected IAE vector::_M_insert_overflow
//   0x00485DBC (was ?Grow@ChildVector@..., whose same-TU stand-in body is gone). push_back's pick-any COMDAT
//   takes the owner 0x00486024's body through FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NUISYSTEM_CCOMPONENT_SIZE_BODY (Fidelity: scaffolding,
//   not retail).
// The growth body stays visible and out of line (OVERFLOW_OUTOFLINE): with it VC7.1 homes push_back's tag on the value slot as retail
//   does (0x00541526 / 0x0054152B); declaration-only gives DIFFER(334v334) (the value takes the dead index word). Its pick-any copy
//   is the owner's through FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY (Fidelity: scaffolding, not retail; cmpbody
//   137 = 137 with __copy_trivial / fill_n out of line as the owner calls them).
#define FABLE_RETAIL_STLP_VECTOR_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CDYNAMICLIST_MEMBERS
#define FABLE_RETAIL_CDYNAMICLIST_OVERRIDES
#include "engine/NUISystem_CDynamicList.h"
namespace NUISystem {
void CDynamicList::InsertChild(unsigned long index, CCountedPointer<CComponent>& child)
{
    if (BInitialised)
        CChangingStateComponent::AddChildDynamically(child);
    else
        CComponent::AddChild(child);
    if (index < ScrollingChildren.size()) {
        ScrollingChildren.insert(ScrollingChildren.begin() + index, child.Get());
    } else {
        index = ScrollingChildren.size();
        ScrollingChildren.push_back(child.Get());
    }
    if (BInitialised) {
        if (ScrollingChildren.size() == 1) {
            TopIndex = 0;
            SelectionIndex = 0;
            if (ChangedState() && GetCurrentStateIndex() == 1)
                ScrollingChildren[SelectionIndex]->ChangeState(3);
        } else if (index <= (unsigned long)SelectionIndex && (unsigned long)SelectionIndex < ScrollingChildren.size() - 1) {
            ++SelectionIndex;
            if (SelectionIndex >= TopIndex + NumVisible)
                TopIndex = SelectionIndex - NumVisible + 1;
        }
        ResetPositions();
    }
}
}
