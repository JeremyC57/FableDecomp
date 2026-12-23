// NScript::CV_MazeResearchScript::CHistoryBookcase::Main() -- the bookcase: once used by the hero it shows the four pages of the journal, and the quest goes on to the empty grave
// Leaf: ?Main@CHistoryBookcase@CV_MazeResearchScript@NScript@@EAEXXZ
// Name: slot 1 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_MazeResearchScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EA7B40, 938 bytes (+ int3 padding).
// Callees: IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / 0x0099EAE0, CScriptThing dtor 0x004AA840; GameCalls slots
//   7 NewScriptFrame, 40 MsgIsGameInfoClickedPast, 72 GetThingWithScriptName, 115 DisplayGameInfo, 296 SetQuestCardObjective,
//   350 MiniMapAddMarker, 352 MiniMapRemoveMarker, 447 SetThingAsUsable, 655 GetActiveQuestName (by value); CScriptThing slot 20
//   MsgIsUsedBy (+0x50). Strings "HUD_ORB_QUEST_VIGNETTE" 0x01258A64, "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E,
//   "HeroGuildComplexInside" 0x01238FCC, "TEXT_QUEST_MAZE_RESEARCH_OBJECTIVE_02" 0x012EE578, "EmptyGrave" 0x012EE4B4,
//   "TEXT_QST_B01_JOURNAL_ENTRY_10/20/30/40" 0x012EE558 / 0x012EE538 / 0x012EE518 / 0x012EE4F8.
// Layout: entity-script model of the landed CDrinkingHobbe::Main 0x00D9BF60 (GameCalls interface copied from it). CHistoryBookcase
//   (Ego_r.pdb, 28 bytes): ParentClass +0x14, PMasterData +0x18; CV_MazeResearchScript::BookRead PDB +0x5d = retail +0x49
//   (quest-script base 0x14 smaller).
// Shape: generated script code (no predicate in this Main); `!Me.MsgIsUsedBy(...)` materialises the negation (`neg/sbb/inc`)
//   before the name's destructor.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_MAZERESEARCHSCRIPT_CHISTORYBOOKCASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_MazeResearchScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_MazeResearchScript::CHistoryBookcase::Main()
{
    if (!ParentClass.BookRead) {
        if (IsActiveThreadTerminating()) return;
        Game->SetThingAsUsable(Me, true);
        Game->MiniMapAddMarker(Me, "HUD_ORB_QUEST_VIGNETTE");
        while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_MAZE_RESEARCH_OBJECTIVE_02", "HeroGuildComplexInside", "");
        Game->MiniMapRemoveMarker(Me);
        Game->MiniMapAddMarker(Game->GetThingWithScriptName("EmptyGrave"), "HUD_ORB_QUEST_VIGNETTE");
        ParentClass.BookRead = true;
        Game->DisplayGameInfo("TEXT_QST_B01_JOURNAL_ENTRY_10");
        while (!Game->MsgIsGameInfoClickedPast()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        Game->DisplayGameInfo("TEXT_QST_B01_JOURNAL_ENTRY_20");
        while (!Game->MsgIsGameInfoClickedPast()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        Game->DisplayGameInfo("TEXT_QST_B01_JOURNAL_ENTRY_30");
        while (!Game->MsgIsGameInfoClickedPast()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        Game->DisplayGameInfo("TEXT_QST_B01_JOURNAL_ENTRY_40");
        while (!Game->MsgIsGameInfoClickedPast()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
    }
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
