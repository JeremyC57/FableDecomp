// NScript::CQ_AmbushTradersScript::WatchForHeroDeath() -- every script frame, once the hero has been killed (by anything), set HeroDead
//   unless the thread is terminating
// Leaf: ?WatchForHeroDeath@CQ_AmbushTradersScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F032C0, 108 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForHeroDeath@CQ_AmbushTradersScript@NScript@@QAEXXZ (tier 1b: bound by landed callers);
//   engine/CQ_AmbushTradersScript.h declares it (opt-in FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN, 0x00F032C0).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CGameScriptInterface GetHero (slot 70) / NewScriptFrame (slot 7) through
//   Game +0x40; CScriptThing::MsgIsKilledBy (slot 18, const CCharString&); CCharString 0x0099EBF0 / ~ 0x0099EAE0. String 0x0122D70E "".
// Layout (engine/CQ_AmbushTradersScript.h): HeroDead +0x57.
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

void NScript::CQ_AmbushTradersScript::WatchForHeroDeath()
{
    while (!IsActiveThreadTerminating()) {
        if (Game->GetHero().MsgIsKilledBy("")) {
            if (IsActiveThreadTerminating())
                return;
            HeroDead = true;
        }
        Game->NewScriptFrame();
    }
}