// CTCInventoryTrade::ConstructActualSellInventoryPC() -- builds the PC sell trade screen: collects the hero's sellable items (none for a barber, tattooist or title vendor), drops hair and tattoo cards from them and from the shop's buyable list, records the buyable list in ItemsToBuy keyed by its index, creates the goods list under the SELL menu entry with its frame, description viewport and title, adds one named sub list per menu branch holding a sell entry per item, appends the per-branch and per-category item counts to their labels, adds descriptions and subtitles to every menu entry, shows the hero's gold and, for an ordinary shop, refreshes the entry amounts
// NFB3 trade (acctB_b12a4, 2026-12-08): 0x0059D9AD is ?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ (Ego_r.pdb 0x0060C1A9, 21 bytes in
//   tc_inventory_trade.obj + FableWin.pdb 0x02314855); `ResetTradeLists` is in no PDB set. Declared through engine/CTCInventoryTrade.h's existing
//   opt-in FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29 (as 0x005ACEDA).
// Escape facts (EVIDENCED, wfE9-8): the TU defines InitialiseBuyableItems 0x005A30A1 above this row (same-TU body below, the
//   landed logic over the shared headers) and STLport's vector::push_back / erase bodies are visible but called (0x005947B6 /
//   0x00593139: FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE + the new FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE); so VC7.1 knows no callee
//   keeps &buyableItems, its begin() load at the loop-2 head is reused on the empty path, and that empty exit is threaded past the
//   ItemsToBuy loop (retail 0x005A4E49 `mov esi,[ebp+4] ; cmp esi,[ebp+8] ; je 0x005A4F19`). With any of the three declaration-only
//   the head is cross-jumped to the bottom test (DIFFER 3664v3668).
// Leaf: ?ConstructActualSellInventoryPC@CTCInventoryTrade@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005A4CDD, 3668 bytes, plain `ret` at 0x005A5B30 (0x005A5B31 Wanted follows with no padding).
// Same TU and shape as ConstructActualWantedInventoryPC 0x005A5B31 (matched); differences: two item vectors, the sell sub lists are
//   named "Category_Child_Sell_List" (CATEGORY_CHILD_SELL_LIST_STRING) before they are added, AddSellItemToListPC 0x0059F51E, the ItemsToBuy
//   map insert 0x005B2872 keyed by the running index, vector<pair<long,long> >::erase 0x00593139, GetAllItems 0x005BF482,
//   InitialiseSellableItems 0x0059D820 / InitialiseBuyableItems 0x005A30A1, the tree clears 0x0042ADE5 / 0x005B1C18 / 0x005B1C41 /
//   0x005B21A1. Shape: the branch key is copied to a named local (`pBranch`, retail keeps it at [ebp+6Ch] for operator[]); the insert
//   value is std::make_pair (key/value stored after the pair is built, `mov edx,edi ; inc edi`).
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
// q12383 (NF220, 2026-11-21): the row-head `#pragma optimize("s", on)` moves after the fable_string.h include (the opt-in ends with
//   optimize("", on), nf189); the CBasicString<char>::operator==(const char*) pick-any copy is the owner 0x004115A0 body through
//   FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY (was the row-local out-of-class Compare / operator== template definitions).
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE   // 0x00485DBC as in Fable.exe
// Inline-budget: FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE (shared header) -- the copy of 0x00485DBC has the bytes of its home with it
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY   // 0x00485DBC as in Fable.exe
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY   // 0x005A30A1 as in Fable.exe
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // 0x005A30A1 as in Fable.exe
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY   // 0x005A30A1 as in Fable.exe
#define FABLE_RETAIL_CHEROTITLEDEF_TYPENAME   // 0x005A30A1 as in Fable.exe
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // 0x004365B0 likewise
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
// Inline-budget: FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE (shared header) -- the map copies (operator[], find, erase) call _M_lower_bound / _M_upper_bound as their homes do; without it they expand the walk
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
// Inline-budget: FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27 (shared header) -- 0x005947B6 and 0x0059400C expand the pair construction
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
// Inline-budget: FABLE_STLP_OUTOFLINE_UNINIT_COPY (shared header) -- 0x0059400C and the other _M_insert_overflow homes call __uninitialized_copy
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
// Inline-budget: FABLE_STLP_OUTOFLINE_UNINIT_FILL_N (shared header) -- 0x0059400C calls __uninitialized_fill_n 0x00513A80
#define FABLE_RETAIL_STLP_PAIR_LONG_FILL_N_SPEED_OWNER
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
#include "fable_string.h"
#pragma optimize("s", on)
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#define FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29   // NFB3: ?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ (0x0059D9AD)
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
using namespace NUISystem;
using NGameText::CDataBank;


