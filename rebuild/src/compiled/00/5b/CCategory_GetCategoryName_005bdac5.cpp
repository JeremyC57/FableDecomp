// NInventory::CCategory::GetCategoryName() const -- the name of the thing the category belongs to; without one the text of the category def, else the empty string
// Leaf: ?GetCategoryName@CCategory@NInventory@@QBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BDAC5, 136 bytes, `ret 4` (hidden CWideString result); size-optimised TU.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (PAssociatedThing, twice), NInventory::CTCInventoryBase::GetInventoryText 0x005BD273,
//   its virtual slot 76 GetCategoryNameFromAssociation, CWideString(const CWideString&) 0x0099B720 on CWideString::NullString 0x013BCA24.
// Shape: CategoryName is tested through one counted copy of PDef, released before the branch, and read again through a second one that lives
//   across the text call.
#pragma optimize("s", on)
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#define FABLE_RETAIL_CCATEGORY_GETCATEGORYNAME
#define FABLE_RETAIL_CCATEGORY_GETPDEF
#define FABLE_RETAIL_CINVENTORYCATEGORYDEF_PARENTDEF
#include "fable_string.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/_quarantine/CInventoryCategoryDef.h"
namespace NInventory {
CWideString CCategory::GetCategoryName() const
{
    if (PAssociatedThing.Get() == 0) {
        if (GetPDef()->CategoryName != 0)
            return PInventory->GetInventoryText(GetPDef()->CategoryName);
        return CWideString::NullString;
    }
    return PInventory->GetCategoryNameFromAssociation(PAssociatedThing.Get());
}
}
