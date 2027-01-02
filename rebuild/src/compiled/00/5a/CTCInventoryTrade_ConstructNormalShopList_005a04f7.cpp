// tc_inventory_trade.cpp, part 1: 23 functions of the trade screens and the fourteen name strings of the file. The file starts with the head of its first function.
// CTCInventoryTrade::ConstructNormalShopList: see the comment at the function.
// Leaf: ?ConstructNormalShopList@CTCInventoryTrade@@QAEPAVCComponent@NUISystem@@ABV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005A04F7, 9469 bytes; compiled for size.
// Unit: FableWin.pdb has these functions in one object, tc_inventory_trade.obj, with the line numbers that stand below behind each address; the order here is that
//   of the lines. The 23 functions stand between 0x0059B6F4 and 0x005B01FD in Fable.exe. Their rows, and the 28 rows of the start-up and exit functions of the
//   strings, include this file and have no code of their own. The other functions of the source file still have files of their own.
// The bodies matter to each other: InitialiseBuyableItems, GetMenuBranchFromDefIndex and GetCategoryIndexForTradeType are called by other functions of this file,
//   and VC7.1 uses what it knows of a body in the same file. What that decides stands at the functions.
// Names: every function has the name and class that Ego_r.pdb and FableWin.pdb give it. g_TradeTypeCategories 0x0137CCDC and its type are described, no PDB has them.
// Switches: each FABLE_RETAIL_ line below is needed; without it a function of this file is no longer equal to Fable.exe or the file does not compile.
#define FABLE_RETAIL_CCATEGORY_ADDITEM
#define FABLE_RETAIL_CCATEGORY_ADDITEM_THING
#define FABLE_RETAIL_CCATEGORY_ITEMINSLOT
#define FABLE_RETAIL_CCATEGORY_REMOVEITEM
#define FABLE_RETAIL_CDELETION_BODIES
#define FABLE_RETAIL_CLOTHING_TREE_ITERATOR_SPEED_PASS33
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CTCHEROSTATS_ADDMONEY
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CTCINVENTORYBASE_CATEGORYWITHINDEX
#define FABLE_RETAIL_CTCINVENTORYBASE_RESETINVENTORYANIM
#define FABLE_RETAIL_CTCINVENTORYITEM_ISSELLABLE
#define FABLE_RETAIL_CTCINVENTORYTRADE_ACTIONSLISTS
#define FABLE_RETAIL_CTCINVENTORYTRADE_ACTUALINVENTORYPC
#define FABLE_RETAIL_CTCINVENTORYTRADE_ADDITEMTOINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_BUYHIGHLIGHTEDITEM
#define FABLE_RETAIL_CTCINVENTORYTRADE_BUYPOSSIBILITY
#define FABLE_RETAIL_CTCINVENTORYTRADE_CTOR
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENACTUALSELLINVENTORYPC
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENACTUALWANTEDINVENTORYPC
#define FABLE_RETAIL_CTCINVENTORYTRADE_PROCESSTRADEACTION
#define FABLE_RETAIL_CTCINVENTORYTRADE_SELLITEM
#define FABLE_RETAIL_CTCINVENTORYTRADE_TRADECATEGORY
#define FABLE_RETAIL_CTCSHOP_BUYITEM
#define FABLE_RETAIL_CTCSHOP_SELLPRICE
#define FABLE_RETAIL_CTCSHOP_VALIDSTOCK
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_POINTEE_PASS33
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_FILL_N_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_COMPONENT_OVERFLOW_ALLOCATE_INLINE_PASS26
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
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
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCSHOP_SHOPTYPE
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMANAGER_MENUCOUNT
#define FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCSHOP_INTERFACETYPE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CHEROTITLEDEF_TYPENAME
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CCATEGORY_CATEGORYIDENTIFIER
#define FABLE_RETAIL_TRADE_CATEGORY_IDENT_PASS29
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENACTUALBUY_PASS32
#define FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY
#define FABLE_RETAIL_CBASICSTRING_CHAR_COMPARE_MINIMAP_PASS26
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_GETMONEY
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTCSHOP_GETSTOCKLIST
#define FABLE_RETAIL_CTCSHOP_STOCKQUERIES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CTCINVENTORYTRADE_ADDITEMOFTYPE
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCINVENTORYTRADE_WANTEDLIST
#define FABLE_RETAIL_CTCINVENTORYTRADE_SUBTITLES
#define FABLE_RETAIL_CTCSHOP_WANTED
#define FABLE_RETAIL_CTCSHOP_NAME
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#include "fable_assert.h"      // not used here by name; the headers below look for its macros
#include "engine/C2DVector.h"
#include "fable_string.h"
#pragma optimize("ty",on)
namespace std {
template<> inline pair<long,long>* FABLE_FASTCALL __uninitialized_fill_n<pair<long,long>*,unsigned int,pair<long,long> >(pair<long,long>* first,unsigned int n,const pair<long,long>& x,const __false_type&) {
    pair<long,long>* cur=first;
    for(;n>0;--n,++cur) _Construct(&*cur,x);
    return cur;
}
}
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
#include "engine/CThingPlayerCreature.h"
#include "engine/NUISystem_CList.h"
#include "engine/CTCInventory.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCInventoryStats.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CHeroTitleDef.h"
#include "engine/CPlayerManager.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CText.h"
#include "engine/CTCHero.h"
#include "engine/NUISystem_CDeletion.h"
using namespace NUISystem;
using NGameText::CDataBank;
CWideString FABLE_FASTCALL GFIntToWideString(long value);
// The names of the subtitles and entries. Ego_r.pdb, FableWin.pdb and the Test PDB of the 360 edition have them in this order, in an unnamed namespace; so do the
// start-up functions 0x0121A935 to 0x0121AAAE, which make them, and the exit functions 0x01228F25 to 0x01228FA7.
namespace {
CCharString SPEC_SUBTITLE("Spec_Subtitle", -1); // 0x013B8B60
CCharString BUY_SUBTITLE("Buy_Subtitle", -1);  // 0x013B8B64
CCharString SELL_SUBTITLE("Sell_Subtitle", -1); // 0x013B8B68
CCharString WANTED_SUBTITLE("Wanted_Subtitle", -1); // 0x013B8B6C
CCharString WEAPONS_SUBTITLE("Weapons_Subtitle", -1); // 0x013B8B70
CCharString CLOTHES_SUBTITLE("Clothes_Subtitle", -1); // 0x013B8B74
CCharString ITEMS_SUBTITLE("Items_Subtitle", -1); // 0x013B8B78
CCharString SELL_ITEM_DESC_STRING("Sell_Item_Desc", -1); // 0x013B8B7C
CCharString BUY_ITEM_DESC_STRING("Buy_Item_Desc", -1); // 0x013B8B80
CCharString WANTED_ITEM_DESC_STRING("Wanted_Item_Desc", -1); // 0x013B8B84
CCharString SELL_ITEM_ICON_STRING("Sell_Item_Icon", -1); // 0x013B8B88
CCharString BUY_ITEM_ICON_STRING("Buy_Item_Icon", -1); // 0x013B8B8C
CCharString WANTED_ITEM_ICON_STRING("Wanted_Item_Icon", -1); // 0x013B8B90
CCharString CATEGORY_CHILD_SELL_LIST_STRING("Category_Child_Sell_List", -1); // 0x013B8B94
}
typedef std::map<NUISystem::CComponent*, std::pair<CWideString, long> > CSubtitleMap;
typedef std::map<NUISystem::CComponent*, std::pair<long, long> > CComponentPairMap;
typedef std::map<NUISystem::CComponent*, NUISystem::CList*> CComponentListMap;
struct CTradeTypeCategory { long Ident; long CategoryIndex; };
extern CTradeTypeCategory g_TradeTypeCategories[2];      // 0x0137CCDC: { 11, 0 }, { 12, 1 }
#pragma optimize("s",on)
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
template <class T> bool CBasicString<T>::operator==(const T* text) const
{
    return Compare(PData, text) == 0;
}

