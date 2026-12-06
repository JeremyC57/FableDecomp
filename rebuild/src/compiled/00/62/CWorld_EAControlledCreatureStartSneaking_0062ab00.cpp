// CWorld::EAControlledCreatureStartSneaking(const CGameEvent* event) -- if the event's player controls a live creature with a stealth
//   component that is able to sneak and is not sneaking yet, sets it the start-sneaking action
// Leaf: ?EAControlledCreatureStartSneaking@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062AB00, 149 bytes, `ret 4`. Speed TU (the CWorld EA handlers); the form of the landed
//   sibling CWorld::EAControlledCreatureLearnExpression 0x0062A9C0.
// Flags: (none)
// Name: Ego_r.pdb / FableWin.pdb ?EAControlledCreatureStartSneaking@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h EVENTACTIONS); bound by the
//   CWorld event-action table 0x0121B9B0.
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::GetPControlledCreature 0x00487DC0, IS_THING_ALIVE (+0x91 bit 0), the inline
//   CThing::PeekTC<const CTCStealth> (UsingComponents bit 54 = `test dword ptr [edi+24h],400000h`, key 0x36, the out-of-line const
//   CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x004365B0, the end-or-greater choice), CTCStealth::IsAbleToSneak 0x00746EB0,
//   the inline CTCStealth::IsSneaking (+0x0F, FABLE_RETAIL_CTCSTEALTH_SNEAKTOGGLE),
//   ??0CCreatureAction_StartSneaking@@QAE@AAVCThingCreatureBase@@@Z 0x0062D740, CThingCreatureBase::SetCurrentAction 0x006644F0, then the
//   temporary's implicit destructor: ~CCreatureActionBase 0x00693EF0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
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
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_CTCSTEALTH_SNEAKTOGGLE
#define FABLE_RETAIL_CCREATUREACTION_STARTSNEAKING_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_STARTSNEAKING_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCStealth.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_StartSneaking.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAControlledCreatureStartSneaking(const CGameEvent* event)
{
    CThingPlayerCreature* creature = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (IS_THING_ALIVE(creature)) {
        const CTCStealth* stealth;
        if (creature->PeekTC(&stealth) && stealth->IsAbleToSneak() && !stealth->IsSneaking())
            creature->SetCurrentAction(CCreatureAction_StartSneaking(*creature));
    }
}