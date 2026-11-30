// NInventory::CCategory::GetNextOccupiedSlot(long index) const -- the first occupied inventory slot after `index`; when the category wraps its
//   highlight cursor, continue from slot 0 up to `index`; `index` itself when nothing is found
// Leaf: ?GetNextOccupiedSlot@CCategory@NInventory@@ABEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BCF61, length 129 bytes (ret 4); size-optimised TU (`push 14h ; pop edi` divisors).
// Callees: CInventoryCategoryDef virtual slot 1 (+0x04, destroy) when the def's count drops to zero.
// Shape: the upward scan compares an UNSIGNED index with size() (`jae`/`jb`), recomputing size() every step; WrapHighlightCursor (+0x46)
//   is read through the by-value GetPDef() copy (`inc [ecx+4]` under a null test, the byte kept in bl across the release); the wrapped
//   scan is a SIGNED `i <= index` loop.
// Header port (NF550, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the CCategory_Retail / CDefPointer / CDefRef /
//   CInventoryCategoryDef_Retail / CItemVector stand-ins replaced by engine/CCategory.h (PASS22) with the switch set of the landed caller
//   0x005BD054 HighlightNextItem (CCATEGORY_GETNEXTOCCUPIEDSLOT declares this private const member; CCATEGORY_GETPDEF and
//   CDEFPOINTER_RELEASE_POINTEE give the counted PDef copy in retail's order). Defined on the real class in the Ego_r.pdb / FableWin.pdb
//   spelling ?GetNextOccupiedSlot@CCategory@NInventory@@ABEJJ@Z, which the table already binds to this address (witness 0x005BD054). Was
//   ?GetNextOccupiedSlot@CCategory_Retail@@QAEJJ@Z.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_UNIQUEITEMCOUNT
#define FABLE_RETAIL_CCATEGORY_GETNEXTOCCUPIEDSLOT
#define FABLE_RETAIL_CCATEGORY_GETPDEF
#define FABLE_RETAIL_CINVENTORYCATEGORYDEF_PARENTDEF
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/_quarantine/CInventoryCategoryDef.h"
#pragma optimize("s", on)   // after the includes (F519-3)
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
