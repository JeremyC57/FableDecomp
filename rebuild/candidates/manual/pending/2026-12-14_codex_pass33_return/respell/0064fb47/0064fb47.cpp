// Leaf: ?AddTick@CDrawQuestInfo@NPlayerGui@@QAEJW4EGameAction@@_NM@Z
// Flags: /O2 /Oy /W3
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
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
#define FABLE_RETAIL_CUSERPROFILEMANAGER_HUDTOOLTIP
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_GETACTIONNAME
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#include "engine/CActionInputControl.h"
#include "engine/CUserProfileManager.h"
#include "engine/CGamePlayerInterface.h"

long NPlayerGui::CDrawQuestInfo::AddTick(EGameAction action, bool ticked, float scale)
{
    CActionInputControl input;
    if (CUserProfileManager::Get().GetAssignedInputForAction(action, true, &input)
        || CUserProfileManager::Get().GetAssignedInputForAction(action, false, &input)) {
        CWideString text;
        if (CGamePlayerInterface::GetActionName(input, text, true)) {
            CCountedPointer<CQuestInfoElementTick> tick(new CQuestInfoElementTick(text, ticked, scale));
            AddElement(tick);
            return tick->ID;
        }
    }
    return -1;
}
