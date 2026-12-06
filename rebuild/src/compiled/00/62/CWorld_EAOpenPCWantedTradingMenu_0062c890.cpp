// CWorld::EAOpenPCWantedTradingMenu(const CGameEvent* event) -- game-event action: if the event player's controlled creature has the
//   CTCInventoryTrade component (TCI_INVENTORY_TRADE), rebuild its PC trade screen as the wanted-items list
// Leaf: ?EAOpenPCWantedTradingMenu@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062C890, 78 bytes (80 with padding), thiscall `ret 4`: GetPlayer 0x0049D850 on the event's player byte,
//   GetPControlledCreature 0x00487DC0, the expanded GetTC (the UsingComponents bit 0x800000 of +0x20, LowerBound 0x0040F020 with the key 0x17
//   in the dead event slot, the end-or-greater choice), then CTCInventoryTrade::OpenActualWantedInventoryPC 0x005AC0FE. No null test.
// Identity: Ego_r.pdb + FableWin.pdb ?EAOpenPCWantedTradingMenu@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h _EVENTDISPATCH declares it);
//   same shape as the landed siblings EAOpenPCBuyTradingMenu 0x0062C7F0 (-> OpenActualBuyInventoryPC 0x005AE972) and EAOpenPCInventoryMenu
//   0x0062C700.
// Callee: ?OpenActualWantedInventoryPC@CTCInventoryTrade@@QAEXXZ 0x005AC0FE: landed under the stand-in ?Dest_val@@YIXPAX@Z at HEAD; agent
//   DEF runs/wanted respells it (and adds the header declaration FABLE_RETAIL_CTCINVENTORYTRADE_OPENACTUALWANTEDINVENTORYPC). WAITS on it.
// Model: engine/CWorld.h (FABLE_RETAIL_CWORLD + _EVENTACTIONS GetPlayer + _EVENTDISPATCH), engine/CPlayer.h GetPControlledCreature,
//   engine/CGameEvent.h GetPlayerNumber, engine/CThing.h GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED), engine/CTCInventoryTrade.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENACTUALWANTEDINVENTORYPC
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
#include "engine/CTCInventoryTrade.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAOpenPCWantedTradingMenu(const CGameEvent* event)
{
    CThingPlayerCreature* hero = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    CTCInventoryTrade* component;
    if (hero->GetTC(TCI_INVENTORY_TRADE, &component))
        component->OpenActualWantedInventoryPC();
}