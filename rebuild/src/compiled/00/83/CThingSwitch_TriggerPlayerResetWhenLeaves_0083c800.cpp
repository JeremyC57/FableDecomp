// CThingSwitch::TriggerPlayerResetWhenLeaves() -- trigger once per entry: when a living hero stands inside the switch's trigger square,
// count it and post an NEntityEvents::CEventTriggered on the switch's entity-events component; re-arm when no hero is inside.
// Leaf: ?TriggerPlayerResetWhenLeaves@CThingSwitch@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083C800, length 388 bytes (no frame pointer, no EH frame). Ego_r.pdb + FableWin.pdb
//   ?TriggerPlayerResetWhenLeaves@CThingSwitch@@IAEXXZ (protected).
// Port (agent BEH32, 2026-12-06): the row-local C2DVector / C2DBoxF / NEntityEvents / CTCEntityEvents / CPlayer / CPlayerManager / CThing /
//   CThingPhysical / CThingSwitch models replaced by the shared headers. Callees (Ego_r + FableWin spellings): CThingPhysical::PeekPos
//   0x006A4D00; CThing::PeekPlayerManager() const 0x004C79F0 and GetPlayerManager() 0x004C7A00 (protected); CPlayerManager::GetPlayer
//   const 0x00449910 / non-const 0x004498C0 (references); CInitBaseClass::IsValid 0x0099A330; CPlayer::GetPControlledCreature 0x00487DC0;
//   C2DBoxF::ContainsPoint inline (the out-of-line COMDAT copy is 0x00535CD0: C2DBoxF.h _CONTAINSPOINT_INLINE); CThing::GetTC expanded for
//   TCI_ENTITY_EVENTS 66 (CVectorMap LowerBound 0x0040F020); operator new 0x00BFEA1A; NEntityEvents::CEventTriggered ctor 0x0083CF20;
//   CTCEntityEvents::AddEvent 0x008113C0. Layout (CThingSwitch.h): TriggerRadius +0xD0, Triggered +0xDC, TimesTriggered +0xE4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGSWITCH_TRIGGERS
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CONTAINSPOINT_INLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingSwitch.h"
#include "engine/CInitBaseClass.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventTriggered.h"

void CThingSwitch::TriggerPlayerResetWhenLeaves()
{
    C2DBoxF area;
    area.TLX = PeekPos().X - TriggerRadius;
    area.TLY = PeekPos().Y - TriggerRadius;
    area.BRX = PeekPos().X + TriggerRadius;
    area.BRY = PeekPos().Y + TriggerRadius;
    bool in_area = false;
    for (long i = 0; i < 4; ++i) {
        if (PeekPlayerManager().GetPlayer(i).IsValid()) {
            CThingPlayerCreature* hero = GetPlayerManager().GetPlayer(i).GetPControlledCreature();
            if (hero && !hero->IsDead() && area.ContainsPoint(C2DVector(hero->PeekPos().X, hero->PeekPos().Y))) {
                in_area = true;
                if (!Triggered) {
                    ++TimesTriggered;
                    CTCEntityEvents* events;
                    if (GetTC(TCI_ENTITY_EVENTS, &events))
                        events->AddEvent(new NEntityEvents::CEventTriggered(*hero));
                    break;
                }
            }
        }
    }
    Triggered = in_area;
}
