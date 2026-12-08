// NScript::CQ_TentacleKrakenBossFightScript::WatchForTermination() -- wait (one script frame at a time) until the mission has failed or
//   succeeded; then, unless the thread is terminating, deactivate the active quest
// Leaf: ?WatchForTermination@CQ_TentacleKrakenBossFightScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DF4490, 120 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForTermination@CQ_TentacleKrakenBossFightScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CGameScriptInterface NewScriptFrame (slot 7) / GetActiveQuestName (slot 655) /
//   DeactivateQuestLater (slot 281) through Game +0x40; ~CCharString 0x0099EAE0.
// Layout (engine/CQ_TentacleKrakenBossFightScript.h): MissionSucceeded +0x48, MissionFailed +0x49.
// Shape: the WatchForTermination form of 0x00D04260 (WAIT_UNTIL(failed || succeeded), then the outcome branch, then DeactivateQuestLater) with
//   both outcome branches empty but their terminate test: retail keeps the dead MissionFailed load (0x00DF44CC) and one shared test.
// Model: engine/CQ_TentacleKrakenBossFightScript.h, add-only opt-in FABLE_RETAIL_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_WATCHFORTERMINATION (declaration).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_WATCHFORTERMINATION
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_TentacleKrakenBossFightScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_TentacleKrakenBossFightScript::WatchForTermination()
{
    while (!(MissionFailed || MissionSucceeded)) {   // WAIT_UNTIL(failed || succeeded)
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    if (MissionFailed) {
        if (IsActiveThreadTerminating())
            return;
    } else {
        if (IsActiveThreadTerminating())
            return;
    }
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}