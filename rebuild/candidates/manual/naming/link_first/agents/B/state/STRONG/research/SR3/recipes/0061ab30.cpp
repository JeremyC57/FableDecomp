// Leaf: ?ActivateSelectedTestQuest@CTCInventoryQuests@@QAEXXZ
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC
#define FABLE_RETAIL_CTCINVENTORYQUESTS_TESTQUESTS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_TESTQUEST_ACTIONS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_GETTESTQUESTSTODISPLAY_BODY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CTESTQUEST_NAMECOMPARE
#define FABLE_RETAIL_CTESTQUEST_NAMECOMPARE_BINARY_FUNCTION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ACTIVETESTQUESTS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATETESTQUESTCARD
#define FABLE_RETAIL_CQUESTMANAGER_FAILQUEST
#define FABLE_RETAIL_CWORLD_TELEPORTHEROTOHSP
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTestQuest.h"
#include "engine/CWorld.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryQuests.h"
#include "engine/CQuestManager.h"
#include "engine/CAFile.h"
#include "engine/CConsole.h"

void CTCInventoryQuests::ActivateSelectedTestQuest()
{
    if (!ActiveTestQuestMode)
        return;
    std::vector<CTestQuest> quests;
    GetTestQuestsToDisplay(quests);
    CTestQuest& quest = quests[TestQuestSelectedIndex];
    if (quest.IniFile != "") {
        CWideString path = ("Data\\Levels\\Ini\\" + quest.IniFile).ToWideString();
        if (CAFile::PathExists(path))
            CConsole::Get().RunScript(path);
    }
    CQuestManager::Get().DeactivateQuest(quest.QuestName, 0);
    CQuestManager::Get().ClearQuestPersistScript(quest.QuestName);
    GetWorld().TeleportHeroToHSP(quest.HSPName);
    if (quest.QuestCardDefName != "")
        CQuestManager::Get().ActivateTestQuestCard(quest.QuestName, quest.QuestCardDefName);
    else
        CQuestManager::Get().ActivateQuest(quest.QuestName, true, true);
}
