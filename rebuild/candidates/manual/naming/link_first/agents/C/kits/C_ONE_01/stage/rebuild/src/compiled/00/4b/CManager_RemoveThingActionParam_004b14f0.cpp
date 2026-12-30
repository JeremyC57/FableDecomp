// CQuestManager::AddFeatCard(long, const CCharString&, const CCharString&) (Ego_r.pdb, FableWin.pdb; called by CGameScriptInterface::AddFeatCard 0x00891540): adds a card for the feat unless the list has one.
// Leaf: ?AddFeatCard@CQuestManager@@QAEXJABVCCharString@@0@Z
// Naming (R1, 2026-12-24): the self was ?RemoveThingActionParam@CManager@@QAEXJABVCCharString@@0@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B14F0, length 152 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_BOASTMADE
#define FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
#define FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CQUESTMANAGER_ADDFEATCARD_ONE
#include "engine/CQuestManager.h"
void CQuestManager::AddFeatCard(long feat_index, const CCharString& def_name, const CCharString& script_name)
{
    struct SFind { static FABLE_FORCEINLINE std::list<CQuestCard>::iterator FindFeatCard(CQuestManager* manager, long feat_index)       // descriptive
    {
        std::list<CQuestCard>::iterator end = manager->AvailableQuestCardTypes.end();
        std::list<CQuestCard>::iterator it = manager->AvailableQuestCardTypes.begin();
        while (it != end && (*it).FeatIndex != feat_index)
            ++it;
        return it;
    } };
    if (SFind::FindFeatCard(this, feat_index) == AvailableQuestCardTypes.end()) {
        CQuestCard card;
        card.DefName = def_name;
        card.ScriptName = script_name;
        card.Replayable = false;
        card.FeatIndex = feat_index;
        AvailableQuestCardTypes.push_back(card);
        QuestCardsNeedUpdating = true;
    }
}
