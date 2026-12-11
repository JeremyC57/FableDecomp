#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
// Leaf: ?OpenInventory@CTCInventoryTrade@@UAEXXZ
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
#define FABLE_RETAIL_CTHING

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
#define FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCSHOP_INTERFACETYPE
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
#include "engine/NUISystem_CList.h"
#include "engine/GFDebugPDynamicCast.h"

#ifdef GAME_COMP_DEBUG
#define FABLE_RETAIL_CARRAY_DEBUG_MESSAGE_PASS29
#include "engine/CDebugManager.h"
#if defined(_MSC_VER)
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent(void);
#define TRADE_BREAK() do { if (IsDebuggerPresent()) __debugbreak(); } while (false)
#else
#include <cassert>
#define TRADE_BREAK() assert(false)
#endif
extern CDebugManager* GPLibDebugManager;
CCharString FABLE_FASTCALL operator+(const CCharString&, const char*);
#define TRADE_SUCCESS(condition, line) do { \
    if (!(condition) && (!GPLibDebugManager || GPLibDebugManager->DoErrorMessage( \
            CCharString("Failed success assert on ") + #condition, \
            CCharString(""), CWideString(L"tc_inventory_trade.cpp"), (line), NDebugManager::ERROR_TYPE_CRITICAL))) \
        TRADE_BREAK(); \
} while (false)
#else
#define TRADE_SUCCESS(condition, line) ((void)(condition))
#endif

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
    std::vector<std::pair<long, long> > sellable, buyable, all_items;
    CTCShop* ptc_shop = 0;
    TRADE_SUCCESS(GetBuildingThing()->GetTC(&ptc_shop), 1494);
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
        NUISystem::CList* plist_real = GFDebugPDynamicCast(plist, (NUISystem::CList*)0);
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
