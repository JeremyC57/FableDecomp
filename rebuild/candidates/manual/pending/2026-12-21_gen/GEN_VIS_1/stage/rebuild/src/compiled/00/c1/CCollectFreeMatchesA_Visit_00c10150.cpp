// CCollectFreeMatchesA::Visit(CListItem* item) -- visitor callback: when the item matches the visitor's key and its owner object has no claims (its claim source holds no group), append the item to the visitor's target list
// Leaf: ?Visit@CCollectFreeMatchesA@@UAEXPAUCListItem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 00C10150, 55 bytes (`ret 4`). Descriptive names (no PDB covers this library): the
//   manifest's "Inventory_CheckAllItems" is propagated. Slot 0 of vtable 0x012B2614 (slot 1 = deleting destructor 0x00C10820; base vtable
//   0x012B260C has _purecall in slot 0); constructor 0x00C106C0 stores (list, key) at +4/+8. The caller
//   0x00C104F0 builds it on the stack (0x00C10543) over a local typed list (vtable 0x012B1B78), passes it to the container's
//   enumerate slot 10 and then drains the list. 0x00C10150 and 0x00C10190 are byte-identical bodies of two
//   instantiations (target lists 0x012B1B78 / 0x012B1C40).
// Callees: CListItem::MatchesKey @ 0x00C1EC70, the item's slot 5 (+0x14, the claim source), the source's GetGroupCount slot 5 (+0x14), the target
//   list's Add (slot 9, +0x24).
#include "libpk/CItemList.h"                // CListItem, CClaimSource, CItemList (descriptive libpk models)
#include "engine/CItemVisitor.h"            // CItemVisitor and its visitors

void CCollectFreeMatchesA::Visit(CListItem* item)
{
    if (item->MatchesKey((long)m_key)) {
        if (item->GetClaimSource()->GetGroupCount() == 0)
            m_pList->Add(item);
    }
}