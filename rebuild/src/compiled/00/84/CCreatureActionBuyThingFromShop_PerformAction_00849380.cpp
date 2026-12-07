// CCreatureAction_BuyThingFromShop::PerformAction() -- buy the live stock item on display: when the hero (CTCHeroStats) inventory cannot take it, show "You already have this item!" (single-holding items) or the no-room message as a 3-second subtitle; otherwise pay the price, create a copy of the item at the creature, add it to that inventory at that price, post a CEventSoldItem to the shopkeeper's entity events and message 0x13 (delay 1000) from the buyer
// Leaf: ?PerformAction@CCreatureAction_BuyThingFromShop@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00849380, length 886 bytes (+ int3 padding), virtual PerformAction, plain `ret`. Ego_r.pdb
//   0x005246C0 ?PerformAction@CCreatureAction_BuyThingFromShop@@UAEXXZ; the item is the PDB's PThingForSale (CIntelligentPointer<CThing>,
//   retail +0xa8).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap LowerBound const 0x004365B0 / non-const 0x0040F020, CTCInventoryItem::
//   GetInventoryType 0x005D9030 / GetMaxNumberOfItems 0x005D9050 / AddToInventory 0x005D8D50, puts 0x00BFEAF2 + abort 0x00BFEAEC (STLport
//   bitset<274>::test range check), NInventory::CTCInventoryBase::IsSpaceInInventoryForItem 0x005BF2ED, CCharString 0x0099E4B0 / 0x0099EBF0 /
//   0x0099EFE0 / 0x0099EAE0, CThing::PeekComponent 0x004C7A70, CSubtitleRenderer::SetText 0x00492ED1, CTCHeroStats::AddMoney 0x0057B327,
//   CThing::GetPos 0x004C73D0, CThingObject::Create 0x00703210, CTCStockItem::GetShopTC 0x007F4FC0, operator new 0x00BFEA1A (0x1c),
//   NEntityEvents::CEventSoldItem ctor 0x0084AF30, CTCEntityEvents::AddEvent 0x008113C0, CCreatureActionBase::GetWorld 0x00692940,
//   CMessageEventManager::AddMessage 0x00687540.
// Agent BEH33 (2026-12-07): ported onto the shared headers (the 0x00849700 port's set plus CTCHeroStats.h, CTCStockItem.h, CTCShop.h,
//   CTCEntityEvents.h). The classes with no engine header are declared here on their shared bases: the row's own class (Ego_r member
//   PThingForSale) and NEntityEvents::CEventSoldItem (Ego_r: ThingBuyingItem +0x08, ItemSold +0x10, KillSoldItem +0x18, sizeof 0x1c; the
//   CEventReceivedItem twin). Callee rebinds: 0x004C7A70 ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ (Ego_r + FableWin; was the made-up
//   ?GetMainGameComponent@CThing@@QAEPAVCMainGameComponent@@XZ), 0x005D9050 ?GetMaxNumberOfItems@CTCInventoryItem@@QBEJXZ (Ego_r + FableWin;
//   was the made-up GetMaxNumberItems), 0x0084AF30 ??0CEventSoldItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z (Ego_r 0x005261A0 + FableWin 0x01DDDA50; was the pointer
//   spelling ...@PAVCThing@@0_N@Z).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM_ADDTOINVENTORY
#define FABLE_RETAIL_CTCINVENTORYITEM_GETMAXNUMBEROFITEMS_MEMBER
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_ADDMONEY
#define FABLE_RETAIL_CTCSTOCKITEM
#define FABLE_RETAIL_CTCSTOCKITEM_HP31_DECLS
#define FABLE_RETAIL_CTCSTOCKITEM_GETPRICE
#define FABLE_RETAIL_CTCSHOP_SHOPKEEPER
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCInventoryItem.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CSubtitleRenderer.h"
#include "engine/CPlayerGui.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CWorld.h"
#include "engine/CMessageEventManager.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCStockItem.h"
#include "engine/CTCShop.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureActionBase.h"

namespace NEntityEvents {
class CEventSoldItem : public CEventBase {
public:
    CEventSoldItem(CThing& thing_buying_item, CThing& item_sold, bool kill_sold_item);   // 0x0084AF30
protected:
    CIntelligentPointer<CThing> ThingBuyingItem;             // +0x08
    CIntelligentPointer<CThing> ItemSold;                    // +0x10
    bool KillSoldItem;                                       // +0x18
};
}

class CCreatureAction_BuyThingFromShop : public CCreatureActionBase {
public:
    virtual void PerformAction();
protected:
    CIntelligentPointer<CThing> PThingForSale;               // +0xA8 (Ego_r +0xB4)
};

void CCreatureAction_BuyThingFromShop::PerformAction()
{
    if (IS_THING_ALIVE(PThingForSale)) {
        CSubtitleRenderer& subtitles = CPlayerGui::Get().GetSubtitleRenderer();
        const CTCStockItem* ptc_stock;
        static_cast<const CThing*>(PThingForSale.Get())->PeekTC(TCI_STOCK_ITEM, &ptc_stock);
        CTCHeroStats* ptc_stats;
        if (PCreature->GetTC(TCI_HERO_STATS, &ptc_stats)) {
            const CTCInventoryItem* ptc_item;
            static_cast<const CThing*>(PThingForSale.Get())->PeekTC(TCI_INVENTORY_ITEM, &ptc_item);
            CThingCreatureBase* pcreature = PCreature.Get();
            NInventory::CTCInventoryBase* ptc_inventory;
            if (pcreature->GetTC(ptc_item->GetInventoryType(), &ptc_inventory)) {
                if (!ptc_inventory->IsSpaceInInventoryForItem(PThingForSale->GetDefGlobalIndex())) {
                    CCharString message;
                    if (ptc_item->GetMaxNumberOfItems() == 1)
                        message = "You already have this item!";
                    else
                        message = "You don't have room in your inventory for this item!";
                    const CMainGameComponent& component = PCreature->PeekComponent();
                    subtitles.SetText(component.PeekCutSceneMainFont(), message, 0, 3.0f, false, true);
                    return;
                }
                ptc_stats->AddMoney(-ptc_stock->GetPrice(), true);
                CThingObject* pitem = CThingObject::Create(PThingForSale->GetDefGlobalIndex(), PCreature->GetPos(), PCreature->GetPlayerNumber(), 0, 0, "");
                CTCInventoryItem* ptc_new_item;
                pitem->GetTC(TCI_INVENTORY_ITEM, &ptc_new_item);
                ptc_new_item->AddToInventory(*ptc_inventory, false, true, ptc_stock->GetPrice(), false, false);
                CThingCreatureBase* pshopkeeper = ptc_stock->GetShopTC()->GetShopKeeper();
                CTCEntityEvents* ptc_events;
                if (pshopkeeper && pshopkeeper->GetTC(TCI_ENTITY_EVENTS, &ptc_events))
                    ptc_events->AddEvent(new NEntityEvents::CEventSoldItem(*PCreature, *PThingForSale, false));
                CThingCreatureBase* pbuyer = PCreature.Get();
                CMessageEventManager& manager = GetWorld().GetMessageEventManager();
                manager.AddMessage((EMessageEventType)0x13, 1000, pbuyer->GetPos(), PCreature.Get(), 0, 0.0f, 0.0f, 0);
            }
        }
    }
}