// 0x005A04F7, line 580: builds the trade list of a normal shop for the pad: below each of the SELL, BUY and WANTED entries a description, a title and one sub
//   list per menu branch with the items in it; the counts stand behind the captions of the branches, of clothing, weapons and items, and of the entry. Then the
//   hero's gold and the screen title, which is the name of the shop when the text bank has it.
// Shape: The text of the one-off subtitle is one variable in the BUY and WANTED parts, which their loops over the entries use again; the SELL part has its own.
//   The three-term sums behind the captions are ordered by VC7.1 after the number of temporaries before them: BUY names its subtitle through the counted
//   pointer, SELL and WANTED through the CText pointer.
CComponent* CTCInventoryTrade::ConstructNormalShopList(const std::vector<std::pair<long, long> >& buyItems,
                                                       const std::vector<std::pair<long, long> >& sellItems)
{
    ItemsToBuy.clear();
    ItemsToSell.clear();
    SellListsByCategory.clear();
    BuyListsByCategory.clear();
    WantedListsByCategory.clear();
    const CDataBank& textBank = CMainGameComponent::Get()->GetTextBank();
    CCountedPointer<CComponent> sellActions(CManager::GetInstance()->CreateComponent("UI_LIST_SELL_ACTIONS", false));
    // A second CCountedPointer<CComponent> that is never assigned: retail zeroes it inline (0x005A0581 `mov [ebp-50h],edi ;
    //   mov [ebp-4Ch],edi`, right after sellActions' ctor 0x00429C15) and releases it at the epilogue (0x005A29D8 `lea ecx,[ebp-50h] ;
    //   call 0x004291DE`, just before sellActions); dropping it changes the frame.
    CCountedPointer<CComponent> unusedComponent;
    CManager* manager = CManager::GetInstance();
    CComponent* list = manager->CreateComponent("UI_TRADING_MENU", false);
    CViewport* viewport = static_cast<CViewport*>(list->FindChild("UI_SCROLLING_VIEWPORT_TEXT_AREA"));
    CDefPointer<const CUIMiscThingsDef> miscDef;
    long miscIndex = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CGameDefinitionManager::Get().GetDef(miscIndex, &miscDef);

    // ---- SELL ----
    CComponent* entry = list->FindChild("UI_TRADING_MENU_SELL_ENTRY");
    CCountedPointer<CComponent> description(manager->CreateComponent("UI_TRADE_SELL_DESC", false));
    entry->AddChild(description);
    viewport->AddFakeChild(description.Get());
    CList* goods = static_cast<CList*>(entry->FindChild("UI_TRADING_GOODS_LIST"));
    CCountedPointer<CComponent> sellTitle(manager->CreateComponent("UI_TRADE_SELL_TITLE", false));
    goods->AddNonScrollingChild(sellTitle);
    TotNumClothesToSell = TotNumWeaponsToSell = TotNumItemsToSell = 0;
    if (!sellItems.empty()) {
        std::map<CComponent*, long> branchCounts;
        for (std::vector<std::pair<long, long> >::const_iterator it = sellItems.begin(); it != sellItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndex(it->first, entry, type);
            std::map<CComponent*, long>::iterator found = branchCounts.find(branch);
            if (found == branchCounts.end())
                branchCounts[branch] = 1;
            else
                ++found->second;
        }
        for (std::map<CComponent*, long>::iterator b = branchCounts.begin(); b != branchCounts.end(); ++b) {
            CCountedPointer<CComponent> subListPtr(manager->CreateComponent("UI_SUB_LIST", false));
            CList* subList = static_cast<CList*>(subListPtr.Get());
            subList->SetName(CATEGORY_CHILD_SELL_LIST_STRING);
            CComponent* branch = b->first;
            branch->AddChild(subListPtr);
            subList->InitialiseOffsets(b->second);
            SellListsByCategory[branch] = subList;
        }
        NumSellableThings.clear();
        for (std::vector<std::pair<long, long> >::const_iterator it = sellItems.begin(); it != sellItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndex(it->first, entry, type);
            if (AddSellItemToList(it->first, it->second, SellListsByCategory.find(branch)->second, viewport, false)) {
                if (NumSellableThings.find(branch) == NumSellableThings.end())
                    NumSellableThings[branch].second = it->second;
                else
                    NumSellableThings[branch].second += it->second;
                switch (type) {
                case MENU_TYPE_CLOTHING: TotNumClothesToSell += it->second; break;
                case MENU_TYPE_WEAPONS: TotNumWeaponsToSell += it->second; break;
                case MENU_TYPE_ITEMS:   TotNumItemsToSell   += it->second; break;
                }
            }
        }
        std::map<CComponent*, std::pair<CWideString, long> >::iterator end = NumSellableThings.end();
        for (std::map<CComponent*, std::pair<CWideString, long> >::iterator s = NumSellableThings.begin(); s != end; ++s) {
            CText* text = static_cast<CText*>(s->first->FindFirstChildOfType(UI_TYPE_TEXT));
            CWideString value(text->GetValue());
            s->second.first = value;
            if (s->second.second > 0) {
                value += CTCInventoryStats::GetXString();
                value += GFIntToWideString(s->second.second);
            }
            text->SetValue(value, true, true);
        }
        {
            CText* text = static_cast<CText*>(entry->FindChild("UI_TRADING_CLOTHING_TEXT"));
            CWideString value(text->GetValue());
            value += CTCInventoryStats::GetXString();
            value += GFIntToWideString(TotNumClothesToSell);
            text->SetValue(value, true, true);
        }
        {
            CText* text = static_cast<CText*>(entry->FindChild("UI_TRADING_WEAPONS_TEXT"));
            CWideString value(text->GetValue());
            value += CTCInventoryStats::GetXString();
            value += GFIntToWideString(TotNumWeaponsToSell);
            text->SetValue(value, true, true);
        }
        {
            CText* text = static_cast<CText*>(entry->FindChild("UI_TRADING_ITEMS_TEXT"));
            CWideString value(text->GetValue());
            value += CTCInventoryStats::GetXString();
            value += GFIntToWideString(TotNumItemsToSell);
            text->SetValue(value, true, true);
        }
    }
    CWideString xString = CTCInventoryStats::GetXString();
    CWideString title = textBank.GetTextBySymbol("TEXT_GUI_MENU_SELL") + xString;
    title += GFIntToWideString(TotNumItemsToSell + TotNumClothesToSell + TotNumWeaponsToSell);
    static_cast<CText*>(entry->FindChild("UI_TRADING_SELL_TEXT"))->SetValue(title, true, true);
    CCountedPointer<CComponent> sellSubtitle(manager->CreateComponent("UI_ONE_OFF_SUBTITLE", false));
    CText* sellSubtitleText = static_cast<CText*>(sellSubtitle.Get());
    sellSubtitleText->SetName(SELL_SUBTITLE);
    sellSubtitleText->SetValue(title, true, true);
    entry->AddChild(sellSubtitle);
    CComponent* menu = entry->FindChild("UI_TRADING_GOODS_LIST");
    {
        std::vector<CCountedPointer<CComponent> >& entries = menu->GetChildren();
        for (long i = 0; i < (long)entries.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_SELL_DESC", false));
            entries[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
            sellSubtitle.Reset(manager->CreateComponent("UI_ONE_OFF_SUBTITLE", false));
            CText* subtitleTextComponent = static_cast<CText*>(sellSubtitle.Get());
            CWideString subtitleText;
            CCharString entryName = entries[i]->GetName();
            if (entryName == "UI_TRADING_MENU_CLOTHING_ENTRY") {
                subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_CLOTHING") + xString;
                subtitleText += GFIntToWideString(TotNumClothesToSell);
                sellSubtitle->SetName(CLOTHES_SUBTITLE);
            } else if (entryName == "UI_TRADING_MENU_WEAPONS_ENTRY") {
                subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_WEAPONS") + xString;
                subtitleText += GFIntToWideString(TotNumWeaponsToSell);
                sellSubtitle->SetName(WEAPONS_SUBTITLE);
            } else if (entryName == "UI_TRADING_MENU_ITEMS_ENTRY") {
                subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_ITEMS") + xString;
                subtitleText += GFIntToWideString(TotNumItemsToSell);
                sellSubtitle->SetName(ITEMS_SUBTITLE);
            }
            subtitleTextComponent->SetValue(subtitleText, true, true);
            entries[i]->AddChild(sellSubtitle);
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = menu->FindChild("UI_TRADING_CLOTHING_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_SELL_DESC", false));
            items[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = menu->FindChild("UI_TRADING_WEAPONS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_SELL_DESC", false));
            items[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = menu->FindChild("UI_TRADING_ITEMS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_SELL_DESC", false));
            items[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    ConstructSubtitles(menu, NumSellableThings);

    // ---- BUY ----
    entry = list->FindChild("UI_TRADING_MENU_BUY_ENTRY");
    description.Reset(manager->CreateComponent("UI_TRADE_BUY_DESC", false));
    entry->AddChild(description);
    viewport->AddFakeChild(description.Get());
    goods = static_cast<CList*>(entry->FindChild("UI_TRADING_GOODS_LIST"));
    CCountedPointer<CComponent> buyTitle(manager->CreateComponent("UI_TRADE_BUY_TITLE", false));
    goods->AddNonScrollingChild(buyTitle);
    TotNumClothesToBuy = TotNumWeaponsToBuy = TotNumItemsToBuy = 0;
    if (!buyItems.empty() || !NotInStock.empty()) {
        std::map<CComponent*, long> branchCounts;
        for (std::vector<std::pair<long, long> >::const_iterator it = buyItems.begin(); it != buyItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndex(it->first, entry, type);
            std::map<CComponent*, long>::iterator found = branchCounts.find(branch);
            if (found == branchCounts.end())
                branchCounts[branch] = 1;
            else
                ++found->second;
        }
        for (std::list<long>::iterator n = NotInStock.begin(); n != NotInStock.end(); ++n) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndex(*n, entry, type);
            std::map<CComponent*, long>::iterator found = branchCounts.find(branch);
            if (found == branchCounts.end())
                branchCounts[branch] = 1;
            else
                ++found->second;
        }
        for (std::map<CComponent*, long>::iterator b = branchCounts.begin(); b != branchCounts.end(); ++b) {
            CCountedPointer<CComponent> subListPtr(manager->CreateComponent("UI_SUB_LIST", false));
            CList* subList = static_cast<CList*>(subListPtr.Get());
            b->first->AddChild(subListPtr);
            subList->InitialiseOffsets(b->second);
            BuyListsByCategory[b->first] = subList;
        }
        NumBuyableThings.clear();
        for (std::vector<std::pair<long, long> >::const_iterator it = buyItems.begin(); it != buyItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndex(it->first, entry, type);
            if (AddBuyItemToList(it->first, it->second, BuyListsByCategory.find(branch)->second, viewport, false)) {
                if (NumBuyableThings.find(branch) == NumBuyableThings.end())
                    NumBuyableThings[branch].second = it->second;
                else
                    NumBuyableThings[branch].second += it->second;
                switch (type) {
                case MENU_TYPE_CLOTHING: TotNumClothesToBuy += it->second; break;
                case MENU_TYPE_WEAPONS: TotNumWeaponsToBuy += it->second; break;
                case MENU_TYPE_ITEMS:   TotNumItemsToBuy   += it->second; break;
                }
            }
        }
        std::map<CComponent*, std::pair<CWideString, long> >::iterator end = NumBuyableThings.end();
        for (std::map<CComponent*, std::pair<CWideString, long> >::iterator s = NumBuyableThings.begin(); s != end; ++s) {
            CText* text = static_cast<CText*>(s->first->FindFirstChildOfType(UI_TYPE_TEXT));
            CWideString value(text->GetValue());
            s->second.first = value;
            if (s->second.second > 0) {
                value += CTCInventoryStats::GetXString();
                value += GFIntToWideString(s->second.second);
            }
            text->SetValue(value, true, true);
        }
        {
            CText* text = static_cast<CText*>(entry->FindChild("UI_TRADING_CLOTHING_TEXT"));
            CWideString value(text->GetValue());
            value += CTCInventoryStats::GetXString();
            value += GFIntToWideString(TotNumClothesToBuy);
            text->SetValue(value, true, true);
        }
        {
            CText* text = static_cast<CText*>(entry->FindChild("UI_TRADING_WEAPONS_TEXT"));
            CWideString value(text->GetValue());
            value += CTCInventoryStats::GetXString();
            value += GFIntToWideString(TotNumWeaponsToBuy);
            text->SetValue(value, true, true);
        }
        {
            CText* text = static_cast<CText*>(entry->FindChild("UI_TRADING_ITEMS_TEXT"));
            CWideString value(text->GetValue());
            value += CTCInventoryStats::GetXString();
            value += GFIntToWideString(TotNumItemsToBuy);
            text->SetValue(value, true, true);
        }
        for (std::list<long>::iterator n = NotInStock.begin(); n != NotInStock.end(); ++n) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndex(*n, entry, type);
            AddBuyItemToList(*n, 0, BuyListsByCategory.find(branch)->second, viewport, false);
        }
    }
    title = textBank.GetTextBySymbol("TEXT_GUI_MENU_BUY") + xString;
    title += GFIntToWideString(TotNumWeaponsToBuy + TotNumItemsToBuy + TotNumClothesToBuy);
    static_cast<CText*>(entry->FindChild("UI_TRADING_BUY_TEXT"))->SetValue(title, true, true);
    CCountedPointer<CComponent> buySubtitle(manager->CreateComponent("UI_ONE_OFF_SUBTITLE", false));
    CText* subtitleTextBuy = static_cast<CText*>(buySubtitle.Get());
    buySubtitle->SetName(BUY_SUBTITLE);
    subtitleTextBuy->SetValue(title, true, true);
    entry->AddChild(buySubtitle);
    menu = entry->FindChild("UI_TRADING_GOODS_LIST");
    {
        std::vector<CCountedPointer<CComponent> >& entries = menu->GetChildren();
        for (long i = 0; i < (long)entries.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_BUY_DESC", false));
            entries[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
            buySubtitle.Reset(manager->CreateComponent("UI_ONE_OFF_SUBTITLE", false));
            subtitleTextBuy = static_cast<CText*>(buySubtitle.Get());
            CWideString subtitleText;
            CCharString entryName = entries[i]->GetName();
            if (entryName == "UI_TRADING_MENU_CLOTHING_ENTRY") {
                subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_CLOTHING") + xString;
                subtitleText += GFIntToWideString(TotNumClothesToBuy);
                buySubtitle->SetName(CLOTHES_SUBTITLE);
            } else if (entryName == "UI_TRADING_MENU_WEAPONS_ENTRY") {
                subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_WEAPONS") + xString;
                subtitleText += GFIntToWideString(TotNumWeaponsToBuy);
                buySubtitle->SetName(WEAPONS_SUBTITLE);
            } else if (entryName == "UI_TRADING_MENU_ITEMS_ENTRY") {
                subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_ITEMS") + xString;
                subtitleText += GFIntToWideString(TotNumItemsToBuy);
                buySubtitle->SetName(ITEMS_SUBTITLE);
            }
            subtitleTextBuy->SetValue(subtitleText, true, true);
            entries[i]->AddChild(buySubtitle);
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = menu->FindChild("UI_TRADING_CLOTHING_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_BUY_DESC", false));
            items[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = menu->FindChild("UI_TRADING_WEAPONS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_BUY_DESC", false));
            items[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = menu->FindChild("UI_TRADING_ITEMS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_BUY_DESC", false));
            items[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    ConstructSubtitles(menu, NumBuyableThings);

    // ---- WANTED ----
    CTCShop* shop = 0;
    GetBuildingThing()->GetTC(TCI_SHOP, &shop);
    std::vector<long> wantedItems = shop->GetWantedItemsList();
    entry = list->FindChild("UI_TRADING_MENU_WANTED_ENTRY");
    description.Reset(manager->CreateComponent("UI_TRADE_WANTED_DESC", false));
    entry->AddChild(description);
    viewport->AddFakeChild(description.Get());
    goods = static_cast<CList*>(entry->FindChild("UI_TRADING_GOODS_LIST"));
    CCountedPointer<CComponent> wantedTitle(manager->CreateComponent("UI_TRADE_WANTED_TITLE", false));
    goods->AddNonScrollingChild(wantedTitle);
    TotNumClothesWanted = TotNumWeaponsWanted = TotNumItemsWanted = 0;
    if (wantedItems.begin() != wantedItems.end()) {
        std::map<CComponent*, long> branchCounts;
        for (std::vector<long>::iterator it = wantedItems.begin(); it != wantedItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndex(*it, entry, type);
            std::map<CComponent*, long>::iterator found = branchCounts.find(branch);
            if (found == branchCounts.end())
                branchCounts[branch] = 1;
            else
                ++found->second;
        }
        for (std::map<CComponent*, long>::iterator b = branchCounts.begin(); b != branchCounts.end(); ++b) {
            CCountedPointer<CComponent> subListPtr(manager->CreateComponent("UI_SUB_LIST", false));
            CList* subList = static_cast<CList*>(subListPtr.Get());
            b->first->AddChild(subListPtr);
            subList->InitialiseOffsets(b->second);
            WantedListsByCategory[b->first] = subList;
        }
        NumWantedThings.clear();
        for (std::vector<long>::iterator it = wantedItems.begin(); it != wantedItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndex(*it, entry, type);
            AddWantedItemToList(*it, WantedListsByCategory.find(branch)->second, viewport);
            if (NumWantedThings.find(branch) == NumWantedThings.end())
                NumWantedThings[branch].second = 1;
            else
                ++NumWantedThings[branch].second;
            switch (type) {
            case MENU_TYPE_CLOTHING: ++TotNumClothesWanted; break;
            case MENU_TYPE_WEAPONS: ++TotNumWeaponsWanted; break;
            case MENU_TYPE_ITEMS:   ++TotNumItemsWanted;   break;
            }
        }
        std::map<CComponent*, std::pair<CWideString, long> >::iterator end = NumWantedThings.end();
        for (std::map<CComponent*, std::pair<CWideString, long> >::iterator s = NumWantedThings.begin(); s != end; ++s) {
            CText* text = static_cast<CText*>(s->first->FindFirstChildOfType(UI_TYPE_TEXT));
            CWideString value(text->GetValue());
            s->second.first = value;
            if (s->second.second > 0) {
                value += CTCInventoryStats::GetXString();
                value += GFIntToWideString(s->second.second);
            }
            text->SetValue(value, true, true);
        }
        {
            CText* text = static_cast<CText*>(entry->FindChild("UI_TRADING_CLOTHING_TEXT"));
            CWideString value(text->GetValue());
            value += CTCInventoryStats::GetXString();
            value += GFIntToWideString(TotNumClothesWanted);
            text->SetValue(value, true, true);
        }
        {
            CText* text = static_cast<CText*>(entry->FindChild("UI_TRADING_WEAPONS_TEXT"));
            CWideString value(text->GetValue());
            value += CTCInventoryStats::GetXString();
            value += GFIntToWideString(TotNumWeaponsWanted);
            text->SetValue(value, true, true);
        }
        {
            CText* text = static_cast<CText*>(entry->FindChild("UI_TRADING_ITEMS_TEXT"));
            CWideString value(text->GetValue());
            value += CTCInventoryStats::GetXString();
            value += GFIntToWideString(TotNumItemsWanted);
            text->SetValue(value, true, true);
        }
    }
    title = textBank.GetTextBySymbol("TEXT_GUI_MENU_WANTED") + CTCInventoryStats::GetXString();
    title += GFIntToWideString(TotNumWeaponsWanted + TotNumItemsWanted + TotNumClothesWanted);
    static_cast<CText*>(entry->FindChild("UI_TRADING_WANTED_TEXT"))->SetValue(title, true, true);
    CCountedPointer<CComponent> wantedSubtitle(manager->CreateComponent("UI_ONE_OFF_SUBTITLE", false));
    CText* subtitleTextWanted = static_cast<CText*>(wantedSubtitle.Get());
    subtitleTextWanted->SetName(WANTED_SUBTITLE);
    subtitleTextWanted->SetValue(title, true, true);
    entry->AddChild(wantedSubtitle);
    menu = entry->FindChild("UI_TRADING_GOODS_LIST");
    {
        std::vector<CCountedPointer<CComponent> >& entries = menu->GetChildren();
        for (long i = 0; i < (long)entries.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_WANTED_DESC", false));
            entries[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
            wantedSubtitle.Reset(manager->CreateComponent("UI_ONE_OFF_SUBTITLE", false));
            subtitleTextWanted = static_cast<CText*>(wantedSubtitle.Get());
            CWideString subtitleText;
            CCharString entryName = entries[i]->GetName();
            if (entryName == "UI_TRADING_MENU_CLOTHING_ENTRY") {
                subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_CLOTHING") + xString;
                subtitleText += GFIntToWideString(TotNumClothesWanted);
                wantedSubtitle->SetName(CLOTHES_SUBTITLE);
            } else if (entryName == "UI_TRADING_MENU_WEAPONS_ENTRY") {
                subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_WEAPONS") + xString;
                subtitleText += GFIntToWideString(TotNumWeaponsWanted);
                wantedSubtitle->SetName(WEAPONS_SUBTITLE);
            } else if (entryName == "UI_TRADING_MENU_ITEMS_ENTRY") {
                subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_ITEMS") + xString;
                subtitleText += GFIntToWideString(TotNumItemsWanted);
                wantedSubtitle->SetName(ITEMS_SUBTITLE);
            }
            subtitleTextWanted->SetValue(subtitleText, true, true);
            entries[i]->AddChild(wantedSubtitle);
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = menu->FindChild("UI_TRADING_CLOTHING_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_WANTED_DESC", false));
            items[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = menu->FindChild("UI_TRADING_WEAPONS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_WANTED_DESC", false));
            items[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = menu->FindChild("UI_TRADING_ITEMS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            description.Reset(manager->CreateComponent("UI_TRADE_WANTED_DESC", false));
            items[i]->AddChild(description);
            viewport->AddFakeChild(description.Get());
        }
    }
    ConstructSubtitles(menu, NumWantedThings);

    // the hero's gold
    CComponent* gold = list->FindChild("UI_GOLD_AMOUNT_TRADE_SCREEN");
    if (gold) {
        const CTCHeroStats* heroStats = 0;
        CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature()->PeekTC(TCI_HERO_STATS, &heroStats);
        static_cast<CText*>(gold)->SetValue(GFIntToWideString(heroStats->GetMoney()), true, true);
    }
    // the trading screen's title: the shop's own name when the text bank has it, else "Trade"
    CComponent* screen = list->FindChild("UI_TRADING_MENU_SCREEN");
    if (screen) {
        CCountedPointer<CComponent> screenTitle(CManager::GetInstance()->CreateComponent("UI_TITLE_NEW", false));
        CCountedPointer<CText> screenTitleText;
        CWideString titleText = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_TRADE");
        if (shop->GetName() > 0) {
            bool haveName = CMainGameComponent::Get()->GetTextBank().EntryExists(shop->GetName())
                         && CMainGameComponent::Get()->GetTextBank().GetTextInfo(shop->GetName()) != 0
                         && !CMainGameComponent::Get()->GetTextBank().GetPTextEntry(shop->GetName(), true).IsNull();
            if (haveName)
                titleText = CMainGameComponent::Get()->GetTextBank().GetPTextEntry(shop->GetName(), true)->GetText();
        }
        screenTitleText.SetStaticCast(screenTitle);
        screenTitleText->SetValue(titleText, true, true);
        screen->AddChildDynamically(screenTitle);
    }
    static_cast<CList*>(list)->SetDefaultChild(0L);
    return list;
}

// 0x005A94BD, line 1456: opens the trade screen for the pad: fades three sound groups out, stops the drawing of the 3D scene, collects what the hero can sell
//   and what the shop sells, drops what this kind of shop does not deal in, and builds the list of a barber, a tattooist, a vendor of titles or a normal shop.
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
    GetBuildingThing()->GetTC(&ptc_shop);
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
            for (std::vector<std::pair<long, long> >::iterator it = all_items.begin(); it != all_items.end(); ) {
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
            for (std::vector<std::pair<long, long> >::iterator it = all_items.begin(); it != all_items.end(); ) {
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
            for (std::vector<std::pair<long, long> >::iterator it = buyable.begin(); it != buyable.end(); ) {
                if (CTCInventoryItem::GetTattooCardDef(it->first).Get() || CTCInventoryItem::GetHairCardDef(it->first).Get())
                    it = buyable.erase(it);
                else
                    ++it;
            }
            for (std::vector<std::pair<long, long> >::iterator it = sellable.begin(); it != sellable.end(); ) {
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

// 0x0059C6B0, line 1650: adds `count` items of a type to the category of the current trade type; false when there is no such category.
// Shape: This function and the next three keep `this` in edx across the call of GetCategoryIndexForTradeType: VC7.1 knows from the body in this file that it
//   changes only eax and ecx.
bool CTCInventoryTrade::AddItemOfTypeToInventory(long itemType, long count)
{
    NInventory::CCategory* category = GetCategoryWithIndex(GetCategoryIndexForTradeType());
    if (category)
        return category->AddItem(itemType, false, -1, count);
    return false;
}

// 0x005A30A1, line 1735: fills `result` with what the shop sells. Cards and titles that the hero owns and that this kind of shop deals in count as in stock and
//   go into SpecialItemsToDelete; a normal item that is sold out goes to NotInStock.
// Shape: The order of the else-if chain and the one store in each arm are Fable.exe's: each store has its own call of operator[].
void CTCInventoryTrade::InitialiseBuyableItems(std::vector<std::pair<long, long> >& result)
{
    SpecialItemsToDelete.clear();
    long num_items_added = 0;
    CategoryIdent = NInventory::INVENTORY_CATEGORY_IDENTIFIER_TRADE_BUY;
    CTCShop* ptc_shop = 0;
    GetBuildingThing()->GetTC(&ptc_shop);
    std::map<long, long> InventoryTradeThingsBuy = ptc_shop->GetStockList();
    const CThingPlayerCreature* pplayer =
        CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    const CTCInventory* ptc_inventory = 0;
    pplayer->PeekTC(&ptc_inventory);
    std::vector<std::pair<long, long> > items;
    ptc_inventory->GetAllItems(items);
    for (long i = 0; i < items.size(); ++i) {
        long item_def_index = items[i].first;
        CDefPointer<const CThingBaseDef> pbase_def;
        GetDefinitionManager().GetDef(item_def_index, &pbase_def);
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
    for (std::map<long,long>::const_iterator it = InventoryTradeThingsBuy.begin(); it != InventoryTradeThingsBuy.end(); ++it) {
        long thing_def_index = it->first;
        long number_of_items_to_add = it->second;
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

// 0x0059C6DD, line 1887: adds a thing to the category of the current trade type, with the selected flag and the price; true on success. add_quick_access and
//   silent are not used.
bool CTCInventoryTrade::AddItemToInventory(CThing& item, bool add_selected, bool add_quick_access, long price_bought_for, bool silent)
{
    NInventory::CCategory* pcategory = GetCategoryWithIndex(GetCategoryIndexForTradeType());
    if (pcategory && pcategory->AddItem(item, add_selected, price_bought_for))
        return true;
    return false;
}

// 0x0059C710, line 1907: adds `count` items of a type to the category of the current trade type, with the selected flag and the price; true on success.
//   add_quick_access and silent are not used.
bool CTCInventoryTrade::AddItemToInventory(long itemDefIndex, long count, bool add_selected, bool add_quick_access, long price_bought_for, bool silent)
{
    NInventory::CCategory* pcategory = GetCategoryWithIndex(GetCategoryIndexForTradeType());
    if (pcategory && pcategory->AddItem(itemDefIndex, add_selected, price_bought_for, count))
        return true;
    return false;
}

// 0x0059C747, line 1927: removes `count` items of a type from the category of the current trade type, if there is one.
void CTCInventoryTrade::RemoveItemFromInventory(long itemDefIndex, long count)
{
    NInventory::CCategory* pcategory = GetCategoryWithIndex(GetCategoryIndexForTradeType());
    if (pcategory)
        pcategory->RemoveItem(itemDefIndex, count);
}

// 0x0059B6F4, line 1942: the category index that belongs to CategoryIdent in the table of two (0x0137CCDC), else -1.
long CTCInventoryTrade::GetCategoryIndexForTradeType()
{
    long ident = CategoryIdent;
    for (long i = 0; i < 2; ++i) {
        if (g_TradeTypeCategories[i].Ident == ident)
            return g_TradeTypeCategories[i].CategoryIndex;
    }
    return -1;
}

// 0x0059D9AD, line 1956: empties both trade categories, first the sell category, then the buy category.
void CTCInventoryTrade::ResetInventoryTradeItems()
{
    RemoveAllItemsFromCategory(NInventory::INVENTORY_CATEGORY_IDENTIFIER_TRADE_SELL);
    RemoveAllItemsFromCategory(NInventory::INVENTORY_CATEGORY_IDENTIFIER_TRADE_BUY);
}

// 0x005A3436, line 2161: sells the highlighted item: the shop buys it at its current buy price, the hero is paid, the item leaves the inventory. Then the trade
//   lists are built again, also when nothing was highlighted.
void CTCInventoryTrade::SellHighlightedItem()
{
    CategoryIdent = NInventory::INVENTORY_CATEGORY_IDENTIFIER_TRADE_SELL;
    NInventory::CCategory* category = GetSelectedCategory();
    if (category) {
        long item = category->GetItemInSlotWithIndex(category->GetHighlightedItemIndex());
        if (item > 0) {
            CTCShop* shop = 0;
            GetBuildingThing()->GetTC(TCI_SHOP, &shop);
            long price = shop->GetCurrentBuyPrice(item, 1);
            shop->BuyItem(item);
            CThingPlayerCreature* hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
            CTCHeroStats* stats = 0;
            hero->GetTC(TCI_HERO_STATS, &stats);
            stats->AddMoney(price, true);
            RemoveItemFromInventory(item, 1);
        }
    }
    ResetInventoryTradeItems();
    std::vector<std::pair<long, long> > buyable;
    InitialiseBuyableItems(buyable);
    InitialiseSellableItems();
    ResetInventoryAnim(GetHighlightedItem());
    SetNumberOfSelectedItemOwned(GetHighlightedItem());
}

// 0x005A3581, line 2215: buys the highlighted item when the hero can pay for it and has room for it, then builds the trade lists again.
void CTCInventoryTrade::BuyHighlightedItem()
{
    NInventory::CCategory* category = GetSelectedCategory();
    if (category) {
        long item = category->GetItemInSlotWithIndex(category->GetHighlightedItemIndex());
        if (item > 0) {
            CThing* owner = GetBuildingThing();
            CTCShop* shop = 0;
            owner->GetTC(TCI_SHOP, &shop);
            long price = shop->GetCurrentSellPrice(item, 1);
            CThingPlayerCreature* hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
            CTCHeroStats* stats = 0;
            hero->GetTC(TCI_HERO_STATS, &stats);
            if (stats->GetMoney() >= price) {
                NInventory::CTCInventoryBase* inventory = 0;
                hero->GetTC(CTCInventoryItem::GetInventoryType(item), &inventory);
                if (inventory->IsSpaceInInventoryForItem(item)) {
                    shop->SellItem(item);
                    stats->AddMoney(-price, true);
                    inventory->AddItemToInventory(item, 1, false, true, price, false);
                    ResetInventoryTradeItems();
                    std::vector<std::pair<long, long> > buyable;
                    InitialiseBuyableItems(buyable);
                    InitialiseSellableItems();
                    ResetInventoryAnim(GetHighlightedItem());
                }
                SetNumberOfSelectedItemOwned(GetHighlightedItem());
            }
        }
    }
}

// 0x005AECC0, line 2360: sells `count` of the item behind an entry of the sell list (pad): the entry, its branch and the totals go down, the shop buys, the
//   hero is paid, entries that the hero can pay for now can be chosen again, and the item joins the buy side.
void CTCInventoryTrade::SellItem(NUISystem::CComponent* item, long count)
{
    const NGameText::CDataBank& text_bank = CMainGameComponent::Get()->GetTextBank();
    std::pair<long, long>& sell_entry = ItemsToSell[item];
    long def_index = sell_entry.first;
    CWideString x_string = CTCInventoryStats::GetXString();
    sell_entry.second -= count;
    NUISystem::CComponent* sell_menu = Components[0]->FindChild(CCharString("UI_TRADING_MENU_SELL_ENTRY"));
    EItem_Menu_Type menu_type;
    NUISystem::CComponent* branch = GetMenuBranchFromDefIndex(def_index, sell_menu, menu_type);
    NumSellableThings[branch].second -= count;
    NUISystem::CComponent* branch_text = branch->FindFirstChildOfType(NUISystem::UI_TYPE_TEXT);
    CWideString subtitle(NumSellableThings[branch].first);
    if (NumSellableThings[branch].second > 0) {
        subtitle += CTCInventoryStats::GetXString();
        subtitle += GFIntToWideString(NumSellableThings[branch].second);
    }
    static_cast<NUISystem::CText*>(branch_text)->SetValue(subtitle, true, true);
    RefreshSubtitles(sell_menu->FindChild(CCharString("UI_TRADING_GOODS_LIST")), NumSellableThings);

    CWideString text;
    CCharString amount_name;
    NUISystem::CComponent* category_text;
    long category_total;
    switch (menu_type) {
    case MENU_TYPE_CLOTHING:
        category_text = sell_menu->FindChild(CCharString("UI_TRADING_CLOTHING_TEXT"));
        category_total = TotNumClothesToSell -= count;
        text = text_bank.GetTextBySymbol("TEXT_GUI_MENU_CLOTHING") + x_string;
        amount_name = CLOTHES_SUBTITLE;
        break;
    case MENU_TYPE_WEAPONS:
        category_text = sell_menu->FindChild(CCharString("UI_TRADING_WEAPONS_TEXT"));
        category_total = TotNumWeaponsToSell -= count;
        text = text_bank.GetTextBySymbol("TEXT_GUI_MENU_WEAPONS") + x_string;
        amount_name = WEAPONS_SUBTITLE;
        break;
    case MENU_TYPE_ITEMS:
        category_text = sell_menu->FindChild(CCharString("UI_TRADING_ITEMS_TEXT"));
        category_total = TotNumItemsToSell -= count;
        text = text_bank.GetTextBySymbol("TEXT_GUI_MENU_ITEMS") + x_string;
        amount_name = ITEMS_SUBTITLE;
        break;
    default:
        goto totals;
    }
    if (category_text != 0) {
        text += GFIntToWideString(category_total);
        static_cast<NUISystem::CText*>(category_text)->SetValue(text, true, true);
        static_cast<NUISystem::CText*>(sell_menu->FindChild(amount_name))->SetValue(text, true, true);
    }
totals:
    text = text_bank.GetTextBySymbol("TEXT_GUI_MENU_SELL") + x_string;
    text += GFIntToWideString(TotNumItemsToSell + TotNumWeaponsToSell + TotNumClothesToSell);
    static_cast<NUISystem::CText*>(sell_menu->FindChild(CCharString("UI_TRADING_SELL_TEXT")))->SetValue(text, true, true);
    static_cast<NUISystem::CText*>(sell_menu->FindChild(SELL_SUBTITLE))->SetValue(text, true, true);

    NUISystem::CViewport* text_area = (NUISystem::CViewport*)Components[0]->FindChild(CCharString("UI_SCROLLING_VIEWPORT_TEXT_AREA"));
    if (sell_entry.second == 0) {
        NUISystem::CDeletion deletion;
        deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
        item->SetDeletion(deletion);
        ItemsToSell.erase(item);
        if (NumSellableThings[branch].second <= 0) {
            branch->MakeUnavailableDynamically();
            NUISystem::CComponent* arrow = branch->FindChild(CCharString("UI_SELECTION_ARROW_RIGHT"));
            if (arrow != 0) {
                NUISystem::CDeletion arrow_deletion;
                arrow_deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
                arrow->SetDeletion(arrow_deletion);
            }
            SellListsByCategory.erase(branch);
        }
    } else
        RefreshNameAndTitle(item, def_index, sell_entry.second);

    {
    CTCShop* shop = 0;
    CThingPlayerCreature* hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCHeroStats* hero_stats = 0;
    GetBuildingThing()->GetTC(TCI_SHOP, &shop);
    hero->GetTC(TCI_HERO_STATS, &hero_stats);
    long price = shop->GetCurrentBuyPrice(def_index, count);
    for (long i = 0; i < count; ++i)
        shop->BuyItem(def_index);
    hero_stats->AddMoney(price, true);
    NInventory::CTCInventoryBase* inventory = 0;
    hero->GetTC((ETCInterfaceType)CTCInventoryItem::GetInventoryType(def_index), &inventory);
    inventory->RemoveItemFromInventory(def_index, count);

    for (CComponentPairMap::iterator it = ItemsToBuy.begin(); it != ItemsToBuy.end(); ++it) {
        if ((*it).second.second > 0) {
            const NInventory::CTCInventoryBase* inventory = 0;
            hero->PeekTC((ETCInterfaceType)CTCInventoryItem::GetInventoryType((*it).second.first), &inventory);
            if ((*it).first->FindChild(CCharString("UI_LIST_BUY_ACTIONS")) == 0
                && shop->GetCurrentSellPrice((*it).second.first, 1) <= hero_stats->GetMoney()
                && (IsSpecialCase((*it).second.first) || inventory->IsSpaceInInventoryForItem((*it).second.first))) {
                (*it).first->MakeAvailableDynamically();
                CCountedPointer<NUISystem::CComponent> arrow(
                    NUISystem::CManager::GetInstance()->CreateComponent("UI_SELECTION_ARROW_RIGHT", false));
                (*it).first->AddChildDynamically(arrow);
            }
        }
    }

    EItem_Menu_Type buy_type;
    NUISystem::CComponent* buy_menu = Components[0]->FindChild(CCharString("UI_TRADING_MENU_BUY_ENTRY"));
    NUISystem::CComponent* buy_branch = GetMenuBranchFromDefIndex(def_index, buy_menu, buy_type);
    CComponentPairMap::iterator buy_it;
    for (buy_it = ItemsToBuy.begin(); buy_it != ItemsToBuy.end(); ++buy_it) {
        if (def_index == (*buy_it).second.first) {
            long old_count = (*buy_it).second.second;
            (*buy_it).second.second += count;
            if (old_count == 0) {
                (*buy_it).first->MakeAvailableDynamically();
                CCountedPointer<NUISystem::CComponent> arrow(
                    NUISystem::CManager::GetInstance()->CreateComponent("UI_SELECTION_ARROW_RIGHT", false));
                (*buy_it).first->AddChildDynamically(arrow);
            }
            RefreshNameAndTitle((*buy_it).first, (*buy_it).second.first, (*buy_it).second.second);
            goto refresh;
        }
    }
    {
        CComponentListMap::iterator list_it = BuyListsByCategory.find(buy_branch);
        if (list_it != BuyListsByCategory.end())
            AddBuyItemToList(def_index, count, (*list_it).second, text_area, true);
        else {
            CCountedPointer<NUISystem::CComponent> sub_list(
                NUISystem::CManager::GetInstance()->CreateComponent("UI_SUB_LIST", false));
            NUISystem::CComponent* list = sub_list.Data;
            static_cast<NUISystem::CList*>(list)->InitialiseOffsets(1);
            AddBuyItemToList(def_index, count, (NUISystem::CList*)list, text_area, false);
            buy_branch->AddChildDynamically(sub_list);
            BuyListsByCategory[buy_branch] = (NUISystem::CList*)list;
        }
    }
refresh:
    UpdateBuyActionsList();
    UpdateSellActionsList();
    RefreshDescriptions();
    RefreshBuyPossibilityNumbers();
    NUISystem::CComponent* gold = Components[0]->FindChild(CCharString("UI_GOLD_AMOUNT_TRADE_SCREEN"));
    if (gold != 0)
        static_cast<NUISystem::CText*>(gold)->SetValue(GFIntToWideString(hero_stats->GetMoney()), true, true);
    RefreshEntriesAmountsAndAvailabilities(Components[0]->FindChild(CCharString("UI_TRADING_MENU_BUY_ENTRY")), BuyListsByCategory);
    RefreshEntriesAmountsAndAvailabilities(Components[0]->FindChild(CCharString("UI_TRADING_MENU_SELL_ENTRY")), SellListsByCategory);
    NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
    }
}

// 0x005AF64E, line 2636: buys `count` of the item behind an entry of the buy list (pad): a tattoo or hair card is applied, a title is given to the hero,
//   anything else goes into the inventory and, if it can be sold again, joins the sell side. The stock of a normal item goes down, a special item never runs
//   out.
// Shape: The two card definitions come first, then the copy of the definition's number, the shop and the hero's numbers, the definition of the item and, only
//   when it is needed, its title. The three arms for clothing, weapons and items are written out; VC7.1 joins their ends. The record of the item in ItemsToSell
//   is searched by a loop with a flag and a break. The sub list of the branch is declared in the `if`.
void CTCInventoryTrade::BuyItem(CComponent* entry, long count)
{
    const CDataBank& textBank = CMainGameComponent::Get()->GetTextBank();
    CWideString xString = CTCInventoryStats::GetXString();
    std::pair<long, long>& buyRecord = ItemsToBuy[entry];
    if (!IsSpecialCase(buyRecord.first))
        buyRecord.second -= count;                                   // a special item never runs out
    CComponent* textArea = Components[0]->FindChild("UI_SCROLLING_VIEWPORT_TEXT_AREA");
    RefreshNameAndTitle(entry, buyRecord.first, buyRecord.second);

    // the entry's selection arrow goes when the shop has none left, or the hero can hold no more of a normal item
    CThingPlayerCreature* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    NInventory::CTCInventoryBase* inventory = 0;
    ETCInterfaceType inventoryType = CTCInventoryItem::GetInventoryType(buyRecord.first);
    hero->GetTC(inventoryType, &inventory);
    if (buyRecord.second == 0 || (!inventory->IsSpaceInInventoryForItem(buyRecord.first) && !IsSpecialCase(buyRecord.first))) {
        entry->MakeUnavailableDynamically();
        CComponent* arrow = entry->FindChild("UI_SELECTION_ARROW_RIGHT");
        if (arrow) {
            CDeletion deletion;
            deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
            arrow->SetDeletion(deletion);
        }
    }

    // the purchase: the hero pays for a card, a title or a normal item, and the item takes effect by kind
    CDefPointer<const CTattooDef> tattooCardDef = CTCInventoryItem::GetTattooCardDef(buyRecord.first);
    CDefPointer<const CHairCardDef> hairCardDef = CTCInventoryItem::GetHairCardDef(buyRecord.first);
    long itemDefIndex = buyRecord.first;
    CTCShop* shop = 0;
    CTCHeroStats* heroStats = 0;
    GetBuildingThing()->GetTC(TCI_SHOP, &shop);
    long price = shop->GetCurrentSellPrice(itemDefIndex, count);
    hero->GetTC(TCI_HERO_STATS, &heroStats);
    CDefPointer<const CThingBaseDef> itemDef;
    GetDefinitionManager().GetDef(itemDefIndex, &itemDef);
    CDefPointer<const CHeroTitleDef> titleDef;
    if (!tattooCardDef.IsNull() || !hairCardDef.IsNull() || itemDef->GetSubDef(&titleDef))
        heroStats->AddMoney(-price, true);
    if (!tattooCardDef.IsNull()) {
        ApplyTattooCard(itemDefIndex);
        RefreshBuyPossibility();
    } else if (!hairCardDef.IsNull()) {
        CWideString description = CTCInventoryItem::GetDescription(itemDefIndex);
        ApplyHairCard(*hairCardDef);
        RefreshBuyPossibility();
    } else if (itemDef->GetSubDef(&titleDef)) {
        CTCHero* heroComponent;
        if (ParentThing->GetTC(TCI_HERO, &heroComponent)) {
            heroComponent->SetTitle(itemDefIndex);
            RefreshBuyPossibility();
        }
    } else {
        // a normal item: the shop sells `count`, the hero pays, and the items go into the hero's category inventory
        for (long i = 0; i < count; ++i)
            shop->SellItem(itemDefIndex);
        heroStats->AddMoney(-price, true);
        if (CTCInventoryItem::IsWeapon(itemDefIndex)) {
            CTCHero* heroComponent;
            if (hero->GetTC(TCI_HERO, &heroComponent)) {
                if (!heroComponent->WeaponsUsable)
                    WarningNeeded = true;                            // the hero cannot wield weapons yet
            }
        }
        inventory->AddItemToInventory(itemDefIndex, count, false, true, price / count, false);
        RefreshBuyPossibility();
        if (CTCInventoryItem::IsSellable(itemDefIndex)) {
            // the bought item joins the sell side: its category branch's count, the per-type total and subtitles
            CComponent* sellEntry = Components[0]->FindChild("UI_TRADING_MENU_SELL_ENTRY");
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndex(itemDefIndex, sellEntry, type);
            CComponent* branchText = branch->FindFirstChildOfType(UI_TYPE_TEXT);
            CWideString totalText;
            CCharString subtitleName;
            CComponent* text = 0;
            long total = 0;
            switch (type) {
            case MENU_TYPE_ITEMS:
                text = sellEntry->FindChild("UI_TRADING_ITEMS_TEXT");
                total = (TotNumItemsToSell += count);
                totalText = textBank.GetTextBySymbol("TEXT_GUI_MENU_ITEMS") + xString;
                subtitleName = ITEMS_SUBTITLE;
                break;
            case MENU_TYPE_WEAPONS:
                text = sellEntry->FindChild("UI_TRADING_WEAPONS_TEXT");
                total = (TotNumWeaponsToSell += count);
                totalText = textBank.GetTextBySymbol("TEXT_GUI_MENU_WEAPONS") + xString;
                subtitleName = WEAPONS_SUBTITLE;
                break;
            case MENU_TYPE_CLOTHING:
                text = sellEntry->FindChild("UI_TRADING_CLOTHING_TEXT");
                total = (TotNumClothesToSell += count);
                totalText = textBank.GetTextBySymbol("TEXT_GUI_MENU_CLOTHING") + xString;
                subtitleName = CLOTHES_SUBTITLE;
                break;
            }
            if (text) {
                totalText += GFIntToWideString(total);
                static_cast<CText*>(text)->SetValue(totalText, true, true);
                static_cast<CText*>(sellEntry->FindChild(subtitleName))->SetValue(totalText, true, true);
            }

            // the overall "Sell x N" total on the sell menu entry and its subtitle
            totalText = textBank.GetTextBySymbol("TEXT_GUI_MENU_SELL") + xString;
            totalText += GFIntToWideString(TotNumItemsToSell + TotNumWeaponsToSell + TotNumClothesToSell);
            static_cast<CText*>(sellEntry->FindChild("UI_TRADING_SELL_TEXT"))->SetValue(totalText, true, true);
            static_cast<CText*>(sellEntry->FindChild(SELL_SUBTITLE))->SetValue(totalText, true, true);

            // the hero's sell record of this item, if one is still in stock: the existing entry grows by the amount bought
            bool found = false;
            for (std::map<CComponent*, std::pair<long, long> >::iterator it = ItemsToSell.begin(); it != ItemsToSell.end(); ++it) {
                if (it->second.second > 0 && itemDefIndex == it->second.first) {
                    // the existing entry grows by the amount bought
                    it->second.second += count;
                    RefreshNameAndTitle(it->first, itemDefIndex, it->second.second);
                    NumSellableThings[branch].second += count;
                    CWideString subtitle(NumSellableThings[branch].first);
                    if (NumSellableThings[branch].second != 0) {
                        subtitle += CTCInventoryStats::GetXString();
                        subtitle += GFIntToWideString(NumSellableThings[branch].second);
                    }
                    static_cast<CText*>(branchText)->SetValue(subtitle, true, true);
                    found = true;
                    break;
                }
            }
            if (!found) {
                // a new entry under its category branch: the branch's subtitle record, then the entry in the branch's sell list
                if (NumSellableThings.find(branch) == NumSellableThings.end()) {
                    NumSellableThings[branch].first = static_cast<CText*>(branchText)->GetValue();
                    NumSellableThings[branch].second = count;
                } else {
                    NumSellableThings[branch].second += count;
                }
                CWideString subtitle(NumSellableThings[branch].first);
                if (NumSellableThings[branch].second != 0) {
                    subtitle += CTCInventoryStats::GetXString();
                    subtitle += GFIntToWideString(NumSellableThings[branch].second);
                }
                static_cast<CText*>(branchText)->SetValue(subtitle, true, true);
                RefreshSubtitles(sellEntry->FindChild("UI_TRADING_GOODS_LIST"), NumSellableThings);
                std::map<CComponent*, CList*>::iterator listIt = SellListsByCategory.find(branch);
                if (listIt != SellListsByCategory.end()) {
                    AddSellItemToList(itemDefIndex, count, listIt->second, static_cast<CViewport*>(textArea), true);
                } else {
                    CList* list;
                    if (CComponent* existingList = branch->FindChild(CATEGORY_CHILD_SELL_LIST_STRING)) {
                        list = static_cast<CList*>(existingList);
                        AddSellItemToList(itemDefIndex, count, list, static_cast<CViewport*>(textArea), true);
                    } else {
                        // the branch's first sellable item: a sub-list of its own under the branch
                        CCountedPointer<CComponent> newList(CManager::GetInstance()->CreateComponent("UI_SUB_LIST", false));
                        list = static_cast<CList*>(newList.Data);
                        list->SetName(CATEGORY_CHILD_SELL_LIST_STRING);
                        list->InitialiseOffsets(1);
                        AddSellItemToList(itemDefIndex, count, list, static_cast<CViewport*>(textArea), false);
                        branch->AddChildDynamically(newList);
                    }
                    SellListsByCategory[branch] = list;
                }
                branch->MakeAvailableDynamically();
            }
        }
    }

    // a special item: the other affordable, not-yet-owned specials get their selection arrows back
    if (IsSpecialCase(itemDefIndex)) {
        for (std::map<CComponent*, std::pair<long, long> >::iterator it = ItemsToBuy.begin(); it != ItemsToBuy.end(); ++it) {
            if (it->second.second > 0
                && it->first->FindChild("UI_LIST_BUY_ACTIONS") == 0
                && shop->GetCurrentSellPrice(it->second.first, 1) <= heroStats->GetMoney()
                && !AlreadyHaveSpecial(it->second.first)
                && it->first->FindChild("UI_SELECTION_ARROW_RIGHT") == 0) {
                it->first->MakeAvailableDynamically();
                CCountedPointer<CComponent> arrow(CManager::GetInstance()->CreateComponent("UI_SELECTION_ARROW_RIGHT", false));
                it->first->AddChildDynamically(arrow);
            }
        }
    }

    RefreshDescriptions();
    UpdateBuyActionsList();
    UpdateSellActionsList();
    CComponent* goldText = Components[0]->FindChild("UI_GOLD_AMOUNT_TRADE_SCREEN");
    if (goldText)
        static_cast<CText*>(goldText)->SetValue(GFIntToWideString(heroStats->GetMoney()), true, true);
    if (!shop->IsTitleShop() && !shop->IsTattooShop() && !shop->IsBarberShop()) {
        RefreshEntriesAmountsAndAvailabilities(Components[0]->FindChild("UI_TRADING_MENU_BUY_ENTRY"), BuyListsByCategory);
        RefreshEntriesAmountsAndAvailabilities(Components[0]->FindChild("UI_TRADING_MENU_SELL_ENTRY"), SellListsByCategory);
    }
    CManager::GetInstance()->SetEvent(UI_EVENT_BACK);
}

// 0x0059B79A, line 3426: the branch of the trade menu (pad) that an item belongs to by its inventory category, and in `type` whether that is clothing, weapons
//   or items.
// Shape: Every arm asks for its own branch and then stores the type. The name is built straight in the argument's place, because CCharString declares its copy
//   constructor. The twelve look-ups are all done; four of their numbers are not used. Callers know from this body that it only writes `type`.
CComponent* CTCInventoryTrade::GetMenuBranchFromDefIndex(long itemDefIndex, CComponent* menu, EItem_Menu_Type& type)
{
    long melee, ranged, headwear, torso, gloves, legwear, footwear, suits;
    { CCharString name("INVENTORY_CATEGORY_FOOD", -1); CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_MELEE_WEAPONS", -1); melee = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_RANGED_WEAPONS", -1); ranged = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_HEADWEAR", -1); headwear = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_TORSO_WEAR", -1); torso = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_GLOVES", -1); gloves = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_LEGWEAR", -1); legwear = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_FOOTWEAR", -1); footwear = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_CLOTHES_SUITS", -1); suits = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_GIFTS", -1); CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_TROPHIES", -1); CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }
    { CCharString name("INVENTORY_CATEGORY_POTIONS", -1); CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name); }

    CComponent* branch;
    long category = CTCInventoryItem::GetInventoryCategory(itemDefIndex);
    if (category == melee) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_MELEE_ENTRY", -1));
        type = MENU_TYPE_WEAPONS;
    } else if (category == ranged) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_RANGED_ENTRY", -1));
        type = MENU_TYPE_WEAPONS;
    } else if (category == headwear) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_HEAD_ENTRY", -1));
        type = MENU_TYPE_CLOTHING;
    } else if (category == torso) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_TORSO_ENTRY", -1));
        type = MENU_TYPE_CLOTHING;
    } else if (category == gloves) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_HANDS_ENTRY", -1));
        type = MENU_TYPE_CLOTHING;
    } else if (category == legwear) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_LEGS_ENTRY", -1));
        type = MENU_TYPE_CLOTHING;
    } else if (category == footwear) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_FEET_ENTRY", -1));
        type = MENU_TYPE_CLOTHING;
    } else if (category == suits) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_SUITS_ENTRY", -1));
        type = MENU_TYPE_CLOTHING;
    } else if (CTCInventoryItem::GetUIInventoryCategory(itemDefIndex) == 0) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_TROPHIES_ENTRY", -1));
        type = MENU_TYPE_ITEMS;
    } else if (CTCInventoryItem::GetUIInventoryCategory(itemDefIndex) == 1) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_POTIONS_ENTRY", -1));
        type = MENU_TYPE_ITEMS;
    } else if (CTCInventoryItem::GetUIInventoryCategory(itemDefIndex) == 2) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_GIFTS_ENTRY", -1));
        type = MENU_TYPE_ITEMS;
    } else if (CTCInventoryItem::GetUIInventoryCategory(itemDefIndex) == 3) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_PRODUCE_ENTRY", -1));
        type = MENU_TYPE_ITEMS;
    } else if (CTCInventoryItem::GetUIInventoryCategory(itemDefIndex) == 4) {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_OTHERS_ENTRY", -1));
        type = MENU_TYPE_ITEMS;
    } else {
        branch = menu->FindChild(CCharString("UI_TRADING_MENU_OTHERS_ENTRY", -1));
        type = MENU_TYPE_ITEMS;
    }
    return branch;
}

