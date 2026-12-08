// NScript::CV_TempleOfLightScript::WatchForLeaving() -- every script frame: wait for a region-loaded message and, when the loaded region is not
//   DarkwoodChapel, run the (empty in retail) leaving branch's terminate test
// Leaf: ?WatchForLeaving@CV_TempleOfLightScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EDC5A0, 156 bytes.
// Identity: FableWin.pdb ?WatchForLeaving@CV_TempleOfLightScript@NScript@@QAEXXZ (one PDB, used as proven; tier 1b: bound by landed callers);
//   engine/CV_TempleOfLightScript.h already declares it.
// Callees: CCharString() 0x0099E4B0 / ~ 0x0099EAE0 / operator!=(const char*) 0x0099E960; CGameScriptInterface MsgOnRegionLoaded (slot 22) /
//   NewScriptFrame (slot 7) through Game +0x40; CScriptBase::IsActiveThreadTerminating 0x00CB7940. String 0x012DF1D0 "DarkwoodChapel"
//   (0x00E6A940 CV_ChapelOfEvilScript and 0x00EDC5A0 CV_TempleOfLightScript have the same bytes, the same literal included).
// Shape: an endless loop of WAIT_UNTIL(MsgOnRegionLoaded(region)), then a region test whose body is only its terminate test (nothing else
//   survives in retail), then a script frame.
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
#include "engine/CV_TempleOfLightScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CV_TempleOfLightScript::WatchForLeaving()
{
    CCharString region;
    while (!IsActiveThreadTerminating()) {
        while (!Game->MsgOnRegionLoaded(region)) {   // WAIT_UNTIL(region loaded)
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        if (region != "DarkwoodChapel") {
            if (IsActiveThreadTerminating())
                return;
        }
        Game->NewScriptFrame();
    }
}