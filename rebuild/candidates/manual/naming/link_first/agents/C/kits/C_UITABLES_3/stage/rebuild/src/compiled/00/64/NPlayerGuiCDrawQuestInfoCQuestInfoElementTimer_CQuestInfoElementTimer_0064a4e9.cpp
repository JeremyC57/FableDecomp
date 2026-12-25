// NPlayerGui::CDrawQuestInfo::CQuestInfoElementTimer::CQuestInfoElementTimer(const CTimer& timer, long graphic, float scale) -- a quest-info timer
//   element: the base element with the scale, the watched timer's index and the sprite graphic.
// Leaf: ??0CQuestInfoElementTimer@CDrawQuestInfo@NPlayerGui@@QAE@ABVCTimer@@JM@Z
// Identity (naming wave 11): ??0CQuestInfoElementTimer@CDrawQuestInfo@NPlayerGui@@QAE@ABVCTimer@@JM@Z (Ego_r.pdb 0x00690EEF, FableWin.pdb 0x020EEE7D):
//   nested in CDrawQuestInfo, the timer by const reference (same code as the pointer).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064A4E9, length 44 bytes (`ret 0Ch`, unaligned: a /Os module).
// Caller: the landed CDrawQuestInfo::AddTimer 0x0064F93F (`new CQuestInfoElementTimer(timer, graphic, scale)`, 0x24 bytes).
// Label correction: the manifest's `_Pair_base<CCharString,unsigned long>` is propagated; the body stores the
//   NPlayerGui::CDrawQuestInfo::CQuestInfoElementTimer vtable 0x0125A458 (rtti-vtables.tsv) after the base constructor.
// Callee: CQuestInfoElement::CQuestInfoElement(float scale) @ 0x00656795 (catalog "CVsyncCallbackTimerInfo", propagated).
// Shape: the float argument is re-pushed through the x87 (`fld ; push ecx ; fstp [esp]`). Graphic is a plain initialiser and TimerIndex a BODY
//   assignment: the initialiser store is scheduled above the vtable store and the CTimer read (which may alias the object) follows it; with both in the
//   initialiser list VC keeps declaration order, TimerIndex first and both stores below the vtable store.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENT_CTOR
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_TIMER_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTimer.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementTimer::CQuestInfoElementTimer(const CTimer& timer, long graphic, float scale)
    : CQuestInfoElement(scale), Graphic(graphic)
{
    TimerIndex = timer.TimerIndex;
}
}
