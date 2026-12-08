// NScript::CQ_AmbushTradersScript::IntroPart2Checker() -- wait until the convoy's first cut-scene trigger is flagged, then activate
//   the ambush's second phase
// Leaf: ?IntroPart2Checker@CQ_AmbushTradersScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F0BA50, 187 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?IntroPart2Checker@CQ_AmbushTradersScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0;
//   std::map<CCharString,bool>::operator[] 0x008ADF10; CScriptBase::IsActiveThreadTerminating 0x00CB7940;
//   CGameScriptInterface NewScriptFrame (slot 7), ActivateQuest (slot 276) through Game +0x40.
// Layout (engine/CQ_AmbushTradersScript.h): CSFlagMap +0x1b8.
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

void NScript::CQ_AmbushTradersScript::IntroPart2Checker()
{
    while (!(CSFlagMap["ConvoyTrigger1"] == true)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->ActivateQuest("Q_AmbushTraders_ActivatePhase2");
}