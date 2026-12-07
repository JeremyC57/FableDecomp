// NUISystem::CList::SetActionOnScrollDown(CCountedPointer<CAction>&) -- share the given action as the ScrollDown action
// Leaf: ?SetActionOnScrollDown@CList@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CED4, 23 bytes: `mov eax,[esp+4] ; push [eax+4] ; add ecx,1BCh ; push [eax] ; call ShareData 0x0053CEAE ; ret 4`
//   (CPActionOnScrollDown +0x1BC = action: the inline operator= expanded). Slot 155 of ??_7CList@NUISystem@@6BCUIInterface@1@@.
// Names: Ego_r + FableWin name sets (release\ui_list.obj 90, debug\ui_list.obj 9). Was ?SetActionOnScrollDown@CList@NUISystem@@UAEXAAUCActionPointer@2@@Z
//   (a row-local CActionPointer model, `void operator=`); now a port onto engine/NUISystem_CList.h + CCountedPointer.h (R28-1: the PDB
//   `CCountedPointer& operator=` unchanged).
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
