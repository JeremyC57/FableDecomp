// CWorld::EACreatureUseObject(const CGameEvent*) -- game-event action: unless the player views the hero, read the creature and object UIDs
// from the event, look both up; a carried object fires its carried-action-use component, an object whose action-use component accepts
// the use fires it, else a creature that is not busy is given a use-object action.
// Leaf: ?EACreatureUseObject@CWorld@@QAEXPBVCGameEvent@@@Z
// Flags: /GS
// Retail: Fable.exe @ 0x0062B5B0, 522 bytes (/GS cookie 0x0139C8A8). Identity: Ego_r.pdb + FableWin.pdb ?EACreatureUseObject@CWorld@@QAEXPBVCGameEvent@@@Z
//   (reloc_bindings witness: the CWorld event-action table 0x0121B9B0).
// Callees: ?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z 0x0049D850, ?HasMode@CPlayer@@QBE_NW4EPlayerMode@@@Z 0x00634160,
//   ?GetDataPackage@CGameEvent@@QBEXPAVCGameEventDataPackage@@@Z 0x009F17A0, ?GetData@CGameEventDataPackage@@QAEXJPAX@Z 0x009F18F0 (the
//   inline GetUHUGE twice), CWorld vftable slot 3 GetThingManager, ?GetPThingWithUID@CThingManager@@QAEPAVCThing@@_K@Z 0x0051ED80,
//   CInterfaceMap::LowerBound 0x004365B0 (const) / 0x0040F020, CTCActionUseBase vftable slot 28 OnActionUse(CThing&) / slot 31
//   IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess, ?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ 0x006622A0,
//   ??0CCreatureAction_UseObject@@QAE@AAVCThingCreatureBase@@AAVCThing@@_N@Z 0x0069F230,
//   ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z 0x006644F0, ??1CCreatureAction_UseObject@@UAE@XZ 0x006290E0
//   (compiler-generated in Ego_r + FableWin: R1, the IMPLICIT_DTOR opt-in), __security_check_cookie 0x00BFE9F9.
// Shape: the carried case reads TCI_CARRIED_ON_ACTION_USE (14) through FableWin's
//   ??$GetTC@VCTCCarriedActionUseBase@@@CThing@@QAE_NW4ETCInterfaceType@@PAPAVCTCCarriedActionUseBase@@@Z and calls the component without
//   testing GetTC's result (retail 0x0062B6F6 calls through the unset local, which shares the key slot); the creature test is the
//   ThingTypeFlags bit 3 (+0x6C, `test byte [ebp+6Ch],8`; precedent 0x008C92C0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_GETUHUGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_GETUHUGE_INLINE_PASS29
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTCCARRYABLE_ISCARRIED
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOT29
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_USEOBJECT
#define FABLE_RETAIL_CCREATUREACTION_USEOBJECT_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingManager.h"
#include "engine/CPlayer.h"
#include "engine/CTCBase.h"
#include "engine/CTCCarryable.h"
#include "engine/CTCActionUseBase.h"
#include "engine/CTCCarriedActionUseBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCreatureAction_UseObject.h"
#include "engine/CGameEvent.h"
#include "engine/CGameEventDataPackage.h"
#include "engine/CWorld.h"

void CWorld::EACreatureUseObject(const CGameEvent* event)
{
    {
        CPlayer* player = GetPlayer(event->GetPlayerNumber());
        if (player->HasMode(PLAYER_MODE_VIEW_HERO))
            return;
    }
    CGameEventDataPackage event_data;
    event->GetDataPackage(&event_data);
    unsigned __int64 creature_uid = event_data.GetUHUGE();
    unsigned __int64 object_uid = event_data.GetUHUGE();
    CThing* pcreature = GetThingManager().GetPThingWithUID(creature_uid);
    CThing* pobject = GetThingManager().GetPThingWithUID(object_uid);
    if (!pcreature || !pobject)
        return;
    const CTCCarryable* ptc_carryable;
    if (pobject->PeekTC(&ptc_carryable) && ptc_carryable->IsCarried()) {
        CTCCarriedActionUseBase* ptc_carried_action_use;
        pobject->GetTC(TCI_CARRIED_ON_ACTION_USE, &ptc_carried_action_use);
        ptc_carried_action_use->OnActionUse(*pcreature);
        return;
    }
    CTCActionUseBase* ptc_action_use;
    if (pobject->GetTC(&ptc_action_use) && ptc_action_use->IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess()) {
        ptc_action_use->OnActionUse(*pcreature);
        return;
    }
    if (pcreature->GetTypeFlags() & 8) {
        CThingCreatureBase* pcreature_base = static_cast<CThingCreatureBase*>(pcreature);
        if (!pcreature_base->IsPerformingAnyAction())
            pcreature_base->SetCurrentAction(CCreatureAction_UseObject(*pcreature_base, *pobject, true));
    }
}