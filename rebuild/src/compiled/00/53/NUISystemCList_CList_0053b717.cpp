// NUISystem::CList::CList(const CList& other) -- the base copy constructor, then the same list defaults as CList(long), then the def's data
// Leaf: ??0CList@NUISystem@@QAE@ABV01@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053B717, 217 bytes, `ret 4`; CList TU (size-optimised); the body of CList(long) 0x0053B63E with
//   the base call to CChangingStateComponent(const CChangingStateComponent&) 0x0052CCA0 (landed, bound) instead of (long) 0x0052CC50.
// Names: ??0CList@NUISystem@@QAE@ABV01@@Z (Ego_r 0x005B4806 + FableWin 0x02192FB2; public, user-declared). Callees: the base copy
//   constructor (add-only opt-in FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR) and GetDataFromDef 0x0053822B.
// Was: a row-local model with the made-up vtable array (?CListPrimaryVTable etc.); now engine/NUISystem_CList.h (add-only opt-in
//   FABLE_RETAIL_CLIST_COPY_CTOR). The three vptr stores are the real ??_7CList@NUISystem@@6B..@ (bound, witness 0x0053B7F0).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_CLIST_GETDATAFROMDEF
#define FABLE_RETAIL_CLIST_COPY_CTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
CList::CList(const CList& other)
    : CChangingStateComponent(other),
      SelectedChild(0),
      NextScrollingChildAlpha(1.0f),
      NextScrollingChildPosition(0.0f, 0.0f),
      PActionsOnInactive(0),
      PActionsOnSelected(0),
      DefaultChild(-1),
      PInitialPositionDummy(0),
      PScrollBar(0),
      PScrollBarOutside(0),
      PListUp(0),
      PListDown(0),
      RecomputeOffsets(false),
      InputDelay(0.0f)
{
    GetDataFromDef();
}
}
