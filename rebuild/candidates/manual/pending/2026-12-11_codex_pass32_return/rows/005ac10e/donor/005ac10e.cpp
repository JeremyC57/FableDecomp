#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CHEROTITLEDEF_TYPENAME
#define FABLE_RETAIL_SHOP_TITLE_TYPENAME_PASS29
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_COIN_GOLF_CAST_RESULT_PASS32
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CCATEGORY_CATEGORYIDENTIFIER
#define FABLE_RETAIL_TRADE_CATEGORY_IDENT_PASS29
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENACTUALBUY_PASS32
#define FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CTCSHOP_INTERFACETYPE
#define FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29
// CTCInventoryTrade::ConstructActualBuyInventoryPC builds buy menus with goods, stock totals, subtitles and the hero’s cash.
// Leaf: ?ConstructActualBuyInventoryPC@CTCInventoryTrade@@AAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x005AC10E, 3532 bytes, plain `ret` at 0x005ACED9.

#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_PCINVENTORY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CTCSHOP_SHOPTYPE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_GETMONEY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_RETAIL_CTCSHOP_GETSTOCKLIST
#define FABLE_RETAIL_CTCSHOP_STOCKQUERIES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CTCINVENTORYTRADE_ADDITEMOFTYPE
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CRESOURCELIST
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryTrade.h"
#include "engine/CTCShop.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCInventoryStats.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CHeroTitleDef.h"
#include "engine/CTattooDef.h"
#include "engine/CHairCardDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_enums.h"
#include "engine/CCountedPointer.h"
#pragma optimize("s", on)
using namespace NUISystem;
using NGameText::CDataBank;


CWideString FABLE_FASTCALL GFIntToWideString(long value);                 // 0x00405F00



namespace {
CCharString WEAPONS_SUBTITLE("Weapons_Subtitle");
CCharString CLOTHES_SUBTITLE("Clothes_Subtitle");
CCharString ITEMS_SUBTITLE("Items_Subtitle");
}
template <class T> bool CBasicString<T>::operator==(const T* text) const
{
    return Compare(PData, text) == 0;
}


// The original inventory-trade object queries the hero title through this typed subdefinition.
template<> inline bool CDefClassBase::GetSubDef<CHeroTitleDef>(CDefPointer<const CHeroTitleDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CHeroTitleDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}

