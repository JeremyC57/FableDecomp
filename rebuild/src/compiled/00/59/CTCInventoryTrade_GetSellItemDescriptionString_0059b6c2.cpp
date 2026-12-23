// CTCInventoryTrade::GetSellItemDescriptionString() -- returns the trade TU's anonymous-namespace UI name string SELL_ITEM_DESC_STRING
// Leaf: ?GetSellItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059B6C2, 6 bytes: mov eax,0013B8B7Ch ; ret
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetSellItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ (public static); Ego_r places
//   the six string getters 6 bytes apart in this order, as retail 0x0059B6BC..0x0059B6DA; the landed caller 0x0041E6D3 binds this spelling here.
//   Was the shared stand-in `AddChildPrimitive` (31 rows, a strong duplicate).
// Data: SELL_ITEM_DESC_STRING 0x013B8B7C, an anonymous-namespace CCharString of the same original file; its initializer is the landed row 0x0121AA00.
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
extern CCharString SELL_ITEM_DESC_STRING;    // 0x013B8B7C
}

const CCharString& __fastcall CTCInventoryTrade::GetSellItemDescriptionString()
{
    return SELL_ITEM_DESC_STRING;
}
