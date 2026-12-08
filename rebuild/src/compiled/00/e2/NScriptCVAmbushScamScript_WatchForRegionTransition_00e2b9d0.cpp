// NScript::CV_AmbushScamScript::WatchForRegionTransition() -- wait (one script frame at a time) for a region-loaded message; then, unless the
//   thread is terminating, set LeftRegion when the loaded region is not Witchwood2
// Leaf: ?WatchForRegionTransition@CV_AmbushScamScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E2B9D0, 124 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForRegionTransition@CV_AmbushScamScript@NScript@@QAEXXZ (tier 1b: bound by landed callers);
//   engine/CV_AmbushScamScript.h already declares it.
// Callees: CCharString() 0x0099E4B0 / ~ 0x0099EAE0 / operator!=(const char*) 0x0099E960; CGameScriptInterface MsgOnRegionLoaded (slot 22) /
//   NewScriptFrame (slot 7) through Game +0x40; CScriptBase::IsActiveThreadTerminating 0x00CB7940. String 0x012DCEF8 "Witchwood2".
// Layout (engine/CV_AmbushScamScript.h): LeftRegion +0x4b.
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
#include "engine/CV_AmbushScamScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CV_AmbushScamScript::WatchForRegionTransition()
{
    CCharString region;
    while (!Game->MsgOnRegionLoaded(region)) {   // WAIT_UNTIL(region loaded)
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    if (region != "Witchwood2") {
        if (IsActiveThreadTerminating())
            return;
        LeftRegion = true;
    }
}