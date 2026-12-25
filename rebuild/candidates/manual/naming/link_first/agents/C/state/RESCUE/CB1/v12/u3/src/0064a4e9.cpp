// Leaf: ??0CQuestInfoElementTimer@CDrawQuestInfo@NPlayerGui@@QAE@ABVCTimer@@JM@Z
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
