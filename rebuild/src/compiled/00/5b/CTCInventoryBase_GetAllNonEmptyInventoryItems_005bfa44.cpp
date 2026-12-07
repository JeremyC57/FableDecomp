// NInventory::CTCInventoryBase::GetAllNonEmptyInventoryItems(std::vector<NInventory::CItem>& items, bool includeAll) const -- appends every
//   category's non-empty stacks (all of them, or only the ones its item filter accepts) to `items`
// Leaf: ?GetAllNonEmptyInventoryItems@CTCInventoryBase@NInventory@@ABEXAAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BFA44, length 37 bytes; size TU. The catalog label "GetAllInventoryItemsOfType"
// is propagated from the twin 0x005BFA69; this body forwards to CCategory::GetAllNonEmptyInventoryItemsInCategory (vector&, bool)
// and ConfiscateAllItems (0x005BFA8E) calls it as (&items, true).
// Callees: CCategory::GetAllNonEmptyInventoryItemsInCategory @ 0x005BF97D (skips empty stacks; with includeAll false it also asks
// CItem @ 0x005BC729 whether the stack qualifies).
// Shape: the two pass-through pushes (`push dword ptr [esp+10h]` twice) keep the source argument order.
// Narrow respell (agent DEF39, 2026-12-07, landing def38's skipped add; R37-2 form): the self becomes the Ego_r.pdb + FableWin.pdb private const
//   ?GetAllNonEmptyInventoryItems@CTCInventoryBase@NInventory@@ABEXAAV?$vector@...@_N@Z (the spelling the landed OnSerialise 0x005BFD5E
//   already emits) with the PDB `std::vector<NInventory::CItem>&` parameter (stlport/fable_containers.h); was
//   ?GetAllNonEmptyInventoryItems@CTCInventoryBase_Retail@@QAEXAAUCItemVector@@_N@Z. Class, namespace, access, const and parameter type
//   only. The callee binder keeps the row-local CCategory_Retail spelling (0x005BF97D's own self is a stand-in, so typing that call would
//   give it another spelling): the vector is passed through the row-local CItemVector, as 0x005BFB01 does. Categories at +0x20.
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
namespace NInventory { class CItem; }                         // the PDB element class (named only)
struct CItemVector;                                            // std::vector<NInventory::CItem> (the callee's row-local spelling)
struct CCategory_Retail {
    unsigned char _body[0x2C];
    void GetAllNonEmptyInventoryItemsInCategory(CItemVector& items, bool includeAll);   // 0x005BF97D
};
struct CCategoryVector {
    CCategory_Retail* first;
    CCategory_Retail* last;
    CCategory_Retail* end_of_storage;
};
namespace NInventory {
class CTCInventoryBase {
    unsigned char   _pad_0x00[0x20];
    CCategoryVector Categories;                                  // +0x20
    void GetAllNonEmptyInventoryItems(std::vector<CItem>& items, bool includeAll) const;
};
}
void NInventory::CTCInventoryBase::GetAllNonEmptyInventoryItems(std::vector<CItem>& items, bool includeAll) const
{
    for (CCategory_Retail* it = Categories.first; it != Categories.last; ++it)
        it->GetAllNonEmptyInventoryItemsInCategory(reinterpret_cast<CItemVector&>(items), includeAll);
}
