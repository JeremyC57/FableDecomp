// NInventory::CTCInventoryBase::GetCategoryNameWithIndex(long index, CWideString& name) const -- copies the name of category `index` into `name`
// Leaf: ?GetCategoryNameWithIndex@CTCInventoryBase@NInventory@@QBEXJAAVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BDB68, 44 bytes, `ret 8`; size-optimised TU with a frame pointer.
// Callees: NInventory::CCategory::GetCategoryName 0x005BDAC5 (hidden result), CWideString::operator= 0x0099B7D0, ~CWideString 0x0099B510.
// Shape: the temporary lies in the argument slot of `index`.
#pragma optimize("s", on)
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CCATEGORY_GETCATEGORYNAME
#include "fable_string.h"
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::GetCategoryNameWithIndex(long index, CWideString& name) const
{
    name = Categories[index].GetCategoryName();
}
}
