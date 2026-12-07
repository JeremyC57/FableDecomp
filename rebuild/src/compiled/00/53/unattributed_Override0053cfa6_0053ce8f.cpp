// NUISystem::CList::`vector deleting destructor' `adjustor{24}' -- CActionParam sub-object (+0x18) entry: this -= 0x18, jump to ??_G 0x0053CFA6
// Leaf: ??_ECList@NUISystem@@WBI@AEPAXI@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CE8F, 8 bytes: `sub ecx,18h ; jmp 0x0053CFA6`.
// Names: ??_ECList@NUISystem@@WBI@AEPAXI@Z (compiler-generated for the retail layout: Ego_d carves the same thunk at its debug offset, ??_ECList@NUISystem@@WCA@AEPAXI@Z; precedent the landed 0x0054DA60). NF424: retail's deleting destructor is the scalar ??_G (slot 0 of the primary vftable); the
//   this-adjusting thunks keep the ??_E spelling (vftables ??_7CList@NUISystem@@6BCObserver@1@@ / 6BCActionParam@1@@ slot 0).
// TU: the CList(long) constructor TU (as the landed CFrontEndList thunk 0x0054DA60): the constructor needs the vftables, so VC7.1
//   emits them with ??_G and both adjustor thunks here; ~CList 0x0053B7F0 is declared only (engine/NUISystem_CList.h). The
//   constructor body is the 0x0053B63E row's, repeated so this TU emits the same vftables.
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
