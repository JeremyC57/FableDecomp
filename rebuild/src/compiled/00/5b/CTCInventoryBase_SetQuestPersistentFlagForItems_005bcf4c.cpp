// NInventory::CTCInventoryBase::SetQuestPersistFlagForAllItems(bool) -- passes the flag on to SetQuestPersistentFlagForItems (0x005BCA05)
// Leaf: ?SetQuestPersistFlagForAllItems@CTCInventoryBase@NInventory@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BCF4C.
// Name: Ego_r.pdb 0x0061FE86 (5 bytes) + FableWin.pdb 0x0236E9FD. The landed caller 0x004B1D30 binds it.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_SETQUESTPERSISTENT
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_SETQUESTPERSISTENT
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::SetQuestPersistFlagForAllItems(bool flag)
{
    SetQuestPersistentFlagForItems(flag);
}
}
