// Leaf: ??0CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAE@W4EMiniGameType@@@Z
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENT_CTOR
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/EGameAction.h"
class CCounter;
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementMiniGameBar::CQuestInfoElementMiniGameBar(EMiniGameType type)
    : CQuestInfoElement(2.0f), Type(type), Percentage(0.0f), Colour(255, 255, 255, 255), FadeColour(255, 255, 255, 255),
      Updatable(true), Graphic(0)
{
}
}
