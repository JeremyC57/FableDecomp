// CTCInventoryQuests::GetTestQuestsToDisplay(std::vector<CTestQuest>& quests) -- copies the world's test quest list sorted, and unless "show all" is set keeps only the quests the quest manager reports active
// Leaf: ?GetTestQuestsToDisplay@CTCInventoryQuests@@QAEXAAV?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@@Z
// Pick-any: ?Release@?$CDefPointer@$$CBVCInventoryDef@@@@QAEXXZ (home 0x00484FF9) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Pick-any: ??1?$CDefPointer@$$CBVCInventoryDef@@@@QAE@XZ (home 0x0048548B) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Pick-any: ??$_Construct@VCRGBColour@@V1@@std@@YIXPAVCRGBColour@@ABV1@@Z (home 0x0045BB8F) is unused here; the copy is byte for byte that of the landed row 0x0061AD60.
// Callees: CTCBase::PeekWorld() const 0x00686A80, vector<CTestQuest>::operator= 0x00624A30 (manifest
// "vector_assign_questpair"), the std::sort instantiation 0x006257C0 (__fastcall first/last + the empty comparator by
// value; manifest "introsort_and_heapify"), CQuestManager::IsQuestActive(const CCharString&) 0x004AF610 (global
// 0x013B89FC), CTestQuest(const CTestQuest&) 0x004A89D0, vector<CTestQuest>::_M_insert_overflow(pos, const T&,
// const __false_type&, n, atend) 0x004ADB50, the CTestQuest range destructor 0x004ABD90, free 0x00BFEA14.
// Layout (retail): CWorld test quest list +0xC4, TestQuestShowAll +0x160 (Ego_r.pdb, 0x20 below the PDB); CTestQuest
// 28 bytes, QuestName +0x00.
// TU: one unit with its five callers 0x0061A9D0, 0x0061AA80, 0x0061AB30, 0x0061AC60 and 0x0061AD60 (Option S thin rows), in retail's order:
//   the PDBs have them in tc_inventory_quests.obj. Retail calls this function; the callers match only when the compiler sees its body
//   first (it then knows that the caller's local vector is not captured).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC
#define FABLE_RETAIL_CTCINVENTORYQUESTS_TESTQUESTS
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CTESTQUEST_NAMECOMPARE
#define FABLE_RETAIL_CTESTQUEST_NAMECOMPARE_BINARY_FUNCTION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ACTIVETESTQUESTS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE
#define FABLE_RETAIL_CTCINVENTORYQUESTS_TESTQUEST_ACTIONS
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATETESTQUESTCARD
#define FABLE_RETAIL_CQUESTMANAGER_FAILQUEST
#define FABLE_RETAIL_CWORLD_TELEPORTHEROTOHSP
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CQUESTMANAGER_COMPLETE_PASS26
#define FABLE_RETAIL_CQUESTMANAGER_FINISHSCREEN
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI   // __uninitialized_fill_n<CTestQuest*> takes its tag in the register form that 0x004ADB50 _M_insert_overflow has
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CTCINVENTORYBASE_DRAWTEXT
#define FABLE_RETAIL_CINVENTORYDEF_FULL
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_HEIGHT
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGER2D
#define FABLE_RETAIL_CRENDERMANAGER2D_BOXCOLOURS
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTestQuest.h"
#include "engine/CWorld.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryQuests.h"
#include "engine/CQuestManager.h"
#include "engine/CAFile.h"
#include "engine/CConsole.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBColour.h"
#include "engine/CDefString.h"
#include "engine/CInventoryDef.h"
#include "engine/CFontBank.h"
#include "engine/CFontManager.h"
#include "engine/CRenderManager.h"

void CTCInventoryQuests::GetTestQuestsToDisplay(std::vector<CTestQuest>& quests)                    // 0x0061A8A0
{
    quests = PeekWorld().GetActiveTestQuests();
    std::sort(quests.begin(), quests.end(), CTestQuestNameCompare());
    if (TestQuestShowAll)
        return;
    std::vector<CTestQuest> active;
    for (unsigned long i = 0; i < quests.size(); ++i)
        if (CQuestManager::Get().IsQuestActive(quests[i].QuestName))
            active.push_back(quests[i]);
    quests = active;
}

// ---- 0x0061A9D0 ----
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

// ---- 0x0061AA80 ----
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

// ---- 0x0061AB30 ----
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

namespace NGlobalConsole { extern bool GEnableRegionLockingSaveSystem; }   // 0x01375741 (Ego_r / FableWin / Ego_d publics)

// ---- 0x0061AC60 ----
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

// The NInventory header constants (FableWin.pdb: NInventory::`dynamic initializer for 'WHITE' / 'GREY' / 'BLACK' in each of 148 TUs;
// retail initialises them statically: no initializer code, read from .data) and this TU's three test-quest colours (no symbol survives
// in either PDB name set: descriptive names after the values). Internal linkage, as namespace-scope consts.
namespace NInventory {
const CRGBColour WHITE(255, 255, 255, 255);             // 0x0137D700
const CRGBColour GREY(125, 125, 175, 255);              // 0x0137D704
const CRGBColour BLACK(0, 0, 0, 255);                   // 0x0137D708
}
namespace {
const CRGBColour TEST_QUEST_GREEN(25, 100, 25, 255);    // 0x0137D70C
const CRGBColour TEST_QUEST_YELLOW(100, 100, 25, 255);  // 0x0137D710
const CRGBColour TEST_QUEST_RED(100, 25, 25, 255);      // 0x0137D714
}

