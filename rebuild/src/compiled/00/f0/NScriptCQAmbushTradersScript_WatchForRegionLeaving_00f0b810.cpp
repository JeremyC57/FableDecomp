// NScript::CQ_AmbushTradersScript::WatchForRegionLeaving() -- every script frame until the quest has succeeded: flag RegionInvalid when the
//   hero leaves the ambush's regions, and clear it again when he returns
// Leaf: ?WatchForRegionLeaving@CQ_AmbushTradersScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F0B810, 128 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForRegionLeaving@CQ_AmbushTradersScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CQ_AmbushTradersScript::CheckForValidRegion 0x00F0B890 (landed);
//   CGameScriptInterface NewScriptFrame (slot 7) through Game +0x40.
// Layout (engine/CQ_AmbushTradersScript.h): QuestSucceeded +0x4a, RegionInvalid +0x4c.
// Inferred: dead conditional temporary (the 0x00DA0230 DoMission form) -- retail zeroes a conditional-temporary flag at entry
//   (`push ecx` + the dead store to [esp+4], 0x00F0B814) but never tests it: code the optimiser removed. A constant-false statement with a
//   conditional CCharString temporary reproduces it exactly; the removed statement itself is unknown (Fidelity: scaffolding, not retail text).
// Model: engine/CQ_AmbushTradersScript.h, add-only opt-in FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_T1B_MEMBERS (declarations).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_T1B_MEMBERS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_AmbushTradersScript::WatchForRegionLeaving()
{
    if (false)
        Game->IsRegionLoaded(QuestSucceeded ? CCharString("") : CCharString(""));
    while (!IsActiveThreadTerminating()) {
        if (!QuestSucceeded) {
            if (IsActiveThreadTerminating())
                return;
            if (!CheckForValidRegion() && !RegionInvalid) {
                if (IsActiveThreadTerminating())
                    return;
                RegionInvalid = true;
            } else if (CheckForValidRegion() && RegionInvalid) {
                if (IsActiveThreadTerminating())
                    return;
                RegionInvalid = false;
            }
        }
        Game->NewScriptFrame();
    }
}