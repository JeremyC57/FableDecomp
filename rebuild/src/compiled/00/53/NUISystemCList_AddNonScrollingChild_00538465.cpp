// NUISystem::CList::AddNonScrollingChildDynamically(CCountedPointer<CComponent>&) -- the base adds the child, then its component joins the non-scrolling children
// Leaf: ?AddNonScrollingChildDynamically@CList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00538465, 42 bytes; CList TU (size-optimised). Slot 146 of ??_7CList@NUISystem@@6BCUIInterface@1@@
//   (0x012462E4; engine/NUISystem_CList.h PDB slot order, landing def27_lr evidence/MIVT.txt).
// Names: ?AddNonScrollingChildDynamically@CList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z (Ego_r + FableWin name sets). Was: ?AddNonScrollingChild@CList@NUISystem@@QAEXABUSComponentRef_00538465@@@Z (a row-local model); now the shared header
//   engine/NUISystem_CList.h (FABLE_RETAIL_CLIST: retail sizeof 0x1FC).
// Callees: CChangingStateComponent::AddChildDynamically 0x0052CAB0 (qualified base call), STLport vector<CComponent*>::push_back 0x00486024
//   (out of line: FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE, as the landed CList::Initialise 0x0053B91E); the child's Data is homed in
//   the dead argument slot.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
void CList::AddNonScrollingChildDynamically(CCountedPointer<CComponent>& child)
{
    CChangingStateComponent::AddChildDynamically(child);
    NonScrollingChildren.push_back(child.Get());
}
}
