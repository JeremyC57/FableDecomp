// CTCInventory::Copy(const CTCBase& other) -- copies the inventory base, then the quick-access item list
// Leaf: ?Copy@CTCInventory@@UAEXABVCTCBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00583A6D, 37 bytes; size-optimised TU. Calls NInventory::CTCInventoryBase::Copy 0x005BFB96 qualified,
//   then vector<long>::operator= 0x00454886 on QuickAccessItems (+0x148).
// Port (agent DEF45, 2026-12-07, the stale ?Copy@CTCInventoryBase@@QAEXPBVCTCBase@@@Z line at 0x005BFB96, landing def44
//   DERIVED_skipped_conflict): onto engine/CTCInventory.h ORIGINAL_COMPLETE_CLASS_PASS22 (with the complete-method
//   NInventory_CTCInventoryBase.h set the 0x005CD2FE destructor uses) and fable_containers.h FABLE_RETAIL_STLP_VECTOR_ASSIGN (operator=
//   out of line, as retail calls it). The self moves to the Ego_r + FableWin public virtual reference spelling; was the row-local model
//   ?Copy@CTCInventory@@QAEXPBVCTCBase@@@Z with a made-up pointer-taking base Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS
#define FABLE_RETAIL_CTCINVENTORYBASE_SERIALISED_PASS27
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"
void CTCInventory::Copy(const CTCBase& other)
{
    NInventory::CTCInventoryBase::Copy(other);
    QuickAccessItems = static_cast<const CTCInventory&>(other).QuickAccessItems;
}
