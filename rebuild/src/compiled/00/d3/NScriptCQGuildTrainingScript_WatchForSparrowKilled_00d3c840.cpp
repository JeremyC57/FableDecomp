// NScript::CQ_GuildTrainingScript::WatchForSparrowKilled() -- wait (one script frame at a time) until the bird-killed message is due, show
//   the "hero killed the bird" game info, then wait until the player clicks past it
// Leaf: ?WatchForSparrowKilled@CQ_GuildTrainingScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D3C840, 156 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForSparrowKilled@CQ_GuildTrainingScript@NScript@@QAEXXZ (tier 1b: bound by landed callers);
//   engine/CQ_GuildTrainingScript.h declares it (opt-in FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN, 0x00D3C840).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CGameScriptInterface NewScriptFrame (slot 7) / DisplayGameInfo (slot 115) /
//   MsgIsGameInfoClickedPast (slot 40) through Game +0x40; CCharString 0x0099EBF0 / ~ 0x0099EAE0. String 0x012CD77C "TEXT_QST_028_HERO_KILL_BIRD".
// Layout (engine/CQ_GuildTrainingScript.h; Ego_r.pdb +0x79 - 0x14): DisplayBirdKilledMessage +0x65.
// Shape: WAIT_UNTIL(DisplayBirdKilledMessage), DisplayGameInfo, WAIT_UNTIL(MsgIsGameInfoClickedPast()); each macro's trailing terminate test
//   (the last one's result unused: the function ends there).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
#include "engine/CQ_GuildTrainingScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_GuildTrainingScript::WatchForSparrowKilled()
{
    while (!DisplayBirdKilledMessage) {   // WAIT_UNTIL(DisplayBirdKilledMessage)
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->DisplayGameInfo("TEXT_QST_028_HERO_KILL_BIRD");
    while (!Game->MsgIsGameInfoClickedPast()) {   // WAIT_UNTIL(clicked past)
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
}