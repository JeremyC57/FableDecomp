// NScript::CQ_PrisonRaceScript::WatchForHeroWinOrLose() -- wait for the prison race to end; if the hero won, record the win in the
//   master data, start the prison warden game and wait (one frame, then while the quest is active) before putting the hero back in the
//   cells; if the hero lost, stop the override music and put the hero back at once
// Leaf: ?WatchForHeroWinOrLose@CQ_PrisonRaceScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DDB2F0, 347 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForHeroWinOrLose@CQ_PrisonRaceScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CQ_PrisonRaceScript::PlaceHeroBackInCells 0x00DDB450 (landed);
//   CGameScriptInterface NewScriptFrame (slot 7), ActivateQuest (slot 276), IsQuestActive (slot 284), StopOverrideMusic (slot 697)
//   through Game +0x40; CCharString 0x0099EBF0 / ~ 0x0099EAE0. String 0x012DC968 "Q_PrisonWardenGame".
// Layout: engine/CQ_PrisonRaceScript.h: HeroWonRace +0x48, RaceEnded +0x4a; MasterScriptData +0x44 (CQ_SunnyvaleMasterData)
//   PrisonRaceWonByHero +0xec, WasPrisonRaceEverWonByHero +0xed.
// Shape: WAIT_UNTIL(RaceEnded); each arm opens with its own terminate test; one frame then WAIT_WHILE(IsQuestActive) (the bool kept in
//   bl across the string dtor, `setne`: written `while (!(!x))`, the T1B1 recipe).
// Model: engine/CQ_PrisonRaceScript.h, existing opt-in FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN (declares the member).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_PrisonRaceScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_PrisonRaceScript::WatchForHeroWinOrLose()
{
    while (!RaceEnded) {                                             // WAIT_UNTIL(RaceEnded)
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    if (HeroWonRace) {
        if (IsActiveThreadTerminating())
            return;
        MasterScriptData->PrisonRaceWonByHero = true;
        MasterScriptData->WasPrisonRaceEverWonByHero = true;
        Game->ActivateQuest("Q_PrisonWardenGame");
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        while (!(!Game->IsQuestActive("Q_PrisonWardenGame"))) {      // WAIT_WHILE(IsQuestActive("Q_PrisonWardenGame"))
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        PlaceHeroBackInCells();
    } else {
        if (IsActiveThreadTerminating())
            return;
        Game->StopOverrideMusic(false);
        PlaceHeroBackInCells();
    }
}