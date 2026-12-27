// CQ_WizardBattleScript::PhaseTwo() -- start the maze-phase monitor, set Maze on the hero, show his health bar and make him killable; then while Maze lives, have him taunt the hero (on a hit, when the hero strays far away, or at random in battle) through a fresh conversation whenever none is running, until the mission fails
// Leaf: ?PhaseTwo@CQ_WizardBattleScript@NScript@@QAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1C580, 1324 bytes (int3 padded to 1344).
// Callees: operator new 0x00BFEA1A, CSpawnedFuncBase 0x00CDD450 (spawn vtable 0x012E11CC, MonitorMazePhases 0x00E1CAE0),
//   AddSpawnedFunction 0x00CB7E50, CCharString 0x0099EBF0 / ~ 0x0099EAE0, IsActiveThreadTerminating 0x00CB7940,
//   rand 0x00BFEB16, IsDistanceBetweenThingsOver 0x00CBE3EA, ~CScriptThing 0x004AA840 (and inline), ~vector 0x008AC970,
//   ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 (and inline); CScriptThing slots 21, 41, 42, 75;
//   Game slots 7, 70, 264, 325, 364, 366, 368, 451, 517.
// Layout (retail = Ego_r.pdb - 0x14): MissionFailed +0x4c, MazeConversation +0x58, Maze +0x5c.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); the class is the one of engine/CQ_WizardBattleScript.h.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/EHeroAbility.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CQ_WizardBattleScript.h"
inline CScriptThing::CScriptThing() { }
extern "C" int __cdecl rand();
bool __fastcall IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE3EA
using NScript::CQ_WizardBattleScript;

void NScript::CQ_WizardBattleScript::PhaseTwo()
{
    AddSpawnedFunction(new CSpawnedFunc1<CQ_WizardBattleScript, CScriptThing&>("MonitorMazePhases", 0, this, &NScript::CQ_WizardBattleScript::MonitorMazePhases, Maze), CCharString(""));
    CScriptThing thing;
    CScriptGameResourceObjectScriptedThingBase object;
    Game->GiveThingBestEnemyTarget(Maze, Game->GetHero());
    Game->AddQuestInfoBarHealth(Maze, CRGBColour(255, 0, 0, 255), "HUD_QUEST_ICON_MAZE", 1.0f);
    Game->EntitySetAsKillable(Maze, true, true);
    Game->GetHealth(Maze);
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    std::vector<CScriptThing> things;
    while (Maze.IsAlive()) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        bool hit = Maze.MsgIsHitBy("SCRIPT_NAME_HERO") || (Maze.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Maze.MsgIsHitBySpecialAbilityFrom((EHeroAbility)14, "SCRIPT_NAME_HERO"));
        if (hit) {
            if (IsActiveThreadTerminating())
                return;
            if (rand() % 10 == 0 && !Game->IsConversationActive(MazeConversation)) {
                if (IsActiveThreadTerminating())
                    return;
                MazeConversation = Game->AddNewConversation(Maze, false, false);
                Game->AddLineToConversation(MazeConversation, "TEXT_QST_075_MAZE_TAKE_HIT", false, Maze, Game->GetHero());
            }
        }
        if (IsDistanceBetweenThingsOver(Game->GetHero(), Maze, 30.0f)) {
            if (IsActiveThreadTerminating())
                return;
            if (rand() % 200 == 0 && !Game->IsConversationActive(MazeConversation)) {
                if (IsActiveThreadTerminating())
                    return;
                MazeConversation = Game->AddNewConversation(Maze, false, false);
                Game->AddLineToConversation(MazeConversation, "TEXT_QST_075_MAZE_LOCATION_TAUNT", false, Maze, Game->GetHero());
            }
        } else {
            if (rand() % 100 == 0 && !Game->IsConversationActive(MazeConversation)) {
                if (IsActiveThreadTerminating())
                    return;
                MazeConversation = Game->AddNewConversation(Maze, false, false);
                Game->AddLineToConversation(MazeConversation, "TEXT_QST_075_MAZE_BATTLE_TAUNT", false, Maze, Game->GetHero());
            }
        }
        if (MissionFailed) {
            if (IsActiveThreadTerminating())
                return;
            return;
        }
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (MissionFailed)
        return;
}
