// NScript::CV_SingingStonesScript::WatchForSpokenToDemonDoors() -- wait (one script frame at a time) until the trophy dealer has told the
//   hero about the demon doors, then, unless the thread is terminating, activate the "V_SingingStones_Activate" quest
// Leaf: ?WatchForSpokenToDemonDoors@CV_SingingStonesScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED13B0, 100 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForSpokenToDemonDoors@CV_SingingStonesScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CGameScriptInterface NewScriptFrame (slot 7) / ActivateQuest (slot 276)
//   through Game +0x40; CCharString 0x0099EBF0 / ~ 0x0099EAE0. String 0x012F2C00 "V_SingingStones_Activate".
// Layout: MasterScriptData +0x44 (CQ_SunnyvaleMasterData), TrophyDealerHeroSpokenToDemonDoors +0x7c (engine/CQ_SunnyvaleMasterData.h).
// Shape: the script WAIT_UNTIL macro (rotated loop, trailing terminate test), then ActivateQuest with the literal converted implicitly
//   (an explicit CCharString(...) temporary loads Game and its vtable before the string ctor; the implicit conversion matches retail).
// Model: engine/CV_SingingStonesScript.h, add-only opt-in FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_WATCHFORSPOKENTODEMONDOORS (declaration).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_WATCHFORSPOKENTODEMONDOORS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_SingingStonesScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CV_SingingStonesScript::WatchForSpokenToDemonDoors()
{
    while (!MasterScriptData->TrophyDealerHeroSpokenToDemonDoors) {   // WAIT_UNTIL(spoken to demon doors)
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->ActivateQuest("V_SingingStones_Activate");
}