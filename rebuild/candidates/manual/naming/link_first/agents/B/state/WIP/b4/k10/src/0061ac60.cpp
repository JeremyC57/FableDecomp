// CTCInventoryQuests::DeactivateSelectedTestQuest() -- in test-quest mode, completes and deactivates the highlighted test quest and runs its "out" ini script when one is named and present
// Leaf: ?DeactivateSelectedTestQuest@CTCInventoryQuests@@QAEXXZ
// Callees: GetTestQuestsToDisplay(vector<CTestQuest>*) 0x0061A8A0, CQuestManager::SetQuestAsCompleted(const CCharString&,
// bool, bool, bool) 0x004B1D30, OnQuestFinishScreenDisplayed(const CCharString&) 0x004B0160 (only while the global flag
// 0x01375741 is set), DeactivateQuest(const CCharString&, unsigned long) 0x004B43D0 (the global quest manager
// 0x013B89FC), CCharString::operator!=(const char*) 0x0099E960 (with ""), operator+(const char*, const CCharString&)
// 0x0099F690 (__fastcall, hidden result in ecx), CCharString::ToWideString() const 0x0099E480, ~CCharString 0x0099EAE0,
// CAFile::PathExists(const CWideString&) 0x00999230 (__fastcall), CConsole::Get() 0x00414C90 and its config-file
// runner 0x009EC890 (name descriptive), ~CWideString 0x0099B510, the CTestQuest range destructor 0x004ABD90
// (__fastcall first/last + tag), free 0x00BFEA14.
// Layout (retail): ActiveTestQuestMode +0x157, TestQuestSelectedIndex +0x158 (Ego_r.pdb names, 0x20 below the PDB);
// CTestQuest QuestName +0x00, IniFile +0x10, OutiFile +0x14.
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
#define FABLE_RETAIL_CQUESTMANAGER_COMPLETE_PASS26
#define FABLE_RETAIL_CQUESTMANAGER_FAILQUEST
#define FABLE_RETAIL_CQUESTMANAGER_FINISHSCREEN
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
namespace NGlobalConsole { extern bool GEnableRegionLockingSaveSystem; }   // 0x01375741 (Ego_r / FableWin / Ego_d publics)

void CTCInventoryQuests::DeactivateSelectedTestQuest()
{
    if (!ActiveTestQuestMode)
        return;
    std::vector<CTestQuest> quests;
    GetTestQuestsToDisplay(quests);
    CTestQuest& quest = quests[TestQuestSelectedIndex];
    CQuestManager::Get().SetQuestAsCompleted(quest.QuestName, false, false, false);
    if (NGlobalConsole::GEnableRegionLockingSaveSystem)
        CQuestManager::Get().OnQuestFinishScreenDisplayed(quest.QuestName);
    CQuestManager::Get().DeactivateQuest(quest.QuestName, 0);
    if (quest.OutiFile != "") {
        CWideString path = ("Data\\Levels\\Ini\\" + quest.OutiFile).ToWideString();
        if (CAFile::PathExists(path))
            CConsole::Get().RunScript(path);
    }
}
