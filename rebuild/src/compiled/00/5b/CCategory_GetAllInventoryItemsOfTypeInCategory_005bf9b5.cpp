// NInventory::CCategory::GetAllInventoryItemsOfTypeInCategory(long itemType, std::vector<NInventory::CItem>& items) const -- appends every
//   non-empty stack of `itemType` in this category to `items`
// Leaf: ?GetAllInventoryItemsOfTypeInCategory@CCategory@NInventory@@QBEXJAAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF9B5, 46 bytes, thiscall `ret 8`; size-optimised TU.
// Retail bytes:  push esi ; push edi ; mov edi,ecx ; mov esi,[edi+8] ; jmp C ; L: cmp dword ptr [esi+4],0 ; je N ; mov eax,[esi] ;
//   cmp eax,[esp+0Ch] ; jne N ; mov ecx,[esp+10h] ; push esi ; call push_back ; N: add esi,14h ; C: cmp esi,[edi+0Ch] ; jb L ; pop edi ;
//   pop esi ; ret 8
// Callee: std::vector<NInventory::CItem>::push_back 0x005C2996 (out of line in this TU: FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE).
// Port (agent DEF43, 2026-12-07; DEF42 HELD, the ??1CItemVector emitter chain): from the stand-in ?GetAllInventoryItemsOfTypeInCategory@
//   CCategory_Methods@@QAEXJPAUCItemVectorCalls@@@Z onto engine/CCategory.h's PASS22 NInventory::CCategory (ItemsInCategory +0x08) with the
//   add-only opt-in FABLE_RETAIL_CCATEGORY_ITEMSOFTYPE (Ego_r.pdb + FableWin.pdb public const spelling), and the shared NInventory::CItem.
//   The made-up ?PushBack@CItemVectorCalls@@ binder goes from this row (0x005BF97D still emits it).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ITEMSOFTYPE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "engine/NInventory_CTCInventoryBase.h"

namespace NInventory {
void CCategory::GetAllInventoryItemsOfTypeInCategory(long itemType, std::vector<CItem>& items) const
{
    for (std::vector<CItem>::const_iterator it = ItemsInCategory.begin(); it < ItemsInCategory.end(); ++it) {
        if (!it->IsSlotEmpty() && it->ItemType == itemType)
            items.push_back(*it);
    }
}
}
