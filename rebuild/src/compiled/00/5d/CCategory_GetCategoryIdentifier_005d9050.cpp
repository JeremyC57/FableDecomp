#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
// CTCInventoryItem::GetMaxNumberOfItems() const -- the most of this item an inventory may hold: its inventory def's MaxNumberItems, read through
//   a by-value copy of the def pointer (add-ref, read, release)
// Leaf: ?GetMaxNumberOfItems@CTCInventoryItem@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D9050, 32 bytes: `mov ecx,[ecx+0Ch]` (CTCInventoryItem::PDef), `inc [ecx+4]`, `mov esi,[ecx+40h]`
//   (CInventoryItemDef::MaxNumberItems), the inlined release (`dec` / `jne` / virtual slot 1), `mov eax,esi`.
// Identity (two sources): Ego_r.pdb 0x00559FA0 / FableWin.pdb 0x01E00D80 ?GetMaxNumberOfItems@CTCInventoryItem@@QBEJXZ, the const member
//   overload (Ego_r order after GetInventoryType 0x00559F80 = retail 0x005D9030, the landed twin whose form this row follows); the landed
//   binders 0x00849700 / 0x00849380 already call it so (reloc_bindings, CTCInventoryItem.h _GETMAXNUMBEROFITEMS_MEMBER).
// Name fix (agent BEH34 2026-12-07): was the stand-in free function `CCategory_GetCategoryIdentifier` (?CCategory_GetCategoryIdentifier@@YIHPAUCCategory@@@Z,
//   catalog NInventory::CCategory::GetCategoryIdentifier, propagated) over padded local structs; now the shared retail headers.
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM_PDEF
#define FABLE_RETAIL_CTCINVENTORYITEM_GETMAXNUMBEROFITEMS_MEMBER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINVENTORYITEMDEF_INVENTORY_TYPE
#define FABLE_RETAIL_CLOTHING_DEFS
#include "engine/CInventoryItemDef.h"
#include "engine/CTCInventoryItem.h"

long CTCInventoryItem::GetMaxNumberOfItems() const
{
    CDefPointer<const CInventoryItemDef> definition(PDef);
    return definition->MaxNumberItems;
}
