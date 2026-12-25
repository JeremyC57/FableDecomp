// Leaf: ??1CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAE@XZ
#define FABLE_RETAIL_QUEST_BAR_DTOR_PASS33
#define FABLE_RETAIL_QUEST_HANDLE_DTOR_PASS33
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CPlayerGui.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementMiniGameBar::~CQuestInfoElementMiniGameBar()
{
    for (unsigned long i = 0; i < ExtraElements.size(); ++i)
        CPlayerGui::Get().GetQuestInfo().RemoveElement(ExtraElements[i]);
}
}