// 0x005A3734, line 3656: counts again what the hero can buy (pad), that is what he can pay for and has room for, or a special item that he does not own: for
//   each branch, for clothing, weapons, items and special items; writes the numbers behind the captions.
// Shape: The stock test is a named bool that is read twice; `continue` folds it into one jump. The loop that sets the numbers of the branches to 0 keeps end()
//   in a variable.
void CTCInventoryTrade::RefreshBuyPossibilityNumbers()
{
    const CDataBank& textBank = CMainGameComponent::Get()->GetTextBank();
    const CThingPlayerCreature* hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    const CTCHeroStats* heroStats = 0;
    hero->PeekTC(TCI_HERO_STATS, &heroStats);
    CTCShop* shop = 0;
    GetBuildingThing()->GetTC(TCI_SHOP, &shop);
    TotNumClothesToBuy = TotNumWeaponsToBuy = TotNumItemsToBuy = 0;
    std::map<CComponent*, std::pair<CWideString, long> >::iterator numEnd = NumBuyableThings.end();
    for (std::map<CComponent*, std::pair<CWideString, long> >::iterator num = NumBuyableThings.begin(); num != numEnd; ++num)
        num->second.second = 0;
    TotSpecialItemsToBuy = 0;
    CComponent* buyEntry = Components[0]->FindChild("UI_TRADING_MENU_BUY_ENTRY");
    for (std::map<CComponent*, std::pair<long, long> >::iterator it = ItemsToBuy.begin(); it != ItemsToBuy.end(); ++it) {
        const NInventory::CTCInventoryBase* inventory = 0;
        bool soldOut = (it->second.second == 0);
        if (!soldOut)
            hero->PeekTC(CTCInventoryItem::GetInventoryType(it->second.first), &inventory);
        if (!soldOut && heroStats->GetMoney() >= shop->GetCurrentSellPrice(it->second.first, 1) &&
            ((inventory && inventory->IsSpaceInInventoryForItem(it->second.first)) ||
             (IsSpecialCase(it->second.first) && !AlreadyHaveSpecial(it->second.first)))) {
            if (IsSpecialCase(it->second.first)) {
                TotSpecialItemsToBuy += it->second.second;
            } else {
                EItem_Menu_Type type;
                CComponent* branch = GetMenuBranchFromDefIndex(it->second.first, buyEntry, type);
                long count = it->second.second;
                if (NumBuyableThings.find(branch) == NumBuyableThings.end()) {
                    if (branch) {
                        CComponent* branchText = branch->FindFirstChildOfType(UI_TYPE_TEXT);
                        if (branchText)
                            NumBuyableThings[branch].first = static_cast<CText*>(branchText)->GetValue();
                    }
                    NumBuyableThings[branch].second = count;
                } else {
                    NumBuyableThings[branch].second += count;
                }
                switch (type) {
                case MENU_TYPE_CLOTHING: TotNumClothesToBuy += count; break;
                case MENU_TYPE_WEAPONS: TotNumWeaponsToBuy += count; break;
                case MENU_TYPE_ITEMS:   TotNumItemsToBuy += count; break;
                }
            }
        }
    }
    if (buyEntry) {
        std::map<CComponent*, std::pair<CWideString, long> >::iterator end = NumBuyableThings.end();
        for (std::map<CComponent*, std::pair<CWideString, long> >::iterator num = NumBuyableThings.begin(); num != end; ++num) {
            CComponent* branchText = num->first->FindFirstChildOfType(UI_TYPE_TEXT);
            CWideString subtitle(num->second.first);
            if (num->second.second > 0) {
                subtitle += CTCInventoryStats::GetXString();
                subtitle += GFIntToWideString(num->second.second);
            }
            static_cast<CText*>(branchText)->SetValue(subtitle, true, true);
        }
        RefreshSubtitles(buyEntry->FindChild("UI_TRADING_GOODS_LIST"), NumBuyableThings);
        CWideString xString = CTCInventoryStats::GetXString();
        CComponent* text = buyEntry->FindChild("UI_TRADING_CLOTHING_TEXT");
        CWideString totalText = textBank.GetTextBySymbol("TEXT_GUI_MENU_CLOTHING") + xString;
        totalText += GFIntToWideString(TotNumClothesToBuy);
        static_cast<CText*>(text)->SetValue(totalText, true, true);
        static_cast<CText*>(buyEntry->FindChild(CLOTHES_SUBTITLE))->SetValue(totalText, true, true);
        text = buyEntry->FindChild("UI_TRADING_WEAPONS_TEXT");
        totalText = textBank.GetTextBySymbol("TEXT_GUI_MENU_WEAPONS") + xString;
        totalText += GFIntToWideString(TotNumWeaponsToBuy);
        static_cast<CText*>(text)->SetValue(totalText, true, true);
        static_cast<CText*>(buyEntry->FindChild(WEAPONS_SUBTITLE))->SetValue(totalText, true, true);
        text = buyEntry->FindChild("UI_TRADING_ITEMS_TEXT");
        totalText = textBank.GetTextBySymbol("TEXT_GUI_MENU_ITEMS") + xString;
        totalText += GFIntToWideString(TotNumItemsToBuy);
        static_cast<CText*>(text)->SetValue(totalText, true, true);
        static_cast<CText*>(buyEntry->FindChild(ITEMS_SUBTITLE))->SetValue(totalText, true, true);
        totalText = textBank.GetTextBySymbol("TEXT_GUI_MENU_BUY") + xString;
        totalText += GFIntToWideString(TotNumWeaponsToBuy + TotNumItemsToBuy + TotNumClothesToBuy);
        static_cast<CText*>(buyEntry->FindChild("UI_TRADING_BUY_TEXT"))->SetValue(totalText, true, true);
        static_cast<CText*>(buyEntry->FindChild(BUY_SUBTITLE))->SetValue(totalText, true, true);
    } else {
        CComponent* specialEntry = Components[0]->FindChild("UI_SPECIALSHOP_MENU_BUY_ENTRY");
        CComponent* text = specialEntry->FindChild("UI_SPECIALSHOP_BUY_TEXT");
        CWideString totalText(SpecialItemString);
        totalText += CTCInventoryStats::GetXString();
        totalText += GFIntToWideString(TotSpecialItemsToBuy);
        static_cast<CText*>(text)->SetValue(totalText, true, true);
        static_cast<CText*>(specialEntry->FindChild(SPEC_SUBTITLE))->SetValue(totalText, true, true);
    }
}

