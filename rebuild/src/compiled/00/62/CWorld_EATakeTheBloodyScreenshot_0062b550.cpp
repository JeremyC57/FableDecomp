// CWorld::EATakeTheBloodyScreenshot(const CGameEvent* event) -- game-event action: if the event player's controlled creature has the CTCPhotojournalCapture component
//   (TCI_PHOTOJOURNAL_CAPTURE), call its TakeTheBloodyScreenshot
// Leaf: ?EATakeTheBloodyScreenshot@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062B550, 82 bytes, thiscall `ret 4`: GetPlayer 0x0049D850 on the event's player byte, GetPControlledCreature
//   0x00487DC0, the expanded GetTC (the UsingComponents bit, LowerBound 0x0040F020 with the key in the dead event slot, the end-or-greater
//   choice), then TakeTheBloodyScreenshot 0x0055D4C0 (landed; Ego_r.pdb + FableWin.pdb ?TakeTheBloodyScreenshot@CTCPhotojournalCapture@@QAEXXZ). No null test on the creature.
// Identity: Ego_r.pdb + FableWin.pdb ?EATakeTheBloodyScreenshot@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser 0x0121B9B0 binds it
//   (reloc_bindings.tsv). Same shape as the landed siblings EAOpenPCBuyTradingMenu 0x0062C7F0 / EAOpenPCOptionsMenu 0x0062C750.
// Model: engine/CWorld.h (FABLE_RETAIL_CWORLD + _EVENTACTIONS GetPlayer + _EVENTDISPATCH), engine/CPlayer.h GetPControlledCreature,
//   engine/CGameEvent.h GetPlayerNumber, engine/CThing.h GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED), engine/CTCPhotojournalCapture.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_TAKETHEBLOODYSCREENSHOT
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
#include "engine/CTCPhotojournalCapture.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EATakeTheBloodyScreenshot(const CGameEvent* event)
{
    CThingPlayerCreature* hero = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    CTCPhotojournalCapture* component;
    if (hero->GetTC(TCI_PHOTOJOURNAL_CAPTURE, &component))
        component->TakeTheBloodyScreenshot();
}