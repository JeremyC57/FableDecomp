// CThingSwitch::SwitchTriggerPlayerOnlyMultipleTimesInArea() -- for each of the four players whose player object is initialised, if its living hero stands inside the switch's trigger square, count the trigger and queue a CEventTriggered for the hero on the switch's entity-events component (0x42)
// Leaf: ?SwitchTriggerPlayerOnlyMultipleTimesInArea@CThingSwitch@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083C690, length 361 bytes (plain `ret`).
// Callees: CThing::PeekPos() const @ 0x006A4D00 (this TU's out-of-line copy; declared on CThingPhysical so it does
//   not share a symbol with the 0x004C73D0 copy), the const/non-const player-manager accessors @ 0x004C79F0 / 0x004C7A00
//   (byte twins, `[[0x013B8A1C]+0x30]`), CPlayerManager::GetPlayer(long) const @ 0x00449910 and non-const @ 0x004498C0
//   (byte twins), CInitBaseClass::IsValid() const @ 0x0099A330, CPlayer::GetPControlledCreature @ 0x00487DC0,
//   CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020, operator new @ 0x00BFEA1A,
//   NEntityEvents::CEventTriggered(CThing&) @ 0x0083CF20, CTCEntityEvents::AddEvent @ 0x008113C0.
// Layout (retail, as the landed CThingSwitch rows 0x0083BE90 / 0x0083C230): interface bitset +0x20, interface map
//   +0x44, Dead bit +0x91, TriggerRadius +0xd0, TimesTriggered +0xe4 (Ego_r.pdb +0xfc, CThingPhysical 0x18 lower).
// Shape: the trigger square is a C2DBoxF filled member by member (one PeekPos() call per component); the hero's
//   point is a C2DVector built from two PeekPos() calls (Y first: arguments are evaluated right to left) and tested
//   with the half-open ContainsPoint inlined. The const query chain is reached through a `const CThing*`.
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
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingSwitch.h"
#include "engine/CInitBaseClass.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventTriggered.h"

void CThingSwitch::SwitchTriggerPlayerOnlyMultipleTimesInArea()
{
    C2DBoxF area;
    area.TLX = PeekPos().X - TriggerRadius;
    area.TLY = PeekPos().Y - TriggerRadius;
    area.BRX = PeekPos().X + TriggerRadius;
    area.BRY = PeekPos().Y + TriggerRadius;
    for (long i = 0; i < 4; ++i) {
        if (PeekPlayerManager().GetPlayer(i).IsValid()) {
            CThingPlayerCreature* hero = GetPlayerManager().GetPlayer(i).GetPControlledCreature();
            if (hero && !hero->IsDead() && area.ContainsPoint(C2DVector(hero->PeekPos().X, hero->PeekPos().Y))) {
                ++TimesTriggered;
                CTCEntityEvents* events;
                if (GetTC(TCI_ENTITY_EVENTS, &events))
                    events->AddEvent(new NEntityEvents::CEventTriggered(*hero));
            }
        }
    }
}