// Established spellings (no PDB data symbols): VIRTUAL_SCREEN_WIDTH / HEIGHT, PRenderManager (the landed CPlayer::DrawFreeCamDebug
// 0x00487570). GFACoordToVCoord: Ego_r.pdb / FableWin.pdb ?GFACoordToVCoord@@YIXABVC2DVector@@AAV1@@Z (no shared header declares it).
extern double VIRTUAL_SCREEN_WIDTH;                     // 0x013961E8
extern double VIRTUAL_SCREEN_HEIGHT;                    // 0x013961F0
extern CRenderManager* GPRenderManager;                  // 0x013B8384 (Ego_r / FableWin / Ego_d publics; NF236: was PRenderManager)
void __fastcall GFACoordToVCoord(const C2DVector& in, C2DVector& out);   // 0x009E21D0

// ---- 0x0061AD60 ----
void CTCInventoryQuests::DrawActiveTestQuests(const CEnginePrimitivePrepareInfo& info)
{
    C2DBoxF screen(0.0f, 0.0f, (float)VIRTUAL_SCREEN_WIDTH, (float)VIRTUAL_SCREEN_HEIGHT);
    std::vector<CRGBColour> colours(4, CRGBColour(0, 0, 0));
    colours[1].Initialise(100, 0, 100, 255);
    colours[2].Initialise(0, 100, 100, 255);
    colours[3].Initialise(0, 0, 128, 255);
    GPRenderManager->Draw2DBoxColours(screen, &colours[0], 0);

    const CFontBank* font = PFontManager->GetFont(GetPDef()->GenericFont).Get();
    C2DVector title_pos(GetPDef()->QuestCardInfo2TLPos.X, GetPDef()->QuestCardInfo2TLPos.Y);
    DrawInventoryText(title_pos, *font, CWideString(L"Test Quest Mode"), NInventory::TEXT_LAYOUT_LEFT, CRGBColour(0, 0, 0), false);

    C2DVector pos = GetPDef()->QuestCardInfoTLPos;
    pos.X += GetPDef()->QuestCardInfoTextOffset.X;
    pos.Y -= 60.0f;
    GFACoordToVCoord(pos, pos);

    long count = 0;
    CCharString selected_hsp;
    std::vector<CTestQuest> quests;
    GetTestQuestsToDisplay(quests);
    if (TestQuestTopIndex > 0) {
        C2DVector dots_pos(pos.X, pos.Y - GFAYToVY((float)font->GetFontHeight()));
        CWideString dots(L"...");
        Draw2DText(dots_pos, dots, *font, NInventory::WHITE, 0.8f, false);
    }
    for (std::vector<CTestQuest>::iterator it = quests.begin() + TestQuestTopIndex; it != quests.end(); ++it, ++count) {
        bool selected = false;
        if (count == 12) {
            CWideString dots(L"...");
            Draw2DText(pos, dots, *font, NInventory::WHITE, 0.8f, false);
            break;
        }
        CRGBColour colour = NInventory::WHITE;
        if (count == TestQuestSelectedIndex - TestQuestTopIndex) {
            selected = true;
            selected_hsp = it->HSPName;
        }
        switch (it->ColourIndex) {
        case 0: colour = TEST_QUEST_RED; break;
        case 1: colour = TEST_QUEST_YELLOW; break;
        case 2: colour = TEST_QUEST_GREEN; break;
        }
        if (selected) {
            static bool flash = false;                  // 0x013B8C84
            if (flash)
                colour = NInventory::WHITE;
            flash = !flash;
        }
        CCharString name = it->DisplayName;
        if (name == "")
            name = it->QuestName;
        if (CQuestManager::Get().IsQuestActive(it->QuestName))
            name += " [Active]";
        Draw2DText(pos, name.ToWideString(), *font, colour, 0.8f, false);
        pos.Y += GFAYToVY((float)(font->GetFontHeight() + 4));
    }

    title_pos.Y += (float)font->GetFontHeight() * 2.0f;
    DrawInventoryText(title_pos, *font, CWideString(L"Selected HSP:"), NInventory::TEXT_LAYOUT_LEFT, CRGBColour(0, 0, 0), false);
    if (selected_hsp.IsEmpty())
        selected_hsp = "<unspecified>";
    DrawInventoryText(C2DVector(380.0f, 370.0f), *font, CWideString(L"[X] - Activate"), NInventory::TEXT_LAYOUT_LEFT, CRGBColour(0, 0, 0), false);
    DrawInventoryText(C2DVector(380.0f, 390.0f), *font, CWideString(L"[B] - Deactivate & Complete"), NInventory::TEXT_LAYOUT_LEFT,
                      CRGBColour(0, 0, 0), false);
    DrawInventoryText(C2DVector(380.0f, 410.0f), *font, CWideString(L"[Y] - Toggle Active Quests"), NInventory::TEXT_LAYOUT_LEFT,
                      CRGBColour(0, 0, 0), false);
    title_pos.Y += (float)font->GetFontHeight();
    DrawInventoryText(title_pos, *font, selected_hsp.ToWideString(), NInventory::TEXT_LAYOUT_LEFT, CRGBColour(0, 0, 0), false);
}
