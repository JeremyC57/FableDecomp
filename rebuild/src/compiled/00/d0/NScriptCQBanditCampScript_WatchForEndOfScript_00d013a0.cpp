// NScript::CQ_BanditCampScript::WatchForEndOfScript() -- activate the boss-battle quest unless the BanditCampBoss region is already
//   loaded, then wait (one script frame at a time) until Q_BanditCampBossBattle is no longer active and set MissionSucceeded
// Leaf: ?WatchForEndOfScript@CQ_BanditCampScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D013A0, 272 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForEndOfScript@CQ_BanditCampScript@NScript@@QAEXXZ (tier 1b: bound by landed callers);
//   engine/CQ_BanditCampScript.h already declares it.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("BanditCampBoss" 0x012C8388, "Q_BanditCampBossBattle"
//   0x012C85EC); CScriptBase::IsActiveThreadTerminating 0x00CB7940; CGameScriptInterface NewScriptFrame (slot 7), IsRegionLoaded
//   (slot 12), ActivateQuest (slot 276), IsQuestActive (slot 284) through Game +0x40.
// Layout (engine/CQ_BanditCampScript.h): MissionSucceeded +0x4b.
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
#include "engine/CQ_BanditCampScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_BanditCampScript::WatchForEndOfScript()
{
    if (!Game->IsRegionLoaded("BanditCampBoss")) {
        if (IsActiveThreadTerminating())
            return;
        Game->ActivateQuest("Q_BanditCampBossBattle");
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    while (!(!Game->IsQuestActive("Q_BanditCampBossBattle"))) {   // WAIT_UNTIL(!IsQuestActive("Q_BanditCampBossBattle"))
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    MissionSucceeded = true;
}