// 0x005AE972, line 5124: builds the buy screen for the mouse again: of a normal shop when the top list is PC_TOP_LEVEL_TRADE_LIST, else of a shop for special
//   items.
// Shape: The result of the comparison is a named bool, so the name ends before the branch.
void CTCInventoryTrade::OpenActualBuyInventoryPC()
{
    DeleteComponents();
    bool topLevel = PTop_Level_List->GetName() == "PC_TOP_LEVEL_TRADE_LIST";
    if (topLevel)
        ConstructActualBuyInventoryPC();
    else
        ConstructActualSpecialInventoryPC();
}

// 0x005AC0EE, line 5139: builds the sell screen for the mouse again.
void CTCInventoryTrade::OpenActualSellInventoryPC()
{
    DeleteComponents();
    ConstructActualSellInventoryPC();
}

// 0x005AC0FE, line 5147: builds the screen of the wanted items for the mouse again.
void CTCInventoryTrade::OpenActualWantedInventoryPC()
{
    DeleteComponents();
    ConstructActualWantedInventoryPC();
}

// 0x005AC10E, line 5155: builds the buy screen for the mouse: one sub list per menu branch with what the shop sells and what is sold out, the counts behind the
//   captions, the descriptions and subtitles, and the hero's gold.
void CTCInventoryTrade::ConstructActualBuyInventoryPC()
{
    ItemBuyLists.clear();
    ResetInventoryTradeItems();
    std::vector<std::pair<long, long> > buyable;
    CTCShop* ptc_shop = 0;
    GetBuildingThing()->GetTC(&ptc_shop);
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
        CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature()->PeekTC(&pTCHeroStats);
        long cash = pTCHeroStats->GetMoney();
        pgold_real->SetValue(GFIntToWideString(cash), true, true);
    }
    PCurrentOpenTradeMenu->ChangeState(5);
    Components.push_back(PCurrentOpenTradeMenu);
    if (!ptc_shop->IsTitleShop() && !ptc_shop->IsTattooShop() && !ptc_shop->IsBarberShop())
        RefreshEntriesAmountsAndAvailabilitiesPC(PCurrentOpenTradeMenu, BuyListsByCategory);
}

