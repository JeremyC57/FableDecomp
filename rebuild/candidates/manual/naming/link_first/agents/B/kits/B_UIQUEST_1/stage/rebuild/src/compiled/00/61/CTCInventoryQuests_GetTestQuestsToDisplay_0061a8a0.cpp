// CTCInventoryQuests::GetTestQuestsToDisplay(vector<CTestQuest>* quests) -- copies the world's test quest list sorted, and unless "show all" is set keeps only the quests the quest manager reports active
// Leaf: ?GetTestQuestsToDisplay@CTCInventoryQuests@@QAEXAAV?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@@Z
// Callees: CTCBase::PeekWorld() const 0x00686A80, vector<CTestQuest>::operator= 0x00624A30 (manifest
// "vector_assign_questpair"), the std::sort instantiation 0x006257C0 (__fastcall first/last + the empty comparator by
// value; manifest "introsort_and_heapify"), CQuestManager::IsQuestActive(const CCharString&) 0x004AF610 (global
// 0x013B89FC), CTestQuest(const CTestQuest&) 0x004A89D0, vector<CTestQuest>::_M_insert_overflow(pos, const T&,
// const __false_type&, n, atend) 0x004ADB50, the CTestQuest range destructor 0x004ABD90, free 0x00BFEA14.
// Layout (retail): CWorld test quest list +0xC4, TestQuestShowAll +0x160 (Ego_r.pdb, 0x20 below the PDB); CTestQuest
// 28 bytes, QuestName +0x00.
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
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTestQuest.h"
#include "engine/CWorld.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryQuests.h"
#include "engine/CQuestManager.h"

// Scaffolding, not retail: references the header body so that this row emits it.
namespace { typedef void (CTCInventoryQuests::*GetTestQuestsToDisplayFn)(std::vector<CTestQuest>&); }
GetTestQuestsToDisplayFn FABLE_FASTCALL ScaffoldGetTestQuestsToDisplay() { return &CTCInventoryQuests::GetTestQuestsToDisplay; }
