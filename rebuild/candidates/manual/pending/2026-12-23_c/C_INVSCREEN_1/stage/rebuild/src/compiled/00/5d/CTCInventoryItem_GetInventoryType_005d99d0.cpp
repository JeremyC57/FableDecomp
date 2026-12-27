// CTCInventoryItem::GetInventoryType(long defIndex) -- static: cache the defs for defIndex and return the TC interface of the inventory component that holds the item (the def's InventoryType), TCI_NULL when the def does not load
// Leaf: ?GetInventoryType@CTCInventoryItem@@SI?AW4ETCInterfaceType@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D99D0, 21 bytes, static `__fastcall` (defIndex in ecx straight on to CacheDef), `ret`:
//   `call CacheDef ; test al,al ; je ; mov eax,[0x013B8C18] ; mov eax,[eax+0x50] ; ret`.
// Identity (NF56, round 7, queue q10471): Ego_r.pdb 0x0055A9A0 + FableWin.pdb 0x01E03620 ?GetInventoryType@CTCInventoryItem@@SI?AW4ETCInterfaceType@@J@Z; engine/CTCInventoryItem.h (FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY) declares it at this
//   address. Re-authored: the landed July row was a free stand-in (GetInventoryCategory / FableGetInv) over made-up globals.
// Callees: CTCInventoryItem::CacheDef(long) 0x005D94B0 and the cached CInventoryItemDef 0x013B8C18 (overlay opt-in
//   FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF), its InventoryType field +0x50 (engine/CInventoryItemDef.h).
// Unit (account C, 2026-12-27): thin row of CTCInventoryItem::IsClothing 0x005D9C60, whose file defines this function and expands it.
#include "../src/compiled/00/5d/CTCInventoryItem_IsClothing_005d9c60.cpp"
