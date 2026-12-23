// CTCInventoryTrade::GetBuyItemIconString() -- returns the trade TU's anonymous-namespace UI name string BUY_ITEM_ICON_STRING
// Leaf: ?GetBuyItemIconString@CTCInventoryTrade@@SIABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059B6C8, 6 bytes: mov eax,0013B8B8Ch ; ret
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetBuyItemIconString@CTCInventoryTrade@@SIABVCCharString@@XZ (public static); Ego_r places
//   the six string getters 6 bytes apart in this order, as retail 0x0059B6BC..0x0059B6DA; the landed caller 0x0041E6D3 binds this spelling here.
//   Was the shared stand-in `AddChildPrimitive` (31 rows, a strong duplicate).
// Data: BUY_ITEM_ICON_STRING 0x013B8B8C, an anonymous-namespace CCharString of the same original file; its initializer is the landed row 0x0121AA74.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_CATEGORYIDENTIFIER
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_ITEMSTRINGS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryTrade.h"

namespace {
extern CCharString BUY_ITEM_ICON_STRING;    // 0x013B8B8C
}

const CCharString& __fastcall CTCInventoryTrade::GetBuyItemIconString()
{
    return BUY_ITEM_ICON_STRING;
}
