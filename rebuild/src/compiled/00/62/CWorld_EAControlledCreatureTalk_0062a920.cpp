// CWorld::EAControlledCreatureTalk(const CGameEvent* event) -- if the event's player controls a live creature, sets it an action that talks
// to the thing it currently targets
// Leaf: ?EAControlledCreatureTalk@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062A920, 153 bytes, `ret 4`. Speed TU (the CWorld EA handlers); the form of the landed sibling
//   CWorld::EASpiritAttack 0x00629A50.
// Name: Ego_r.pdb / FableWin.pdb ?EAControlledCreatureTalk@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h EVENTACTIONS).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::GetPControlledCreature 0x00487DC0, the inline IsDead (+0x91 bit 0), the inline
//   CThing::GetTC(TCI_TARGETING, &tc) (FABLE_RETAIL_CTHING_GETTC_EXPANDED: UsingComponents bit 8 `test ah,1`, the key local, the out-of-line
//   CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020, the end-or-greater choice; tc stays 0 when absent, as retail's `xor ecx,ecx`),
//   CTCTargetingBase slot 33 GetPTargetedThing (+0x84), ??0CCreatureAction_Talk@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z 0x0062E020
//   (Ego_r + FableWin; engine/CCreatureAction_Talk.h, new in BEH5's landing 1d6ab4d391), CThingCreatureBase::SetCurrentAction 0x006644F0, then
//   the temporary's implicit destructor inline: ~CIntelligentPointer 0x00A01C10 on PTalkToThing +0xA8 and ~CCreatureActionBase 0x00693EF0
//   (sizeof 0xB0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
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
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_Talk.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAControlledCreatureTalk(const CGameEvent* event)
{
    CThingPlayerCreature* creature = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (creature && !creature->IsDead()) {
        CTCTargetingBase* targeting = 0;
        creature->GetTC(TCI_TARGETING, &targeting);
        creature->SetCurrentAction(CCreatureAction_Talk(*creature, *targeting->GetPTargetedThing()));
    }
}