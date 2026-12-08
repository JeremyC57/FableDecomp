// NScript::CV_RockTrollFirstEncounterScript::WatchForRegionExit() -- wait (one script frame at a time) until Witchwood1 has unloaded; then, unless the thread is terminating, re-enable that region's creature generators
// Leaf: ?WatchForRegionExit@CV_RockTrollFirstEncounterScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EC4130, 176 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForRegionExit@CV_RockTrollFirstEncounterScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CGameScriptInterface IsRegionLoaded (slot 12) / NewScriptFrame (slot 7) / SetCreatureGeneratorsEnabled (slot 558) through Game +0x40;
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940; CCharString 0x0099EBF0 / ~ 0x0099EAE0. String "Witchwood1".
// Shape: WAIT_UNTIL(!IsRegionLoaded("Witchwood1")) spelled as the macro expands it, `!(!...)` (the plain spelling
//   loses retail's test / setne normalisation), then the trailing terminate test.
// Model: engine/CV_RockTrollFirstEncounterScript.h already declares it.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
#include "engine/CV_RockTrollFirstEncounterScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CV_RockTrollFirstEncounterScript::WatchForRegionExit()
{
    while (!(!Game->IsRegionLoaded("Witchwood1"))) {   // WAIT_UNTIL(!IsRegionLoaded("Witchwood1"))
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetCreatureGeneratorsEnabled("Witchwood1", true);
}