// FableWin 02312FB5. The shop collects special items already owned by the
// player, then records its current buyable stock and out-of-stock entries.
void CTCInventoryTrade::InitialiseBuyableItems(std::vector<std::pair<long, long> >& result)
{
    SpecialItemsToDelete.clear();
    long num_items_added = 0;
    CategoryIdent = NInventory::INVENTORY_CATEGORY_IDENTIFIER_TRADE_BUY;
    CTCShop* ptc_shop = 0;
    if (!GetBuildingThing()->GetTC(&ptc_shop)) { FABLE_RETAIL_ASSERT_ARM(false); }
    std::map<long, long> InventoryTradeThingsBuy = ptc_shop->GetStockList();
    const CThingPlayerCreature* pplayer =
        CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    const CTCInventory* ptc_inventory = 0;
    if (!pplayer->PeekTC(&ptc_inventory)) { FABLE_RETAIL_ASSERT_ARM(false); }
    std::vector<std::pair<long, long> > items;
    ptc_inventory->GetAllItems(items);
    if (false) {} else for (long i = 0; i < items.size(); ++i) {
        long item_def_index = items[i].first;
        CDefPointer<const CThingBaseDef> pbase_def;
        if (!GetDefinitionManager().GetDef(item_def_index, &pbase_def)) { FABLE_RETAIL_ASSERT_ARM(false); }
        CDefPointer<const CHeroTitleDef> ptitle_def;
        bool add = false;
        if (CTCInventoryItem::GetTattooCardDef(item_def_index).Get() && ptc_shop->IsTattooShop()) {
            InventoryTradeThingsBuy[item_def_index] = 1;
            add = true;
        } else if (CTCInventoryItem::GetHairCardDef(item_def_index).Get() && ptc_shop->IsBarberShop()) {
            InventoryTradeThingsBuy[item_def_index] = 1;
            add = true;
        } else if (pbase_def->GetSubDef(&ptitle_def) && ptc_shop->IsTitleShop()) {
            InventoryTradeThingsBuy[item_def_index] = 1;
            add = true;
        }
        if (add) {
            std::map<long,long>::iterator found = SpecialItemsToDelete.find(item_def_index);
            if (found == SpecialItemsToDelete.end())
                SpecialItemsToDelete[item_def_index] = items[i].second;
            else
                found->second += items[i].second;
        }
    }
    NotInStock.clear();
    if (false) {} else for (std::map<long,long>::const_iterator i = InventoryTradeThingsBuy.begin(); i != InventoryTradeThingsBuy.end(); ++i) {
        long thing_def_index = i->first;
        long number_of_items_to_add = i->second;
        if (number_of_items_to_add == 0) {
            if (!CTCInventoryItem::GetTattooCardDef(thing_def_index).Get() &&
                !CTCInventoryItem::GetHairCardDef(thing_def_index).Get()) {
                if (ptc_shop->GetMaxStock(thing_def_index))
                    NotInStock.push_back(thing_def_index);
            }
        } else if (CTCInventoryItem::IsBuyable(thing_def_index)) {
            AddItemOfTypeToInventory(thing_def_index, number_of_items_to_add);
            num_items_added += number_of_items_to_add;
            result.push_back(std::make_pair(thing_def_index, number_of_items_to_add));
        }
    }
    ItemBuyCount = num_items_added;
}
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

