// NUISystem::CList::CList(long defIndex) -- the base component, the list members' defaults, then the def's data
// Leaf: ??0CList@NUISystem@@QAE@J@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053B63E, 217 bytes, `ret 4`; CList TU (size-optimised). Called by the factory 0x0041D4AD
//   (`push 1FCh`) and the derived constructors (CFrontEndList 0x0054C3A0).
// Names: ??0CList@NUISystem@@QAE@J@Z (Ego_r + FableWin; public). Callees: CChangingStateComponent(long) 0x0052CC50,
//   GetDataFromDef 0x0053822B (FABLE_RETAIL_CLIST_GETDATAFROMDEF). The three vptr stores are the class's real vftables
//   ??_7CList@NUISystem@@6BCUIInterface@1@@ 0x012462E4 / 6BCObserver@1@@ 0x012462BC / 6BCActionParam@1@@ 0x012462B4 (bound since
//   landing def27_lr, witness 0x0053B7F0).
// Was: a row-local model over the donor engine/CList.h + quarantine CComponent.h with a made-up vtable array
//   (?CListPrimaryVTable / ?CListObserverVTable / ?CListCountedObserverVTable, deleted by this run); now engine/NUISystem_CList.h.
//   Member initializers in declaration order (the PDB fields); members retail leaves unset (LastInputTime, the offsets, alphas,
//   PDefPositionOffset / PDefAlphaOffset) are not initialised. The define set matches ~CList 0x0053B7F0's TU so the emitted
//   vftables carry the same slot spellings (QUICKACCESS_MAGIC_TEST_PASS27: CListState is a struct in both PDBs).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_CLIST_GETDATAFROMDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
CList::CList(long defIndex)
    : CChangingStateComponent(defIndex),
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