// 0x005A4CDD, line 5458: builds the sell screen for the mouse: what the hero can sell (nothing at a barber, tattooist or vendor of titles) without hair and
//   tattoo cards, one sub list per menu branch, the counts, descriptions, subtitles and the hero's gold. It also fills ItemsToBuy with the stock of the shop,
//   by a running index.
// Shape: VC7.1 knows from the body of InitialiseBuyableItems that nobody keeps the address of the vector; with a mere declaration the loop that fills
//   ItemsToBuy tests its end twice. The branch is copied into a variable for operator[], and the pair is made by std::make_pair.
void CTCInventoryTrade::ConstructActualSellInventoryPC()
{
    ItemSellLists.clear();
    ResetInventoryTradeItems();
    std::vector<std::pair<long, long> > allItems;
    std::vector<std::pair<long, long> > buyableItems;
    CTCShop* pShop = 0;
    GetBuildingThing()->GetTC(TCI_SHOP, &pShop);
    if (!pShop->IsBarberShop() && !pShop->IsTattooShop() && !pShop->IsTitleShop()) {
        InitialiseSellableItems();
        GetAllItems(allItems);
    }
    for (std::vector<std::pair<long, long> >::iterator it = allItems.begin(); it != allItems.end(); ) {
        if (!CTCInventoryItem::GetTattooCardDef(it->first).IsNull() || !CTCInventoryItem::GetHairCardDef(it->first).IsNull())
            it = allItems.erase(it);
        else
            ++it;
    }
    ItemsToBuy.clear();
    InitialiseBuyableItems(buyableItems);
    for (std::vector<std::pair<long, long> >::iterator it = buyableItems.begin(); it != buyableItems.end(); ) {
        if (!CTCInventoryItem::GetTattooCardDef(it->first).IsNull() || !CTCInventoryItem::GetHairCardDef(it->first).IsNull())
            it = buyableItems.erase(it);
        else
            ++it;
    }
    long index = 0;
    for (std::vector<std::pair<long, long> >::iterator it = buyableItems.begin(); it != buyableItems.end(); ++it)
        ItemsToBuy.insert(std::make_pair(reinterpret_cast<CComponent*>(index++), *it));
    ItemsToSell.clear();
    SellListsByCategory.clear();
    const CDataBank& textBank = CMainGameComponent::Get()->GetTextBank();
    CManager* pUIManager = CManager::GetInstance();
    CComponent* pTopLevelList = PTop_Level_List;
    pTopLevelList->FindChild("PC_MENU_ENTRY_TRADE_SELL");
    PCurrentOpenTradeMenu = pUIManager->CreateComponent("PC_TRADING_GOODS_LIST", false);
    PCurrentOpenTradeMenu->Initialise();
    AttachToFrame(pTopLevelList->FindChild("PC_MENU_ENTRY_TRADE_SELL"));
    CComponent* pFrame = PCurrentOpenTradeMenu->FindChild("PC_UI_INACTIVE_FRAME");
    CViewport* pViewport = static_cast<CViewport*>(PCurrentOpenTradeMenu->FindChild("PC_DESCRIPTION_VIEWPORT"));
    pFrame->AddPositionChild(pViewport);
    CList* pGoodsList = static_cast<CList*>(PCurrentOpenTradeMenu);
    CCountedPointer<CComponent> pDescription;
    CCountedPointer<CComponent> pTitle(pUIManager->CreateComponent("PC_TRADE_SELL_TITLE", false));
    pGoodsList->AddNonScrollingChildDynamically(pTitle);
    pFrame->AddPositionChild(pTitle.Get());

    TotNumClothesToSell = TotNumWeaponsToSell = TotNumItemsToSell = 0;
    if (allItems.begin() != allItems.end()) {
        std::map<CComponent*, long> branchCounts;
        for (std::vector<std::pair<long, long> >::iterator it = allItems.begin(); it != allItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndexPC(it->first, PCurrentOpenTradeMenu, type);
            std::map<CComponent*, long>::iterator found = branchCounts.find(branch);
            if (found == branchCounts.end())
                branchCounts[branch] = 1;
            else
                ++found->second;
        }
        for (std::map<CComponent*, long>::iterator b = branchCounts.begin(); b != branchCounts.end(); ++b) {
            CCountedPointer<CComponent> pSubList(pUIManager->CreateComponent("PC_SUB_LIST", false));
            CList* pList = static_cast<CList*>(pSubList.Get());
            pList->SetName(CATEGORY_CHILD_SELL_LIST_STRING);
            CComponent* pBranch = b->first;
            pBranch->AddChildDynamically(pSubList);
            pList->InitialiseOffsets(b->second);
            SellListsByCategory[pBranch] = pList;
        }
        NumSellableThings.clear();
        for (std::vector<std::pair<long, long> >::iterator it = allItems.begin(); it != allItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndexPC(it->first, PCurrentOpenTradeMenu, type);
            if (AddSellItemToListPC(pFrame, it->first, it->second, SellListsByCategory.find(branch)->second, pViewport, true)) {
                if (NumSellableThings.find(branch) == NumSellableThings.end())
                    NumSellableThings[branch].second = it->second;
                else
                    NumSellableThings[branch].second += it->second;
                switch (type) {
                case MENU_TYPE_CLOTHING: TotNumClothesToSell += it->second; break;
                case MENU_TYPE_WEAPONS: TotNumWeaponsToSell += it->second; break;
                case MENU_TYPE_ITEMS:   TotNumItemsToSell += it->second;   break;
                }
            }
        }
        std::map<CComponent*, std::pair<CWideString, long> >::iterator end = NumSellableThings.end();
        for (std::map<CComponent*, std::pair<CWideString, long> >::iterator s = NumSellableThings.begin(); s != end; ++s) {
            CText* pText = static_cast<CText*>(s->first->FindFirstChildOfType(UI_TYPE_TEXT));
            CWideString text(pText->GetValue());
            s->second.first = text;
            if (s->second.second > 0) {
                text += CTCInventoryStats::GetXString();
                text += GFIntToWideString(s->second.second);
            }
            pText->SetValue(text, true, true);
        }
        {
            CText* pText = static_cast<CText*>(PCurrentOpenTradeMenu->FindChild("PC_TEXT_CLOTHING"));
            CWideString text(pText->GetValue());
            text += CTCInventoryStats::GetXString();
            text += GFIntToWideString(TotNumClothesToSell);
            pText->SetValue(text, true, true);
        }
        {
            CText* pText = static_cast<CText*>(PCurrentOpenTradeMenu->FindChild("PC_TEXT_WEAPONS"));
            CWideString text(pText->GetValue());
            text += CTCInventoryStats::GetXString();
            text += GFIntToWideString(TotNumWeaponsToSell);
            pText->SetValue(text, true, true);
        }
        {
            CText* pText = static_cast<CText*>(PCurrentOpenTradeMenu->FindChild("PC_TEXT_ITEMS"));
            CWideString text(pText->GetValue());
            text += CTCInventoryStats::GetXString();
            text += GFIntToWideString(TotNumItemsToSell);
            pText->SetValue(text, true, true);
        }
    }

    CWideString xString = CTCInventoryStats::GetXString();
    CWideString sellText = textBank.GetTextBySymbol("TEXT_GUI_MENU_SELL") + xString;
    sellText += GFIntToWideString(TotNumItemsToSell + TotNumClothesToSell + TotNumWeaponsToSell);
    CCountedPointer<CComponent> pSubtitle;
    CComponent* pMenu = PCurrentOpenTradeMenu;
    std::vector<CCountedPointer<CComponent> >& entries = pMenu->GetChildren();
    for (long i = 0; i < (long)entries.size(); ++i) {
        pDescription.Reset(pUIManager->CreateComponent("PC_TRADE_SELL_DESC", false));
        entries[i]->AddChildDynamically(pDescription);
        pFrame->AddPositionChild(pDescription.Get());
        pViewport->AddFakeChild(pDescription.Get());
        pSubtitle.Reset(pUIManager->CreateComponent("PC_SUBTITLE", false));
        CText* pSubtitleText = static_cast<CText*>(pSubtitle.Get());
        CWideString subtitleText;
        CCharString entryName = entries[i]->GetName();
        if (entryName == "PC_TRADING_MENU_CLOTHING_ENTRY") {
            subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_CLOTHING") + xString;
            subtitleText += GFIntToWideString(TotNumClothesToSell);
            pSubtitle->SetName(CLOTHES_SUBTITLE);
        } else if (entryName == "PC_TRADING_MENU_WEAPONS_ENTRY") {
            subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_WEAPONS") + xString;
            subtitleText += GFIntToWideString(TotNumWeaponsToSell);
            pSubtitle->SetName(WEAPONS_SUBTITLE);
        } else if (entryName == "PC_TRADING_MENU_ITEMS_ENTRY") {
            subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_ITEMS") + xString;
            subtitleText += GFIntToWideString(TotNumItemsToSell);
            pSubtitle->SetName(ITEMS_SUBTITLE);
        }
        pSubtitleText->SetValue(subtitleText, true, true);
        entries[i]->AddChildDynamically(pSubtitle);
        pFrame->AddPositionChild(pSubtitle.Get());
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = pMenu->FindChild("PC_TRADING_CLOTHING_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            pDescription.Reset(pUIManager->CreateComponent("PC_TRADE_SELL_DESC", false));
            items[i]->AddChildDynamically(pDescription);
            pFrame->AddPositionChild(pDescription.Get());
            pViewport->AddFakeChild(pDescription.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = pMenu->FindChild("PC_TRADING_WEAPONS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            pDescription.Reset(pUIManager->CreateComponent("PC_TRADE_SELL_DESC", false));
            items[i]->AddChildDynamically(pDescription);
            pFrame->AddPositionChild(pDescription.Get());
            pViewport->AddFakeChild(pDescription.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = pMenu->FindChild("PC_TRADING_ITEMS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            pDescription.Reset(pUIManager->CreateComponent("PC_TRADE_SELL_DESC", false));
            items[i]->AddChildDynamically(pDescription);
            pFrame->AddPositionChild(pDescription.Get());
            pViewport->AddFakeChild(pDescription.Get());
        }
    }
    ConstructSubtitlesPC(pMenu, NumSellableThings, pFrame);

    CText* pGoldText = static_cast<CText*>(pGoodsList->FindChild("PC_GOLD_AMOUNT_TRADE_SCREEN"));
    if (pGoldText) {
        const CTCHeroStats* pHeroStats = 0;
        CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature()->PeekTC(TCI_HERO_STATS, &pHeroStats);
        pGoldText->SetValue(GFIntToWideString(pHeroStats->GetMoney()), true, true);
    }
    PCurrentOpenTradeMenu->ChangeState(5);
    Components.push_back(PCurrentOpenTradeMenu);
    if (!pShop->IsTitleShop() && !pShop->IsTattooShop() && !pShop->IsBarberShop())
        RefreshEntriesAmountsAndAvailabilitiesPC(PCurrentOpenTradeMenu, SellListsByCategory);
}

// 0x005A5B31, line 5764: builds the screen of the items that the shop wants, for the mouse: one sub list per menu branch, the counts, descriptions, subtitles
//   and the hero's gold.
// Shape: The comparison of a name with a literal is expanded in place up to the call of CBasicString<char>::operator== 0x004115A0. The first search for the
//   WANTED entry, whose result is not used, stands in Fable.exe as well (0x005A5BD2).
void CTCInventoryTrade::ConstructActualWantedInventoryPC()
{
    WantedListsByCategory.clear();
    ResetInventoryTradeItems();
    CTCShop* pShop = 0;
    GetBuildingThing()->GetTC(TCI_SHOP, &pShop);
    std::vector<long> wantedItems = pShop->GetWantedItemsList();
    const CDataBank& textBank = CMainGameComponent::Get()->GetTextBank();
    CManager* pUIManager = CManager::GetInstance();
    CComponent* pTopLevelList = PTop_Level_List;
    pTopLevelList->FindChild("PC_MENU_ENTRY_TRADE_WANTED");
    PCurrentOpenTradeMenu = pUIManager->CreateComponent("PC_TRADING_GOODS_LIST", false);
    PCurrentOpenTradeMenu->Initialise();
    AttachToFrame(pTopLevelList->FindChild("PC_MENU_ENTRY_TRADE_WANTED"));
    CComponent* pFrame = PCurrentOpenTradeMenu->FindChild("PC_UI_INACTIVE_FRAME");
    CViewport* pViewport = static_cast<CViewport*>(PCurrentOpenTradeMenu->FindChild("PC_DESCRIPTION_VIEWPORT"));
    pFrame->AddPositionChild(pViewport);
    CList* pGoodsList = static_cast<CList*>(PCurrentOpenTradeMenu);
    CCountedPointer<CComponent> pDescription;
    CCountedPointer<CComponent> pTitle(pUIManager->CreateComponent("PC_TRADE_WANTED_TITLE", false));
    pGoodsList->AddNonScrollingChildDynamically(pTitle);
    pFrame->AddPositionChild(pTitle.Get());

    TotNumClothesWanted = TotNumWeaponsWanted = TotNumItemsWanted = 0;
    if (wantedItems.begin() != wantedItems.end()) {
        std::map<CComponent*, long> branchCounts;
        for (std::vector<long>::iterator it = wantedItems.begin(); it != wantedItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndexPC(*it, PCurrentOpenTradeMenu, type);
            std::map<CComponent*, long>::iterator found = branchCounts.find(branch);
            if (found == branchCounts.end())
                branchCounts[branch] = 1;
            else
                ++found->second;
        }
        for (std::map<CComponent*, long>::iterator b = branchCounts.begin(); b != branchCounts.end(); ++b) {
            CCountedPointer<CComponent> pSubList(pUIManager->CreateComponent("PC_SUB_LIST", false));
            CList* pList = static_cast<CList*>(pSubList.Get());
            b->first->AddChildDynamically(pSubList);
            pList->InitialiseOffsets(b->second);
            WantedListsByCategory[b->first] = pList;
        }
        NumWantedThings.clear();
        for (std::vector<long>::iterator it = wantedItems.begin(); it != wantedItems.end(); ++it) {
            EItem_Menu_Type type;
            CComponent* branch = GetMenuBranchFromDefIndexPC(*it, PCurrentOpenTradeMenu, type);
            AddWantedItemToListPC(pFrame, *it, WantedListsByCategory.find(branch)->second, pViewport);
            if (NumWantedThings.find(branch) == NumWantedThings.end())
                NumWantedThings[branch].second = 1;
            else
                ++NumWantedThings[branch].second;
            switch (type) {
            case MENU_TYPE_CLOTHING: ++TotNumClothesWanted; break;
            case MENU_TYPE_WEAPONS: ++TotNumWeaponsWanted; break;
            case MENU_TYPE_ITEMS:   ++TotNumItemsWanted;   break;
            }
        }
        std::map<CComponent*, std::pair<CWideString, long> >::iterator end = NumWantedThings.end();
        for (std::map<CComponent*, std::pair<CWideString, long> >::iterator s = NumWantedThings.begin(); s != end; ++s) {
            CText* pText = static_cast<CText*>(s->first->FindFirstChildOfType(UI_TYPE_TEXT));
            CWideString text(pText->GetValue());
            s->second.first = text;
            if (s->second.second > 0) {
                text += CTCInventoryStats::GetXString();
                text += GFIntToWideString(s->second.second);
            }
            pText->SetValue(text, true, true);
        }
        {
            CText* pText = static_cast<CText*>(PCurrentOpenTradeMenu->FindChild("PC_TEXT_CLOTHING"));
            CWideString text(pText->GetValue());
            text += CTCInventoryStats::GetXString();
            text += GFIntToWideString(TotNumClothesWanted);
            pText->SetValue(text, true, true);
        }
        {
            CText* pText = static_cast<CText*>(PCurrentOpenTradeMenu->FindChild("PC_TEXT_WEAPONS"));
            CWideString text(pText->GetValue());
            text += CTCInventoryStats::GetXString();
            text += GFIntToWideString(TotNumWeaponsWanted);
            pText->SetValue(text, true, true);
        }
        {
            CText* pText = static_cast<CText*>(PCurrentOpenTradeMenu->FindChild("PC_TEXT_ITEMS"));
            CWideString text(pText->GetValue());
            text += CTCInventoryStats::GetXString();
            text += GFIntToWideString(TotNumItemsWanted);
            pText->SetValue(text, true, true);
        }
    }

    CWideString xString = CTCInventoryStats::GetXString();
    CWideString wantedText = textBank.GetTextBySymbol("TEXT_GUI_MENU_WANTED") + xString;
    wantedText += GFIntToWideString(TotNumItemsWanted + TotNumClothesWanted + TotNumWeaponsWanted);
    CCountedPointer<CComponent> pSubtitle;
    CComponent* pMenu = PCurrentOpenTradeMenu;
    std::vector<CCountedPointer<CComponent> >& entries = pMenu->GetChildren();
    for (long i = 0; i < (long)entries.size(); ++i) {
        pDescription.Reset(pUIManager->CreateComponent("PC_TRADE_WANTED_DESC", false));
        entries[i]->AddChildDynamically(pDescription);
        pFrame->AddPositionChild(pDescription.Get());
        pViewport->AddFakeChild(pDescription.Get());
        pSubtitle.Reset(pUIManager->CreateComponent("PC_SUBTITLE", false));
        CText* pSubtitleText = static_cast<CText*>(pSubtitle.Get());
        CWideString subtitleText;
        CCharString entryName = entries[i]->GetName();
        if (entryName == "PC_TRADING_MENU_CLOTHING_ENTRY") {
            subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_CLOTHING") + xString;
            subtitleText += GFIntToWideString(TotNumClothesWanted);
            pSubtitle->SetName(CLOTHES_SUBTITLE);
        } else if (entryName == "PC_TRADING_MENU_WEAPONS_ENTRY") {
            subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_WEAPONS") + xString;
            subtitleText += GFIntToWideString(TotNumWeaponsWanted);
            pSubtitle->SetName(WEAPONS_SUBTITLE);
        } else if (entryName == "PC_TRADING_MENU_ITEMS_ENTRY") {
            subtitleText = textBank.GetTextBySymbol("TEXT_GUI_MENU_ITEMS") + xString;
            subtitleText += GFIntToWideString(TotNumItemsWanted);
            pSubtitle->SetName(ITEMS_SUBTITLE);
        }
        pSubtitleText->SetValue(subtitleText, true, true);
        entries[i]->AddChildDynamically(pSubtitle);
        pFrame->AddPositionChild(pSubtitle.Get());
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = pMenu->FindChild("PC_TRADING_CLOTHING_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            pDescription.Reset(pUIManager->CreateComponent("PC_TRADE_WANTED_DESC", false));
            items[i]->AddChildDynamically(pDescription);
            pFrame->AddPositionChild(pDescription.Get());
            pViewport->AddFakeChild(pDescription.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = pMenu->FindChild("PC_TRADING_WEAPONS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            pDescription.Reset(pUIManager->CreateComponent("PC_TRADE_WANTED_DESC", false));
            items[i]->AddChildDynamically(pDescription);
            pFrame->AddPositionChild(pDescription.Get());
            pViewport->AddFakeChild(pDescription.Get());
        }
    }
    {
        std::vector<CCountedPointer<CComponent> >& items = pMenu->FindChild("PC_TRADING_ITEMS_LIST")->GetChildren();
        for (long i = 0; i < (long)items.size(); ++i) {
            pDescription.Reset(pUIManager->CreateComponent("PC_TRADE_WANTED_DESC", false));
            items[i]->AddChildDynamically(pDescription);
            pFrame->AddPositionChild(pDescription.Get());
            pViewport->AddFakeChild(pDescription.Get());
        }
    }
    ConstructSubtitlesPC(pMenu, NumWantedThings, pFrame);

    CText* pGoldText = static_cast<CText*>(pGoodsList->FindChild("PC_GOLD_AMOUNT_TRADE_SCREEN"));
    if (pGoldText) {
        const CTCHeroStats* pHeroStats = 0;
        CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature()->PeekTC(TCI_HERO_STATS, &pHeroStats);
        pGoldText->SetValue(GFIntToWideString(pHeroStats->GetMoney()), true, true);
    }
    PCurrentOpenTradeMenu->ChangeState(5);
    Components.push_back(PCurrentOpenTradeMenu);
    if (!pShop->IsTitleShop() && !pShop->IsTattooShop() && !pShop->IsBarberShop())
        RefreshEntriesAmountsAndAvailabilitiesPC(PCurrentOpenTradeMenu, WantedListsByCategory);
}

// 0x005ACEDA, line 6021: opens the trade screen for the mouse: fades three sound groups out, collects what the hero can sell and what the shop sells, drops
//   what this kind of shop does not deal in, and builds the top list.
void CTCInventoryTrade::ConstructActualInventoryPC()
{
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, 0.0f, 500.0f);
        PSoundManager->SetGainFader(0x40, 0.0f, 500.0f);
        PSoundManager->SetGainFader(0x80, 0.0f, 500.0f);
    }
    ResetInventoryTradeItems();
    IsShoppingValid = GetInventoryShoppingValidity();
    std::vector<std::pair<long, long> > sellable;
    std::vector<std::pair<long, long> > buyable;
    std::vector<std::pair<long, long> > all_items;
    CTCShop* ptc_shop = 0;
    GetBuildingThing()->GetTC(&ptc_shop);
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
    if (GetIsEnabled()) {
        NUISystem::CManager::GetInstance()->ClearActionParams();
        NUISystem::CManager::GetInstance()->SetInventoryTrade(this);
        if (ptc_shop->IsBarberShop()) {
            // a barber only deals in hair cards: drop every item without a hair-card def
            for (std::vector<std::pair<long, long> >::iterator it = all_items.begin(); it != all_items.end(); ) {
                CDefPointer<const CHairCardDef> phair_card_def = CTCInventoryItem::GetHairCardDef(it->first);
                if (phair_card_def.IsNull())
                    it = all_items.erase(it);
                else
                    ++it;
            }
            CCharString name("PC_TOP_LEVEL_BARBER_LIST");
            PTop_Level_List = ConstructSpecialShopListPC(all_items, name);
        } else if (ptc_shop->IsTattooShop()) {
            // a tattooist only deals in valid tattoo cards
            for (std::vector<std::pair<long, long> >::iterator it = all_items.begin(); it != all_items.end(); ) {
                CDefPointer<const CTattooDef> ptattoo_def = CTCInventoryItem::GetTattooCardDef(it->first);
                if (ptattoo_def.IsNull() || ptattoo_def->IsInvalidCustomTattoo())
                    it = all_items.erase(it);
                else
                    ++it;
            }
            CCharString name("PC_TOP_LEVEL_BARBER_LIST");
            PTop_Level_List = ConstructSpecialShopListPC(all_items, name);
        } else if (ptc_shop->IsTitleShop()) {
            CCharString name("PC_TOP_LEVEL_BARBER_LIST");
            PTop_Level_List = ConstructSpecialShopListPC(all_items, name);
        } else {
            // a normal shop leaves the hair and tattoo cards to the special shops
            for (std::vector<std::pair<long, long> >::iterator it = buyable.begin(); it != buyable.end(); ) {
                if (CTCInventoryItem::GetTattooCardDef(it->first).Get() || CTCInventoryItem::GetHairCardDef(it->first).Get())
                    it = buyable.erase(it);
                else
                    ++it;
            }
            for (std::vector<std::pair<long, long> >::iterator it = sellable.begin(); it != sellable.end(); ) {
                if (CTCInventoryItem::GetTattooCardDef(it->first).Get() || CTCInventoryItem::GetHairCardDef(it->first).Get())
                    it = sellable.erase(it);
                else
                    ++it;
            }
            PTop_Level_List = ConstructNormalShopListPC(buyable, sellable);
        }
    } else {
        AddCloseInventoryEvent();
    }
    if (PTop_Level_List) {
        PTop_Level_List->Initialise();
        PTop_Level_List->ChangeState(NUISystem::UI_STATE_LIST_ACTIVE);
        Components.push_back(PTop_Level_List);
    }
}

// 0x005A6769, line 6274: builds the top list of a normal shop for the mouse: the entries SELL, BUY and WANTED with their counts.
CComponent* CTCInventoryTrade::ConstructNormalShopListPC(const std::vector<std::pair<long, long> >& buyable,
                                                         const std::vector<std::pair<long, long> >& sellable)
{
    const CDataBank& rTextBank = CMainGameComponent::Get()->GetTextBank();
    CManager* pmanager = CManager::GetInstance();
    CComponent* plist_component = pmanager->CreateComponent("PC_TOP_LEVEL_TRADE_LIST", false);
    CList* plist = GFDebugPDynamicCast(plist_component, (CList*)0);
    CComponent* pparent = plist_component->FindChild("PC_MENU_ENTRY_TRADE_SELL");
    // what the hero can sell: the stock the shop deals in
    TotNumClothesToSell = TotNumWeaponsToSell = TotNumItemsToSell = 0;
    if (!sellable.empty()) {
        CTCShop* shop = 0;
        GetBuildingThing()->GetTC(&shop);
        for (std::vector<std::pair<long, long> >::const_iterator it = sellable.begin(); it != sellable.end(); ++it) {
            if (shop->IsValidStockItem(it->first)) {
                switch (GetTypeFromDefIndexPC(it->first)) {
                case MENU_TYPE_CLOTHING: TotNumClothesToSell += it->second; break;
                case MENU_TYPE_WEAPONS: TotNumWeaponsToSell += it->second; break;
                case MENU_TYPE_ITEMS:   TotNumItemsToSell += it->second; break;
                }
            }
        }
    }
    CWideString XString = CTCInventoryStats::GetXString();
    CWideString new_title = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_SELL") + XString;
    new_title += GFIntToWideString(TotNumWeaponsToSell + TotNumItemsToSell + TotNumClothesToSell);
    static_cast<CText*>(pparent->FindChild("PC_TRADING_SELL_TEXT"))->SetValue(new_title, true, true);
    // what the hero can buy: affordable, room in the hero's inventory (or a special not yet owned)
    pparent = plist_component->FindChild("PC_MENU_ENTRY_TRADE_BUY");
    TotNumClothesToBuy = TotNumWeaponsToBuy = TotNumItemsToBuy = 0;
    if (!buyable.empty() || !NotInStock.empty()) {
        CTCShop* pTCShop = 0;
        CThing* pbuilding_thing = GetBuildingThing();
        pbuilding_thing->GetTC(&pTCShop);
        for (std::vector<std::pair<long, long> >::const_iterator it = buyable.begin(); it != buyable.end(); ++it) {
            long item_def = it->first;
            long quantity = it->second;
            const CThingPlayerCreature* pplayer = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
            const NInventory::CTCInventoryBase* ptc_inventory = 0;
            ETCInterfaceType inventory_type = CTCInventoryItem::GetInventoryType(item_def);
            pplayer->PeekTC(inventory_type, &ptc_inventory);
            if (IsItemAffordable(item_def, 1) && (ptc_inventory->IsSpaceInInventoryForItem(item_def) || IsSpecialCase(item_def)) &&
                quantity > 0 && !AlreadyHaveSpecial(item_def)) {
                switch (GetTypeFromDefIndexPC(item_def)) {
                case MENU_TYPE_CLOTHING: TotNumClothesToBuy += it->second; break;
                case MENU_TYPE_WEAPONS: TotNumWeaponsToBuy += it->second; break;
                case MENU_TYPE_ITEMS:   TotNumItemsToBuy += it->second; break;
                }
            }
        }
    }
    new_title = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_BUY") + XString;
    new_title += GFIntToWideString(TotNumWeaponsToBuy + TotNumItemsToBuy + TotNumClothesToBuy);
    static_cast<CText*>(pparent->FindChild("PC_TRADING_BUY_TEXT"))->SetValue(new_title, true, true);
    // through references: with the members written out the function is not the one of Fable.exe
    long& clothes_wanted = TotNumClothesWanted;
    long& items_wanted = TotNumItemsWanted;
    // what the shop wants
    CTCShop* shop = 0;
    GetBuildingThing()->GetTC(&shop);
    std::vector<long> wanted_list = shop->GetWantedItemsList();
    pparent = plist_component->FindChild("PC_MENU_ENTRY_TRADE_WANTED");
    clothes_wanted = TotNumWeaponsWanted = items_wanted = 0;
    if (!wanted_list.empty()) {
        for (std::vector<long>::iterator it = wanted_list.begin(); it != wanted_list.end(); ++it) {
            switch (GetTypeFromDefIndexPC(*it)) {
            case MENU_TYPE_CLOTHING: ++clothes_wanted; break;
            case MENU_TYPE_WEAPONS: ++TotNumWeaponsWanted; break;
            case MENU_TYPE_ITEMS:   ++items_wanted; break;
            }
        }
    }
    new_title = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_WANTED") + CTCInventoryStats::GetXString();
    new_title += GFIntToWideString(TotNumWeaponsWanted + items_wanted + clothes_wanted);
    static_cast<CText*>(pparent->FindChild("PC_TRADING_WANTED_TEXT"))->SetValue(new_title, true, true);
    return plist_component;
}
