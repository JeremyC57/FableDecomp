// NScript::CQ_AmbushTradersScript::WatchForAllTradersDead() -- wait until DesertedFarm is loaded, then every script frame flag
//   AllTradersDead while no trader is left alive
// Leaf: ?WatchForAllTradersDead@CQ_AmbushTradersScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F03330, 192 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForAllTradersDead@CQ_AmbushTradersScript@NScript@@QAEXXZ (tier 1b: bound by landed callers);
//   declared by the shared opt-in FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("DesertedFarm" 0x012C7778);
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940; CGameScriptInterface NewScriptFrame (slot 7), IsRegionLoaded (slot 12)
//   through Game +0x40.
// Layout (engine/CQ_AmbushTradersScript.h): AllTradersDead +0x53, TraderAliveCount +0x6c.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_AmbushTradersScript::WatchForAllTradersDead()
{
    while (!Game->IsRegionLoaded("DesertedFarm")) {   // WAIT_UNTIL(IsRegionLoaded("DesertedFarm"))
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!IsActiveThreadTerminating()) {
        if (TraderAliveCount == 0) {
            if (IsActiveThreadTerminating())
                return;
            AllTradersDead = true;
        }
        Game->NewScriptFrame();
    }
}