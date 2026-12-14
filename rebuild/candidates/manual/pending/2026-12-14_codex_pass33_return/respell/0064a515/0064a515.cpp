// Leaf: ??1CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_QUEST_HANDLE_DTOR_PASS33
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_QUEST_BAR_DTOR_PASS33
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CPlayerGui.h"

NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar::~CQuestInfoElementMiniGameBar()
{
    for (unsigned i = 0; i < ExtraElements.size(); ++i)
        CPlayerGui::Get().GetQuestInfo().RemoveElement(ExtraElements[i]);
}
