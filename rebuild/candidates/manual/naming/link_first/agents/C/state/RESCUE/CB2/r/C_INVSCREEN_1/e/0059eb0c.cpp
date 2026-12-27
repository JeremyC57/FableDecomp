// CTCInventoryTrade::CTCInventoryTrade(CThing& thing) -- constructor: inventory base and hero-information-screen base, own class tables, empty trade containers, cleared counters, no warning and no trophy use pending
// Leaf: ??0CTCInventoryTrade@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059EB0C, 316 bytes (`ret 4`); built for size with a frame pointer. Name: Ego_r.pdb 0x0061ABFB, FableWin.pdb
//   0x023047D2 (the parameter is a reference).
// Tables: this unit writes 0x01253034 (+0, 88 slots) and 0x0125301C (+0x130, 4 slots); both compared with Fable.exe slot by slot.
// Callees: NInventory::CTCInventoryBase::CTCInventoryBase(CThing&) 0x005BFF07; NHeroInformationScreens::CBase::CBase() 0x0066E734; the list base constructor
//   0x0042AB58; the default constructors of the maps 0x005B2706, 0x005B2724, 0x004DF86C, 0x005B2E6C, 0x005B2747; CWideString() 0x0099AED0.
// Shape: the members are constructed in declaration order; those the initialiser list does not name stay unset, as in Fable.exe.
// Class: engine/CTCInventoryTrade.h with the switches of the destructor 0x0059EC48.
#define FABLE_RETAIL_TRADE_DESTRUCTOR_PASS33
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYBASE_PASS22_DTOR
#define FABLE_RETAIL_CTCINVENTORYBASE_ONINITIALACTIVATE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_CTOR
#define FABLE_RETAIL_CTCINVENTORYTRADE_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYTRADE_VSLOTS3
#define FABLE_RETAIL_CTCINVENTORYTRADE_HISCREEN
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENINVENTORYPC
#define FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_PROCESSTRADEACTION
#define FABLE_RETAIL_CTCINVENTORYTRADE_ADDITEMTOINVENTORY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CTCInventoryTrade.h"
#include "engine/NUISystem_CComponent.h"

#pragma optimize("s", on)
CTCInventoryTrade::CTCInventoryTrade(CThing& thing)
    : NInventory::CTCInventoryBase(thing),
      WarningNeeded(false), TrophyUseNeeded(-1),
      TotNumClothesToSell(0), TotNumWeaponsToSell(0), TotNumItemsToSell(0),
      TotNumClothesToBuy(0), TotNumWeaponsToBuy(0), TotNumItemsToBuy(0),
      TotNumClothesWanted(0), TotNumWeaponsWanted(0), TotNumItemsWanted(0), TotSpecialItemsToBuy(0),
      InventoryTradeOpen(false), InventoryTradeInitialised(false),
      PMouse_Pointer(0), PTop_Level_List(0), PCurrentOpenTradeMenu(0)
{
}