void CTCInventoryTrade::ConstructActualBuyInventoryPC()
{
    ItemBuyLists.clear();
    ResetInventoryTradeItems();
    std::vector<std::pair<long, long> > buyable;
    CTCShop* ptc_shop = 0;
    TRADE_SUCCESS(GetBuildingThing()->GetTC(&ptc_shop), 5163);
    InitialiseBuyableItems(buyable);
    {
        for (std::vector<std::pair<long, long> >::iterator it = buyable.begin(); it != buyable.end(); ) {
            if (CTCInventoryItem::GetTattooCardDef(it->first).Get() || CTCInventoryItem::GetHairCardDef(it->first).Get())
                it = buyable.erase(it);
            else
                ++it;
        }
    }
    ItemsToBuy.clear();
    BuyListsByCategory.clear();
    const CDataBank& rTextBank = CMainGameComponent::Get()->GetTextBank();
    CManager* pmanager = CManager::GetInstance();
    NUISystem::CComponent* plist_component = PTop_Level_List;
    CList* plist = GFDebugPDynamicCast(PTop_Level_List, (CList*)0);
    NUISystem::CComponent* pparent = plist_component->FindChild("PC_MENU_ENTRY_TRADE_BUY");
    PCurrentOpenTradeMenu = pmanager->CreateComponent("PC_TRADING_GOODS_LIST", false);
    PCurrentOpenTradeMenu->Initialise();
    AttachToFrame(plist->FindChild("PC_MENU_ENTRY_TRADE_BUY"));
    NUISystem::CComponent* pframe = PCurrentOpenTradeMenu->FindChild("PC_UI_INACTIVE_FRAME");
    NUISystem::CComponent* pviewport_component = PCurrentOpenTradeMenu->FindChild("PC_DESCRIPTION_VIEWPORT");
    CViewport* pviewport = GFDebugPDynamicCast(pviewport_component, (CViewport*)0);
    pframe->AddPositionChild(pviewport_component);
    CCountedPointer<NUISystem::CComponent> pdesc;
    CList* plist_of_goods = GFDebugPDynamicCast(PCurrentOpenTradeMenu, (CList*)0);
    CCountedPointer<NUISystem::CComponent> pbuytitle(pmanager->CreateComponent("PC_TRADE_BUY_TITLE", false));
    plist_of_goods->AddNonScrollingChildDynamically(pbuytitle);
    pframe->AddPositionChild(pbuytitle.Get());

    TotNumClothesToBuy = TotNumWeaponsToBuy = TotNumItemsToBuy = 0;
    if (!buyable.empty() || !NotInStock.empty()) {
        std::map<NUISystem::CComponent*, long> same_categories;
        {
            for (std::vector<std::pair<long, long> >::const_iterator it = buyable.begin(); it != buyable.end(); ++it) {
                EItem_Menu_Type type;
                NUISystem::CComponent* pentry = GetMenuBranchFromDefIndexPC(it->first, PCurrentOpenTradeMenu, type);
                std::map<NUISystem::CComponent*, long>::iterator found = same_categories.find(pentry);
                if (found == same_categories.end())
                    same_categories[pentry] = 1;
                else
                    ++found->second;
            }
        }
        {
            for (std::list<long>::iterator it = NotInStock.begin(); it != NotInStock.end(); ++it) {
                EItem_Menu_Type type;
                NUISystem::CComponent* pentry = GetMenuBranchFromDefIndexPC(*it, PCurrentOpenTradeMenu, type);
                std::map<NUISystem::CComponent*, long>::iterator found = same_categories.find(pentry);
                if (found == same_categories.end())
                    same_categories[pentry] = 1;
                else
                    ++found->second;
            }
        }
        {
            for (std::map<NUISystem::CComponent*, long>::iterator it = same_categories.begin(); it != same_categories.end(); ++it) {
                CCountedPointer<NUISystem::CComponent> pchild(pmanager->CreateComponent("PC_SUB_LIST", false));
                CList* pbuyable_list = GFDebugPDynamicCast(pchild.Get(), (CList*)0);
                it->first->AddChildDynamically(pchild);
                pbuyable_list->InitialiseOffsets(it->second);
                BuyListsByCategory[it->first] = pbuyable_list;
            }
        }
        NumBuyableThings.clear();
        {
            for (std::vector<std::pair<long, long> >::const_iterator it = buyable.begin(); it != buyable.end(); ++it) {
                EItem_Menu_Type type;
                NUISystem::CComponent* pentry = GetMenuBranchFromDefIndexPC(it->first, PCurrentOpenTradeMenu, type);
                std::map<NUISystem::CComponent*, CList*>::iterator found = BuyListsByCategory.find(pentry);
                if (AddBuyItemToListPC(pframe, it->first, it->second, found->second, pviewport, true)) {
                    std::map<NUISystem::CComponent*, std::pair<CWideString, long> >::iterator findit = NumBuyableThings.find(pentry);
                    if (findit == NumBuyableThings.end())
                        NumBuyableThings[pentry].second = it->second;
                    else
                        NumBuyableThings[pentry].second += it->second;
                    switch (type) {
                    case MENU_TYPE_CLOTHING: TotNumClothesToBuy += it->second; break;
                    case MENU_TYPE_WEAPONS: TotNumWeaponsToBuy += it->second; break;
                    case MENU_TYPE_ITEMS:   TotNumItemsToBuy += it->second;   break;
                    }
                }
            }
        }
        {
            for (std::map<NUISystem::CComponent*, std::pair<CWideString, long> >::iterator it = NumBuyableThings.begin(), endit = NumBuyableThings.end(); it != endit; ++it) {
                NUISystem::CComponent* component = it->first;
                component = component->FindFirstChildOfType(UI_TYPE_TEXT);
                CText* p_text = GFDebugPDynamicCast(component, (CText*)0);
                CWideString v(p_text->GetValue());
                it->second.first = v;
                if (it->second.second > 0) {
                    v += CTCInventoryStats::GetXString();
                    v += GFIntToWideString(it->second.second);
                }
                p_text->SetValue(v, true, true);
            }
        }
        CText* pupper_menu_entry;
        pupper_menu_entry = GFDebugPDynamicCast(PCurrentOpenTradeMenu->FindChild("PC_TEXT_CLOTHING"), (CText*)0);
        {
            CWideString v(pupper_menu_entry->GetValue());
            v += CTCInventoryStats::GetXString();
            v += GFIntToWideString(TotNumClothesToBuy);
            pupper_menu_entry->SetValue(v, true, true);
        }
        pupper_menu_entry = GFDebugPDynamicCast(PCurrentOpenTradeMenu->FindChild("PC_TEXT_WEAPONS"), (CText*)0);
        {
            CWideString v(pupper_menu_entry->GetValue());
            v += CTCInventoryStats::GetXString();
            v += GFIntToWideString(TotNumWeaponsToBuy);
            pupper_menu_entry->SetValue(v, true, true);
        }
        pupper_menu_entry = GFDebugPDynamicCast(PCurrentOpenTradeMenu->FindChild("PC_TEXT_ITEMS"), (CText*)0);
        {
            CWideString v(pupper_menu_entry->GetValue());
            v += CTCInventoryStats::GetXString();
            v += GFIntToWideString(TotNumItemsToBuy);
            pupper_menu_entry->SetValue(v, true, true);
        }
        {
            for (std::list<long>::iterator it = NotInStock.begin(); it != NotInStock.end(); ++it) {
                EItem_Menu_Type type;
                NUISystem::CComponent* pentry = GetMenuBranchFromDefIndexPC(*it, PCurrentOpenTradeMenu, type);
                std::map<NUISystem::CComponent*, CList*>::iterator found = BuyListsByCategory.find(pentry);
                AddBuyItemToListPC(pframe, *it, 0, found->second, pviewport, true);
            }
        }
    }

    CWideString XString = CTCInventoryStats::GetXString();
    CWideString new_title = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_BUY") + XString;
    new_title += GFIntToWideString(TotNumClothesToBuy + TotNumWeaponsToBuy + TotNumItemsToBuy);
    CCountedPointer<NUISystem::CComponent> pbuy_subtitle;
    CText* pbuy_subtitle_real;
    NUISystem::CComponent* ui_trading_goods_list = PCurrentOpenTradeMenu;
    std::vector<CCountedPointer<NUISystem::CComponent> >& ui_trading_goods_list_children_buy = ui_trading_goods_list->GetChildren();
    {
        for (long i = 0; i < (long)ui_trading_goods_list_children_buy.size(); ++i) {
            pdesc.Reset(pmanager->CreateComponent("PC_TRADE_BUY_DESC", false));
            ui_trading_goods_list_children_buy[i]->AddChildDynamically(pdesc);
            pframe->AddPositionChild(pdesc.Get());
            pviewport->AddFakeChild(pdesc.Get());
            pbuy_subtitle.Reset(pmanager->CreateComponent("PC_SUBTITLE", false));
            pbuy_subtitle_real = GFDebugPDynamicCast(pbuy_subtitle.Get(), (CText*)0);
            CWideString v;
            CCharString n = ui_trading_goods_list_children_buy[i]->GetName();
            if (n == "PC_TRADING_MENU_CLOTHING_ENTRY") {
                v = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_CLOTHING") + XString;
                v += GFIntToWideString(TotNumClothesToBuy);
                pbuy_subtitle->SetName(CLOTHES_SUBTITLE);
            } else if (n == "PC_TRADING_MENU_WEAPONS_ENTRY") {
                v = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_WEAPONS") + XString;
                v += GFIntToWideString(TotNumWeaponsToBuy);
                pbuy_subtitle->SetName(WEAPONS_SUBTITLE);
            } else if (n == "PC_TRADING_MENU_ITEMS_ENTRY") {
                v = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_ITEMS") + XString;
                v += GFIntToWideString(TotNumItemsToBuy);
                pbuy_subtitle->SetName(ITEMS_SUBTITLE);
            }
            pbuy_subtitle_real->SetValue(v, true, true);
            ui_trading_goods_list_children_buy[i]->AddChildDynamically(pbuy_subtitle);
            pframe->AddPositionChild(pbuy_subtitle.Get());
        }
    }
    NUISystem::CComponent* ui_clothes_goods_list = ui_trading_goods_list->FindChild("PC_TRADING_CLOTHING_LIST");
    std::vector<CCountedPointer<NUISystem::CComponent> >& ui_clothes_goods_list_children_buy = ui_clothes_goods_list->GetChildren();
    {
        for (long i = 0; i < (long)ui_clothes_goods_list_children_buy.size(); ++i) {
            pdesc.Reset(pmanager->CreateComponent("PC_TRADE_BUY_DESC", false));
            ui_clothes_goods_list_children_buy[i]->AddChildDynamically(pdesc);
            pframe->AddPositionChild(pdesc.Get());
            pviewport->AddFakeChild(pdesc.Get());
        }
    }
    NUISystem::CComponent* ui_weapons_goods_list = ui_trading_goods_list->FindChild("PC_TRADING_WEAPONS_LIST");
    std::vector<CCountedPointer<NUISystem::CComponent> >& ui_weapons_goods_list_children_buy = ui_weapons_goods_list->GetChildren();
    {
        for (long i = 0; i < (long)ui_weapons_goods_list_children_buy.size(); ++i) {
            pdesc.Reset(pmanager->CreateComponent("PC_TRADE_BUY_DESC", false));
            ui_weapons_goods_list_children_buy[i]->AddChildDynamically(pdesc);
            pframe->AddPositionChild(pdesc.Get());
            pviewport->AddFakeChild(pdesc.Get());
        }
    }
    NUISystem::CComponent* ui_items_goods_list = ui_trading_goods_list->FindChild("PC_TRADING_ITEMS_LIST");
    std::vector<CCountedPointer<NUISystem::CComponent> >& ui_items_goods_list_children_buy = ui_items_goods_list->GetChildren();
    {
        for (long i = 0; i < (long)ui_items_goods_list_children_buy.size(); ++i) {
            pdesc.Reset(pmanager->CreateComponent("PC_TRADE_BUY_DESC", false));
            ui_items_goods_list_children_buy[i]->AddChildDynamically(pdesc);
            pframe->AddPositionChild(pdesc.Get());
            pviewport->AddFakeChild(pdesc.Get());
        }
    }
    ConstructSubtitlesPC(ui_trading_goods_list, NumBuyableThings, pframe);

    NUISystem::CComponent* pgold = plist_of_goods->FindChild("PC_GOLD_AMOUNT_TRADE_SCREEN");
    if (pgold) {
        CText* pgold_real = GFDebugPDynamicCast(pgold, (CText*)0);
        const CTCHeroStats* pTCHeroStats = 0;
        TRADE_SUCCESS(CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature()->PeekTC(&pTCHeroStats), 5441);
        long cash = pTCHeroStats->GetMoney();
        pgold_real->SetValue(GFIntToWideString(cash), true, true);
    }
    PCurrentOpenTradeMenu->ChangeState(5);
    Components.push_back(PCurrentOpenTradeMenu);
    if (!ptc_shop->IsTitleShop() && !ptc_shop->IsTattooShop() && !ptc_shop->IsBarberShop())
        RefreshEntriesAmountsAndAvailabilitiesPC(PCurrentOpenTradeMenu, BuyListsByCategory);
}

// FableWin 02330A28 has no named locals beyond this.
void CTCInventoryTrade::OpenActualBuyInventoryPC()
{
    DeleteComponents();
    if (PTop_Level_List->GetName() == "PC_TOP_LEVEL_TRADE_LIST")
        ConstructActualBuyInventoryPC();
    else
        ConstructActualSpecialInventoryPC();
}
