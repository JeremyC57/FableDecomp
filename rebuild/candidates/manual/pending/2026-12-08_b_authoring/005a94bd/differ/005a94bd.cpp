// CTCInventoryTrade::OpenInventory() -- open the console trade screen: count the open menu, fade the sound groups 0x10 / 0x40 / 0x80 out, stop 3-D scene rendering, hand the UI manager the hero, clear the item-list maps, switch the hero-information screens to the trade screen (remembering the previous one), open the base view and set its animation box from the inventory def, then reset the trade lists, collect the shop's sellable / buyable / owned items, refresh the highlighted item's owned count and build the trading menu (barber / tattooist / title-vendor menus of the hero's cards, or the buy / sell / wanted menu of a normal shop, whose entries are then refreshed) or close the screen when trading is disabled
// Inferred: the inner { } block around buyable / all_items / ptc_shop / thing_def_index / plist -- retail 0x005A95E9 builds the SetInventoryAnimRenderBox C2DBoxF at [ebp-34h] over the buyable / all_items slots (frame 0x40); function scope gives frame 0x44 (probe r5c, 72 diff lines). FableWin.pdb (later build) shows these locals at function scope (no S_BLOCK32), so the wording is unsourced.
// Grade: DIFFER(1488v1482) -- 3 hunks: const-0 ebx piece starts at the highlighted compare (retail test eax,eax; xor ebx after); buyable loop entry duplicated pre-test (retail mov edi,[ebp-30h]; jmp test)
// Leaf: ?OpenInventory@CTCInventoryTrade@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005A94BD, 1482 bytes, plain `ret`. Frame-pointer size TU: optimize("y",off) + ("s",on).
//   Identity (chunk 1009 NOTES, two sources): Ego_r.pdb / FableWin.pdb ?OpenInventory@CTCInventoryTrade@@UAEXXZ and CTCInventoryTrade
//   vtable 0x01253034 slot 30 = 0x005A94BD (slot 31 CloseInventory 0x0059F304, slot 86 OpenInventoryPC 0x005AE86B).
// Callees: NUISystem::CManager::OnOpenMenus 0x0041D122 (static); PSoundManager 0x013B8394 CASoundManager::SetGainFader (slot 46);
//   CIEngine::Enable3DSceneRendering (slot 76) through CMainGameComponent::Get() (0x013B86A0) +0x28 / +0x2C; CManager::GetInstance
//   0x0041E5F2 + SetPlayerThing (slot 26) of CThing::GetPlayer 0x004C7A30 -> CPlayer::GetPControlledCreature 0x00487DC0; the
//   CComponent map clears 0x0042ADE5 (ItemSellLists +0x20C, ItemBuyLists +0x200); NHeroInformationScreens::CBase::IsInventoryScreen
//   (slot 3 of the +0x130 base), CPlayerGui::GetPHeroInfoScreensManager 0x00437CD0 (CTBaseSingletonNoDefaultAlloc<CPlayerGui>
//   0x013B8790), NHeroInformationScreens::CManager::GetCurrentScreen 0x0066E7BD (-> GetScreenType, slot 2) / SelectScreenOfType
//   0x0066E799 (INVENTORY_TRADE_SCREEN); CTCInventoryBase::OpenInventory 0x005BD4EA (qualified) and SetInventoryAnimRenderBox
//   0x005BC58F (C2DBoxF of the inventory def's MeshAreaTLPos / MeshAreaBRPos through two inline GetPDef copies); then as
//   ConstructActualInventoryPC 0x005ACEDA with the console list builders ConstructSpecialShopList 0x005A29F4 (menu names
//   UI_BARBER_MENU / UI_TATOOIST_MENU / UI_TITLESHOP_MENU) / ConstructNormalShopList 0x005A04F7, and for a normal shop
//   RefreshEntriesAmountsAndAvailabilities 0x0059DB82 of the BUY / SELL / WANTED entries (CComponent::FindChild slot 3, by value).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYBASE_HIGHLIGHTEDITEM
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORYBASE_ANIMBOX
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_PCINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_SHOPLISTS
#define FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29
#define FABLE_RETAIL_CTCSHOP_INTERFACETYPE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CTCSHOP_SHOPTYPE
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_C2DBOXF_CORNERS_FORCEINLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMANAGER_MENUCOUNT
#include "fable_assert.h"
#include "engine/C2DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryTrade.h"
#include "engine/CInventoryDef.h"
#include "engine/CTCShop.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTattooDef.h"
#include "engine/CHairCardDef.h"
#include "engine/CASoundManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/CThingPlayerCreature.h"
void CTCInventoryTrade::OpenInventory()
{
    NUISystem::CManager::OnOpenMenus();
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, 0.0f, 500.0f);
        PSoundManager->SetGainFader(0x40, 0.0f, 500.0f);
        PSoundManager->SetGainFader(0x80, 0.0f, 500.0f);
    }
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(false);
    NUISystem::CManager::GetInstance()->SetPlayerThing(GetParentThing().GetPlayer().GetPControlledCreature());
    ItemSellLists.clear();
    ItemBuyLists.clear();
    if (!IsInventoryScreen()) {
        PreviousScreenType = CPlayerGui::Get().GetPHeroInfoScreensManager()->GetCurrentScreen()->GetScreenType();
        CPlayerGui::Get().GetPHeroInfoScreensManager()->SelectScreenOfType(NHeroInformationScreens::INVENTORY_TRADE_SCREEN);
    }
    NInventory::CTCInventoryBase::OpenInventory();
    SetInventoryAnimRenderBox(C2DBoxF(GetPDef()->MeshAreaTLPos, GetPDef()->MeshAreaBRPos));

    ResetInventoryTradeItems();
    IsShoppingValid = GetInventoryShoppingValidity();
    std::vector<std::pair<long, long> > sellable;
    // Block scope (frame): retail 0x005A95E9 builds the SetInventoryAnimRenderBox C2DBoxF at [ebp-34h], over the slots of the
    // buy / all-items vectors ([ebp-30h] / [ebp-24h]) while the sell vector keeps [ebp-40h]: the later vectors and locals are
    // in a scope of their own (frame 0x40; with every vector at function scope the box gets its own 16 bytes, frame 0x44).
    {
    std::vector<std::pair<long, long> > buyable;
    std::vector<std::pair<long, long> > all_items;
    CTCShop* ptc_shop = 0;
    if (!GetBuildingThing()->GetTC(&ptc_shop)) { FABLE_RETAIL_ASSERT_ARM(false); }
    if (GetIsEnabled()) {
        if (!ptc_shop->IsBarberShop() && !ptc_shop->IsTattooShop() && !ptc_shop->IsTitleShop()) {
            InitialiseSellableItems();
            GetAllItems(sellable);
        }
        InitialiseBuyableItems(buyable);
        GetAllItems(all_items);
    }
    long thing_def_index = GetHighlightedItem();
    if (thing_def_index > 0)
        SetNumberOfSelectedItemOwned(thing_def_index);
    NUISystem::CComponent* plist = 0;
    if (GetIsEnabled()) {
        NUISystem::CManager::GetInstance()->ClearActionParams();
        NUISystem::CManager::GetInstance()->SetInventoryTrade(this);
        if (ptc_shop->IsBarberShop()) {
            // a barber only deals in hair cards
            if (false) {} else for (std::vector<std::pair<long, long> >::iterator it = all_items.begin(); it != all_items.end(); ) {
                CDefPointer<const CHairCardDef> phair_card_def = CTCInventoryItem::GetHairCardDef(it->first);
                if (phair_card_def.IsNull())
                    it = all_items.erase(it);
                else
                    ++it;
            }
            CCharString name("UI_BARBER_MENU");
            plist = ConstructSpecialShopList(all_items, name);
        } else if (ptc_shop->IsTattooShop()) {
            // a tattooist only deals in tattoo cards
            if (false) {} else for (std::vector<std::pair<long, long> >::iterator it = all_items.begin(); it != all_items.end(); ) {
                CDefPointer<const CTattooDef> ptattoo_def = CTCInventoryItem::GetTattooCardDef(it->first);
                if (ptattoo_def.IsNull())
                    it = all_items.erase(it);
                else
                    ++it;
            }
            CCharString name("UI_TATOOIST_MENU");
            plist = ConstructSpecialShopList(all_items, name);
        } else if (ptc_shop->IsTitleShop()) {
            CCharString name("UI_TITLESHOP_MENU");
            plist = ConstructSpecialShopList(all_items, name);
        } else {
            // a normal shop leaves the hair and tattoo cards to the special shops
            if (false) {} else for (std::vector<std::pair<long, long> >::iterator it = buyable.begin(); it != buyable.end(); ) {
                if (CTCInventoryItem::GetTattooCardDef(it->first).Get() || CTCInventoryItem::GetHairCardDef(it->first).Get())
                    it = buyable.erase(it);
                else
                    ++it;
            }
            if (false) {} else for (std::vector<std::pair<long, long> >::iterator it = sellable.begin(); it != sellable.end(); ) {
                if (CTCInventoryItem::GetTattooCardDef(it->first).Get() || CTCInventoryItem::GetHairCardDef(it->first).Get())
                    it = sellable.erase(it);
                else
                    ++it;
            }
            plist = ConstructNormalShopList(buyable, sellable);
        }
    } else {
        AddCloseInventoryEvent();
    }
    if (plist) {
        plist->Initialise();
        plist->ChangeState(5);
        Components.push_back(plist);
        if (!ptc_shop->IsTitleShop() && !ptc_shop->IsTattooShop() && !ptc_shop->IsBarberShop()) {
            RefreshEntriesAmountsAndAvailabilities(plist->FindChild("UI_TRADING_MENU_BUY_ENTRY"), BuyListsByCategory);
            RefreshEntriesAmountsAndAvailabilities(plist->FindChild("UI_TRADING_MENU_SELL_ENTRY"), SellListsByCategory);
            RefreshEntriesAmountsAndAvailabilities(plist->FindChild("UI_TRADING_MENU_WANTED_ENTRY"), WantedListsByCategory);
        }
    }
    }
}
