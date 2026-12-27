// CTCInventoryItem::IsClothing(long defIndex) -- static: whether the item def for defIndex is a clothing item (its inventory interface type is 0x12); false when the def cannot be cached
// Leaf: ?IsClothing@CTCInventoryItem@@SI_NJ@Z
// Retail: Fable.exe @ 0x005D9C60, 41 bytes (+7 int3). Ego_r.pdb `?IsClothing@CTCInventoryItem@@SI_NJ@Z` (static __fastcall,
// defIndex in ecx, passed straight on to CacheDef; `ret`).
// Callee: CTCInventoryItem::CacheDef(long) @ 0x005D94B0 (static `__fastcall` bool). Global: 0x013B8C18 the cached
// CInventoryItemDef (engine/CInventoryItemDef.h: InventoryType +0x50, an ETCInterfaceType kept as bytes in the header).
// Shape: speed TU; the static GetInventoryType(long) (out of line in Ego_r, 0x0055A9A0 there) is inlined with its two
// returns, and the `== 0x12` test is tail-duplicated into both without being folded on the miss path
// (`xor eax,eax ; xor ecx,ecx ; cmp eax,12h ; sete cl`).
// Unit (account C, 2026-12-27): GetInventoryType 0x005D99D0 stands in this file too, on the shared header, so that the compiler can expand it below; its row includes this file.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#define FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF
#define FABLE_RETAIL_CTCINVENTORYITEM_ISCLOTHING
#define FABLE_RETAIL_PASS22_INVENTORY_ITEMS_ORIGINAL_ENUM
#define FABLE_RETAIL_CLOTHING_DEFS
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EUIInventoryCategory.h"
#include "engine/CDefPointer.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CTCInventoryItem.h"

ETCInterfaceType __fastcall CTCInventoryItem::GetInventoryType(long defIndex)
{
    if (CacheDef(defIndex))
        return *(const ETCInterfaceType*)MostRecentInventoryItemDef->InventoryType;
    return TCI_NULL;
}

bool __fastcall CTCInventoryItem::IsClothing(long defIndex)
{
    return GetInventoryType(defIndex) == TCI_INVENTORY_CLOTHING;
}
