// NScript::CQ_HangingTreeGoodScript::MonitorHeroProximity() -- every script frame: while the hanging is in state 2, if the hero strays
//   more than 15 units from the prisoner, switch to state 4, have the leader shout TEXT_QST_030_GUARD_GET_BACK_HERE at him in a new
//   conversation, wait until he is back within 15 units (or the regions are switching) and return to state 2
// Leaf: ?MonitorHeroProximity@CQ_HangingTreeGoodScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D74D30, 326 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?MonitorHeroProximity@CQ_HangingTreeGoodScript@NScript@@QAEXXZ (tier 1b: bound by landed callers);
//   engine/CQ_HangingTreeGoodScript.h already declares it.
// Callees: IsDistanceBetweenThingsOver 0x00CBE3EA / IsDistanceBetweenThingsUnder 0x00CBE2FF (fastcall, engine/fable_script_distance.h);
//   CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("TEXT_QST_030_GUARD_GET_BACK_HERE" 0x012D2A94);
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940; CGameScriptInterface NewScriptFrame (slot 7), GetHero (slot 70),
//   AddNewConversation (slot 364), AddPersonToConversation (slot 365), AddLineToConversation (slot 366) through Game +0x40.
// Layout (engine/CQ_HangingTreeGoodScript.h): SwitchingRegions +0x4c, HTG_State +0x5c (Ego_r.pdb long), Leader +0x68, Prisoner +0x74.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/fable_script_distance.h"
#include "engine/CQ_HangingTreeGoodScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_HangingTreeGoodScript::MonitorHeroProximity()
{
    while (!IsActiveThreadTerminating()) {
        if (HTG_State == 2 && IsDistanceBetweenThingsOver(Game->GetHero(), Prisoner, 15.0f)) {
            if (IsActiveThreadTerminating())
                return;
            HTG_State = 4;
            long conversation = Game->AddNewConversation(Leader, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            Game->AddLineToConversation(conversation, "TEXT_QST_030_GUARD_GET_BACK_HERE", false, Leader, Game->GetHero());
            while (!(IsDistanceBetweenThingsUnder(Game->GetHero(), Prisoner, 15.0f) || SwitchingRegions)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            HTG_State = 2;
        }
        Game->NewScriptFrame();
    }
}