CWideString FABLE_FASTCALL GFIntToWideString(long value);                 // 0x00405F00

namespace { extern CCharString WEAPONS_SUBTITLE; }                                // "Weapons_Subtitle"
namespace { extern CCharString CLOTHES_SUBTITLE; }                                // "Clothes_Subtitle"
namespace { extern CCharString ITEMS_SUBTITLE; }                                // "Items_Subtitle"
namespace { extern CCharString CATEGORY_CHILD_SELL_LIST_STRING; }                                // "Category_Child_Sell_List"


// Same-TU body of InitialiseBuyableItems (CTCInventoryTrade.cpp defines it above this row; retail 0x005A30A1, called out of line at
// the row's call site): the landed row's logic, written over the shared headers (landed local-model names -> Ego_r members:
// BuyableItems = SpecialItemsToDelete +0x1A4, TotalBuyable = ItemBuyCount +0x168, Mode = CategoryIdent +0x170, GetShopThing =
// GetBuildingThing). With it visible (and vector::push_back / erase visible but out of line) VC7.1 knows no callee keeps the
// address of the row's local buyable vector. Only the row is graded.
void CTCInventoryTrade::InitialiseBuyableItems(std::vector<std::pair<long, long> >& items)
{
    SpecialItemsToDelete.clear();
    long total = 0;
    CategoryIdent = (EInventoryCategoryIdentifier)0xb;
    CTCShop* pShop = 0;
    GetBuildingThing()->GetTC(TCI_SHOP, &pShop);
    std::map<long, long> stock = pShop->GetStockList();
    const NInventory::CTCInventoryBase* pInventory = 0;
    CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature()->PeekTC(TCI_INVENTORY, &pInventory);
    std::vector<std::pair<long, long> > heroItems;
    pInventory->GetAllItems(heroItems);
    for (unsigned int i = 0; i < heroItems.size(); ++i) {
        long defIndex = heroItems[i].first;
        long key = defIndex;
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(defIndex, &def);
        CDefPointer<const CHeroTitleDef> heroTitle;
        bool special = !CTCInventoryItem::GetTattooCardDef(defIndex).IsNull() && pShop->IsTattooShop();
        if (!special)
            special = !CTCInventoryItem::GetHairCardDef(defIndex).IsNull() && pShop->IsBarberShop();
        if (special)
            stock[key] = 1;
        else if (def->GetSubDef(&heroTitle) && pShop->IsTitleShop())
            stock[key] = 1;
        else
            goto next;
        {
            std::map<long, long>::iterator it = SpecialItemsToDelete.find(key);
            if (it == SpecialItemsToDelete.end())
                SpecialItemsToDelete[key] = heroItems[i].second;
            else
                (*it).second += heroItems[i].second;
        }
    next:
        ;
    }
    NotInStock.clear();
    for (std::map<long, long>::iterator it = stock.begin(); it != stock.end(); ++it) {
        long count = (*it).second;
        long defIndex = (*it).first;
        long key = defIndex;
        if (count == 0) {
            bool plain = CTCInventoryItem::GetTattooCardDef(defIndex).IsNull() && CTCInventoryItem::GetHairCardDef(defIndex).IsNull();
            if (plain && pShop->GetMaxStock(defIndex))
                NotInStock.push_back(key);
        } else if (CTCInventoryItem::IsBuyable(defIndex)) {
            AddItemOfTypeToInventory(defIndex, count);
            total += count;
            items.push_back(std::pair<long, long>(defIndex, count));
        }
    }
    ItemBuyCount = total;
}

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
