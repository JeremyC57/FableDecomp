// CWorld::EAExpressionFollow(const CGameEvent* event) -- game-event action: the event player's live controlled creature starts a
//   CCreatureAction_ActivateQuest on the "Expression_Follow" script (no object, resources not loaded)
// Leaf: ?EAExpressionFollow@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00629930, 136 bytes, thiscall `ret 4`: GetPlayer 0x0049D850 on the event's player byte,
//   GetPControlledCreature 0x00487DC0, the null and dead (+0x91 bit 0) tests, CCharString("Expression_Follow" 0x01259170) 0x0099EBF0,
//   CCreatureAction_ActivateQuest(CThingCreatureBase&, CThing*, const CCharString&, bool) 0x00843F50, SetCurrentAction 0x006644F0, then the
//   action's implicit destructor in place (~CBaseIntelligentPointer 0x00A01C10 on PObjectToUse +0xAD, ~CCharString 0x0099EAE0 on
//   ScriptName, ~CCreatureActionBase 0x00693EF0) and the name's ~CCharString.
// Identity: Ego_r.pdb + FableWin.pdb ?EAExpressionFollow@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h _EVENTDISPATCH); the event-action
//   table initialiser 0x0121B9B0 binds it. The twin of the landed EAExpressionWait 0x006299C0 (same body, "Expression_Wait").
// Model: engine/CWorld.h, engine/CPlayer.h, engine/CThingCreatureBase.h (SetCurrentAction, IsDead), engine/CCreatureActionBase.h,
//   engine/CCreatureAction_ActivateQuest.h (FABLE_RETAIL_CCREATUREACTION_ACTIVATEQUEST: ScriptName +0xA8, LoadResources +0xAC,
//   PObjectToUse +0xAD, implicit destructor).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEQUEST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ActivateQuest.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAExpressionFollow(const CGameEvent* event)
{
    CThingPlayerCreature* creature = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (creature && !creature->IsDead()) {
        CCharString script_name("Expression_Follow");
        creature->SetCurrentAction(CCreatureAction_ActivateQuest(*creature, 0, script_name, false));
    }
}