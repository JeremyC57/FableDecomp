// Leaf: ?WatchForTraderDead@CQR_EscortTraderScript@NScript@@QAEXVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// Inferred: FableWin +0xcf exits the loop on a kill, +0x120 checks termination, and +0x148 removes the health bar after the loop.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/NScript_CQR_EscortTraderScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRetVoid.h"

inline bool CScriptThing::MsgIsKilledBy(const CCharString& attacker) const
{
    if (PImp.IsNull())
        return false;
    return PImp->MsgIsKilledBy(attacker);
}

void NScript::CQR_EscortTraderScript::WatchForTraderDead(CScriptThing trader)
{
    TRetVoid _Fail_Val;
    if (false) {} else for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        if (trader.MsgIsKilledBy("")) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            break;
        } else if (!trader.IsAlive()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            return;
        }
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    Game->RemoveQuestInfoElement(TraderHealthBarID);
    TraderKilled = true;
}
