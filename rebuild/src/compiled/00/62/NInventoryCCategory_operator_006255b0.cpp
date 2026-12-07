// NInventory::CCategory::operator=(const CCategory& other) -- memberwise copy of an inventory category: associated-thing pointer, item vector, category def pointer, inventory, indices and flags
// Leaf: ??4CCategory@NInventory@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006255B0, length 120 bytes (+8 int3 padding), `ret 4`, returns this.
// Label correction: the catalog row says "CTCHero::Copy" (CTCHero::Copy is `void Copy(const CTCBase&)`), but the body returns
// `this` and is called per element of a 0x2C-byte record array (the copy loop at 0x00625830 steps both pointers by 0x2C):
// the record is NInventory::CCategory (Ego_r.pdb, 0x30 with a 16-byte vector; 0x2C in retail).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 (the inline FableWin.pdb
// CIntelligentPointer<CThing>::operator=, FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN), the out-of-line
// std::vector<NInventory::CItem>::operator= @ 0x005C1F42 (declared by FABLE_RETAIL_STLP_VECTOR_ASSIGN), the inline CDefPointer operator=
// (release through slot 1, cleared inside the null test, then AddRef of the new def).
// Port (agent DEF41, 2026-12-07; DEF40 NAME_FIXES): the row-local CBaseIntelligentPointer / CDefPointer / CItem / CItemVector / CCategory
// stand-ins are replaced by engine/CCategory.h's complete NInventory::CCategory (FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22,
// retail 0x2C layout; the out-of-line operator= declared by FABLE_RETAIL_CCATEGORY_ASSIGN_DECL), so the item-vector assignment binds the
// STLport ??4?$vector@VCItem@NInventory@@...@std@@QAEAAV01@ABV01@@Z (0x005C1F42's self in the same run), not the made-up ??4CItemVector@@.
// Layout: PAssociatedThing +0x00 (CIntelligentPointer<CThing>, vptr + item), ItemsInCategory +0x08, PDef +0x14, PInventory +0x18,
// GlobalDefIndex +0x1C, SelectedItemIndex +0x20, HighlightedItemIndex +0x24, Selected +0x28, DisplayItems +0x29.
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ASSIGN_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CCategory.h"

namespace NInventory {
CCategory& CCategory::operator=(const CCategory& other)
{
    PAssociatedThing = other.PAssociatedThing;
    ItemsInCategory = other.ItemsInCategory;
    PDef = other.PDef;
    PInventory = other.PInventory;
    GlobalDefIndex = other.GlobalDefIndex;
    SelectedItemIndex = other.SelectedItemIndex;
    HighlightedItemIndex = other.HighlightedItemIndex;
    Selected = other.Selected;
    DisplayItems = other.DisplayItems;
    return *this;
}
}
