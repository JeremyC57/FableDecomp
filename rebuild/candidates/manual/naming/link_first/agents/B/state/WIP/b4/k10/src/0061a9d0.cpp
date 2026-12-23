// CTCInventoryQuests::MoveToNextTestQuest() -- in the test-quest list mode, selects the next displayed test quest (wrapping to the first and scrolling the window of 12 rows along)
// Leaf: ?MoveToNextTestQuest@CTCInventoryQuests@@QAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0061A9D0, 168 bytes (+ int3 padding), plain `ret`. Ego_r.pdb ?MoveToNextTestQuest@CTCInventoryQuests@@QAEXXZ.
// Callees: CTCInventoryQuests::GetTestQuestsToDisplay(vector<CTestQuest>&) 0x0061A8A0, std::__destroy_aux<CTestQuest*> 0x004ABD90
//   (__fastcall, the vector's destructor), free 0x00BFEA14 (~_Vector_base).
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

void CTCInventoryQuests::MoveToNextTestQuest()
{
    if (ActiveTestQuestMode) {
        std::vector<CTestQuest> quests;
        GetTestQuestsToDisplay(quests);
        if (TestQuestSelectedIndex >= quests.size() - 1) {
            TestQuestSelectedIndex = 0;
            TestQuestTopIndex = 0;
        } else {
            ++TestQuestSelectedIndex;
            if (TestQuestSelectedIndex - TestQuestTopIndex >= 12)
                ++TestQuestTopIndex;
        }
    }
}
