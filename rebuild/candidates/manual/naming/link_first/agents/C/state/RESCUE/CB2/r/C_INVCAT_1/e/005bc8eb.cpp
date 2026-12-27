// CCategory::GetNumberOfSlotsBetweenIndexesInDirection(long, long, long) const -- steps from one slot index to another in the given direction, wrapping at both ends, and counts the steps
// Leaf: ?GetNumberOfSlotsBetweenIndexesInDirection@CCategory@NInventory@@ABEJJJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC8EB, length 73 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
// Callees: none. The wrap tests are signed (`jl` / `jge`) against the slot count, so size() is converted to long.
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_SLOTSBETWEENINDEXES
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
long CCategory::GetNumberOfSlotsBetweenIndexesInDirection(long fromIndex, long toIndex, long direction) const
{
    long count = 0;
    long index = fromIndex;
    while (index != toIndex) {
        index += direction;
        if (index >= (long)ItemsInCategory.size())
            index = 0;
        else if (index < 0)
            index = (long)ItemsInCategory.size() - 1;
        ++count;
    }
    return count;
}
}
