// CWorld::EAPutAway(const CGameEvent* event) -- game-event action: the event player's live, idle controlled creature puts away what it
//   carries in its primary slot (CTCCarrying::RemoveThingFromPrimarySlot(false))
// Leaf: ?EAPutAway@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062A760, 134 bytes, thiscall `ret 4`: GetPlayer 0x0049D850, GetPControlledCreature 0x00487DC0, the null
//   and Dead-bit tests, CThingCreatureBase::IsPerformingAnyAction 0x006622A0 (out of line), then the expanded GetTC(TCI_CARRYING 70) with the
//   out pointer in the dead event slot (no presence -> that slot as it stands), and RemoveThingFromPrimarySlot(false) 0x006A1E00 reached by
//   a tail `jmp` on both paths (the false argument stored over the out-pointer slot).
// Identity: Ego_r.pdb + FableWin.pdb ?EAPutAway@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser
//   0x0121B9B0 binds it (reloc_bindings.tsv). Callees bound: ?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ,
//   ?RemoveThingFromPrimarySlot@CTCCarrying@@QAEPAVCThing@@_N@Z.
// Model: engine/CWorld.h, engine/CPlayer.h, engine/CGameEvent.h, engine/ThingAlive.h IS_THING_ALIVE, engine/CThing.h GetTC (GETTC_EXPANDED),
//   engine/CThingCreatureBase.h (_ACTIONQUERY: IsPerformingAnyAction), engine/CTCCarrying.h (RemoveThingFromPrimarySlot).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCCarrying.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAPutAway(const CGameEvent* event)
{
    CThingPlayerCreature* hero = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (IS_THING_ALIVE(hero) && !hero->IsPerformingAnyAction()) {
        CTCCarrying* carrying;
        hero->GetTC(TCI_CARRYING, &carrying);
        carrying->RemoveThingFromPrimarySlot(false);
    }
}