// CCountedPointer<NUISystem::CAction>::ShareData(NUISystem::CAction* data, CCPPointerInfo* info) -- share another pointer's count block
// Leaf: ?ShareData@?$CCountedPointer@VCAction@NUISystem@@@@QAEXPAVCAction@NUISystem@@PAVCCPPointerInfo@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CEAE, 38 bytes, `ret 8`: `if (Info != info) { ReleaseData() (call 0x00429160); Data = data; Info = info;
//   if (info) ++info->RefCount; }` in size code; called only by the two inline setters 0x0053CE97 / 0x0053CED4 that this TU emits around it.
// Names: Ego_r + FableWin name sets (Ego_r release\ui_list.obj 87, the CCountedPointer<CAction> instantiation). Was ?ShareData@CCPtr@@QAEXPAXPAJ@Z (a
//   descriptive stand-in on a row-local struct); now the shared engine/CCountedPointer.h body (FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA).
// TU: the CList(long) constructor TU (as the landed ??_G row 0x0053CFA6 and the CFrontEndList thunk 0x0054DA60): the constructor needs the
//   vftables, which reference the in-class inline setters (engine/NUISystem_CList.h FABLE_RETAIL_CLIST_INLINE_ACTION_SETTERS), so VC7.1
//   compiles them here as deferred inline functions, expands the inline CCountedPointer& operator= into each under /Os and emits
//   CCountedPointer<CAction>::ShareData out of line between them, in retail's order (0x0053CE97, 0x0053CEAE, 0x0053CED4). The
//   constructor body is the 0x0053B63E row's, repeated so this TU emits the same vftables; ~CList 0x0053B7F0 is declared only.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_CLIST_GETDATAFROMDEF
#define FABLE_RETAIL_CLIST_INLINE_ACTION_SETTERS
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
