// Leaf: ??0CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAE@W4EMiniGameType@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CRGBCOLOUR
#pragma optimize("s", on)
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/EGameAction.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"

NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar::CQuestInfoElementMiniGameBar(EMiniGameType type)
    : CQuestInfoElement(2.0f), Type(type), Percentage(0.0f),
      Colour(255, 255, 255, 255), FadeColour(255, 255, 255, 255),
      Updatable(true), Graphic(0)
{
}
