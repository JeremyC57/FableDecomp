// NScript::CV_FishingCompetitionScript::EndCompetition() -- wait (one script frame at a time) until the Fisherman region has unloaded; then, unless the thread is terminating, deactivate the active quest
// Leaf: ?EndCompetition@CV_FishingCompetitionScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E7F140, 176 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?EndCompetition@CV_FishingCompetitionScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CGameScriptInterface IsRegionLoaded (slot 12) / NewScriptFrame (slot 7) / DeactivateQuestLater (slot 281) / GetActiveQuestName (slot 655) through Game +0x40;
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940; CCharString 0x0099EBF0 / ~ 0x0099EAE0. String "Fisherman".
// Shape: WAIT_UNTIL(!IsRegionLoaded("Fisherman")) spelled as the macro expands it, `!(!...)` (the plain spelling
//   loses retail's test / setne normalisation), then the trailing terminate test.
// Model: engine/NScript_CV_FishingCompetitionScript.h, add-only opt-in FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_ENDCOMPETITION (declaration).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_ENDCOMPETITION
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
#include "engine/NScript_CV_FishingCompetitionScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CV_FishingCompetitionScript::EndCompetition()
{
    while (!(!Game->IsRegionLoaded("Fisherman"))) {   // WAIT_UNTIL(!IsRegionLoaded("Fisherman"))
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}