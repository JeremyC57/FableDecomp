// CTCInventoryBase::DeselectAll() -- clears the selection of every category (selected slot -1, highlighted slot 0)
// Leaf: ?DeselectAll@CTCInventoryBase@NInventory@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BCCF1, length 60 bytes.
// Callees: none (CCategory::DeselectSelectedItem is expanded). Callers: 0x005B49B9.
// Pragma: optimize("s", on) -- size TU (`push 2Ch ; pop edi` divisor, `or [eax+20h],-1` / `and [eax+24h],0` stores).
// Shape: the stores may alias the vector, so the first element and size() are re-read every iteration and `this` stays in ecx.
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTION
#define FABLE_RETAIL_CCATEGORY_DESELECTSELECTEDITEM
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::DeselectAll()
{
    for (unsigned long i = 0; i < Categories.size(); ++i)
        Categories[i].DeselectSelectedItem();
}
}
