// NInventory::CCategory::GetNextOccupiedSlot(long index) const -- the first occupied slot behind `index`; when the category wraps its highlight cursor, the search goes on from the first slot up to `index`; `index` itself when nothing is found
// Leaf: ?GetNextOccupiedSlot@CCategory@NInventory@@ABEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BCF61, 129 bytes, `ret 4`; size-optimised TU. The twin of GetPreviousOccupiedSlot 0x005BCFE2.
// Shape: the upward scan compares an unsigned index with size() (`jae` / `jb`), the wrapped scan is a signed `j <= index` loop.
//   WrapHighlightCursor is read through the counted copy of PDef that GetPDef() returns.
#pragma optimize("s", on)
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_GETNEXTOCCUPIEDSLOT
#define FABLE_RETAIL_CCATEGORY_GETPDEF
#define FABLE_RETAIL_CINVENTORYCATEGORYDEF_PARENTDEF
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/_quarantine/CInventoryCategoryDef.h"
namespace NInventory {
long CCategory::GetNextOccupiedSlot(long index) const
{
    for (unsigned long i = index + 1; i < ItemsInCategory.size(); ++i) {
        if (ItemsInCategory[i].NumberOfItems != 0)
            return i;
    }
    if (GetPDef()->WrapHighlightCursor) {
        for (long j = 0; j <= index; ++j) {
            if (ItemsInCategory[j].NumberOfItems != 0)
                return j;
        }
    }
    return index;
}
}
