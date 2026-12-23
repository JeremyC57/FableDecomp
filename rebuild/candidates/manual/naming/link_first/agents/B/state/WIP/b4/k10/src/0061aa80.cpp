// 0061aa80 CTCInventoryQuests::MoveToPreviousTestQuest
// Leaf: ?MoveToPreviousTestQuest@CTCInventoryQuests@@QAEXXZ
// Flags:
// Form: the shared headers instead of row-local models.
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
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTestQuest.h"
#include "engine/CWorld.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryQuests.h"
#include "engine/CQuestManager.h"

void CTCInventoryQuests::MoveToPreviousTestQuest()
{
    if (ActiveTestQuestMode) {
        if (TestQuestSelectedIndex <= 0) {
            std::vector<CTestQuest> quests;
            GetTestQuestsToDisplay(quests);
            TestQuestSelectedIndex = quests.size() - 1;
            TestQuestTopIndex = TestQuestSelectedIndex - 11;
            if (TestQuestTopIndex < 0)
                TestQuestTopIndex = 0;
        } else {
            --TestQuestSelectedIndex;
            if (TestQuestSelectedIndex < TestQuestTopIndex)
                --TestQuestTopIndex;
        }
    }
}
