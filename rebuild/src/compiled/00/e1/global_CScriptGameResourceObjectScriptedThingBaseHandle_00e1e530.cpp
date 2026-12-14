// 00e1e530 Row00e1e530::CQR_EscortTraderScript::WatchForTermination (catalog method; EndMission 00e1e670 bsim CQR_EscortTraderScript; flags +48/+49/+4b = PDB MissionSucceeded/MissionFailed/TraderAtDestination +5c/+5d/+5f)
// Naming wave 30 (family cst): the invented Row00e1e530::Handle {virtual ~Handle; Thing* object; Control* control} (??1Handle@Row00e1e530@@UAE@XZ) is
//   engine/CScriptThing.h's retail class {vptr; CCountedPointer<CScriptThing> PImp} (virtual ~CScriptThing 0x004AA840, Ego_r.pdb /
//   FableWin.pdb ??1CScriptThing@@UAE@XZ); Thing was the pointee CScriptThing (slot 75 IsAlive), Control the CCPPointerInfo
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Layout:004aa840 handle virtual table+0x00, object+0x04, control+0x08;
//   control refs+0x00, release callback+0x04, callback receiver+0x08.
//   004aa85a loads receiver into ECX and004aa85d calls without stack arguments;
//   single-argument fastcall models that callback ABI directly.
//   ABI: 00e1e631 stages0 for DeactivateQuestLater+0x464; GetActiveQuestName+0xa3c takes only hidden result.
//   Cross-row00e15500 objective path usesQuest without0; DeactivateQuestLater path stages0.
//   Layout: script CGameScriptInterface+40 and quest flags48,49,4b from retail; no matching generated header.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e1e530 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?WatchForTermination@CQR_EscortTraderScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CQR_EscortTraderScript.h"
inline bool CScriptThing::IsAlive() const
{
    return !PImp.IsNull() && PImp->IsAlive();
}

void NScript::CQR_EscortTraderScript::WatchForTermination()
{
    while (!MissionFailed && !MissionSucceeded) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    EndMission();
    Game->DisplayQuestInfo(false);
    CScriptThing trader = Game->GetThingWithScriptName("TraderToEscort");
    CCharString region;
    while (!TraderAtDestination && trader.IsAlive() && !Game->MsgOnRegionLoaded(region)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}
