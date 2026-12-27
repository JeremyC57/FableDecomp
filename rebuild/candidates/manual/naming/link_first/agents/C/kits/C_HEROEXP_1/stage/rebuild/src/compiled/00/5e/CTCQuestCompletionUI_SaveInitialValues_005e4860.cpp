// CTCQuestCompletionUI::SaveInitialValues(const CCharString& script_name) -- keeps the hero's renown, money and experience at the start of the quest, by the definition of its card
// Leaf: ?SaveInitialValues@CTCQuestCompletionUI@@QAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E4860, 375 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CQuestManager::GetActiveQuestCardFromScriptName 0x004B0C80, map<long, unsigned long>::operator[] 0x005E9760.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_ACTIVATEREAL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_BOASTUI
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_TOTALS
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_TOTALEXPERIENCE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCQuestCompletionUI.h"
#include "engine/CQuestManager.h"
#include "engine/CTCQuestCard.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHeroExperience.h"

void CTCQuestCompletionUI::SaveInitialValues(const CCharString& script_name)
{
    CThing* pcard_thing = CQuestManager::Get().GetActiveQuestCardFromScriptName(script_name);
    CTCQuestCard* ptc_card;
    if (pcard_thing && pcard_thing->GetTC(TCI_QUEST_CARD, &ptc_card) && ptc_card) {
        unsigned short quest = ptc_card->GetParentThing().GetDefGlobalIndex();
        if (quest) {
            CTCHeroStats* ptc_stats;
            if (GetParentThing().GetTC(&ptc_stats))
                StartQuestRenown[quest] = ptc_stats->GetRenownTotal();
            if (GetParentThing().GetTC(&ptc_stats))
                StartQuestGold[ptc_card->GetParentThing().GetDefGlobalIndex()] = ptc_stats->GetTotalMoneyEarned();
            CTCHeroExperience* ptc_experience;
            if (GetParentThing().GetTC(&ptc_experience))
                StartQuestExperience[ptc_card->GetParentThing().GetDefGlobalIndex()] = ptc_experience->GetTotalExperience();
        }
    }
}
