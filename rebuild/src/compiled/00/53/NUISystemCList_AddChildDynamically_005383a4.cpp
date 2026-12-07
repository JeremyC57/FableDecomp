// NUISystem::CList::AddChildDynamically(CCountedPointer<CComponent>&) -- the base adds the child, then the newest child joins the non-scrolling children
// Leaf: ?AddChildDynamically@CList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005383A4, 57 bytes; CList TU (size-optimised). Slot 60 of ??_7CList@NUISystem@@6BCUIInterface@1@@
//   (0x012462E4; engine/NUISystem_CList.h PDB slot order, landing def27_lr evidence/MIVT.txt).
// Names: ?AddChildDynamically@CList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z (Ego_r + FableWin name sets). Was: ?AddChildDynamically@CList@NUISystem@@QAEXPAUCComponent_005383a4@@@Z (a row-local model); now the shared header
//   engine/NUISystem_CList.h (FABLE_RETAIL_CLIST: retail sizeof 0x1FC).
// Callees: CChangingStateComponent::AddChildDynamically 0x0052CAB0 (qualified base call), STLport vector<CComponent*>::push_back
//   0x00486024 (out of line: FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE, as the landed CList::Initialise 0x0053B91E). The child read is
//   CComponent::Children (+0xB0, 8-byte counted pointers) at size()-1; its Data is homed in the dead argument slot.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
void CList::AddChildDynamically(CCountedPointer<CComponent>& child)
{
    CChangingStateComponent::AddChildDynamically(child);
    NonScrollingChildren.push_back(Children[Children.size() - 1].Get());
}
}
