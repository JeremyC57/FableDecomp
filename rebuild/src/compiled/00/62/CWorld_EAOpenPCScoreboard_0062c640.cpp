// CWorld::EAOpenPCScoreboard(const CGameEvent* event) -- game-event action: if the event player's controlled creature has the CTCInventory component
//   (TCI_INVENTORY), call its OpenPCScoreboard
// Leaf: ?EAOpenPCScoreboard@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062C640, 80 bytes, thiscall `ret 4`: GetPlayer 0x0049D850 on the event's player byte, GetPControlledCreature
//   0x00487DC0, the expanded GetTC (the UsingComponents bit, LowerBound 0x0040F020 with the key in the dead event slot, the end-or-greater
//   choice), then OpenPCScoreboard 0x00587B93 (landed; Ego_r.pdb + FableWin.pdb ?OpenPCScoreboard@CTCInventory@@QAEXXZ). No null test on the creature.
// Identity: Ego_r.pdb + FableWin.pdb ?EAOpenPCScoreboard@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser 0x0121B9B0 binds it
//   (reloc_bindings.tsv). Same shape as the landed siblings EAOpenPCBuyTradingMenu 0x0062C7F0 / EAOpenPCOptionsMenu 0x0062C750.
// Model: engine/CWorld.h (FABLE_RETAIL_CWORLD + _EVENTACTIONS GetPlayer + _EVENTDISPATCH), engine/CPlayer.h GetPControlledCreature,
//   engine/CGameEvent.h GetPlayerNumber, engine/CThing.h GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED), engine/CTCInventory.h.
// Header: engine/CTCInventory.h gains the declaration-only opt-in FABLE_RETAIL_CTCINVENTORY_OPENPCSCOREBOARD (agent DEF).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_OPENPCSCOREBOARD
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
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventory.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAOpenPCScoreboard(const CGameEvent* event)
{
    CThingPlayerCreature* hero = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    CTCInventory* component;
    if (hero->GetTC(TCI_INVENTORY, &component))
        component->OpenPCScoreboard();
}