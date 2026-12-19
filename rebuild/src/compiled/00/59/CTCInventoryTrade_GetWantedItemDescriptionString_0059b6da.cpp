// CTCInventoryTrade::GetWantedItemDescriptionString() -- returns the trade TU's anonymous-namespace UI name string WANTED_ITEM_DESC_STRING
// Leaf: ?GetWantedItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059B6DA, 6 bytes: mov eax,0013B8B84h ; ret
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetWantedItemDescriptionString@CTCInventoryTrade@@SIABVCCharString@@XZ (public static); Ego_r places
//   the six string getters 6 bytes apart in this order, as retail 0x0059B6BC..0x0059B6DA; the landed caller 0x0041E6D3 binds this spelling here.
//   Was the shared stand-in ?AddChildPrimitive@@YIHXZ (31 rows, a strong duplicate).
// Fidelity: the string object lives in the trade TU's anonymous namespace (staticinit row of WANTED_ITEM_DESC_STRING), which this row cannot name,
//   so the reference keeps HEAD's typed-in address (baked_address, unchanged from HEAD).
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

const CCharString& __fastcall CTCInventoryTrade::GetWantedItemDescriptionString()
{
    return *reinterpret_cast<const CCharString*>(0x013B8B84);
}
