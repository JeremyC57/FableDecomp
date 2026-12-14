// Leaf: ?EndMission@CQR_EscortTraderScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CQR_EscortTraderScript.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"

void NScript::CQR_EscortTraderScript::EndMission()
{
    Game->MiniMapAllowRouteBetweenRegions("GreatwoodEntrance", "OrchardFarm", true);
    Game->RemoveQuestCardFromHero(Game->GetActiveQuestName());
    if (!MissionFailed) {
        if (IsActiveThreadTerminating())
            return;
        Game->GiveHeroRenownPoints(pGlobalScriptDef->EscortTraderRenown);
        MissionSucceeded = true;
        Game->SetQuestAsCompleted(Game->GetActiveQuestName(), false, false, false);
    } else {
        if (IsActiveThreadTerminating())
            return;
        Game->SetQuestAsFailed(Game->GetActiveQuestName(), false, L"", false);
    }
}
