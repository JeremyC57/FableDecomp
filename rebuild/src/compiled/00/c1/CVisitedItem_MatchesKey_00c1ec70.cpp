// CListItem::MatchesKey(long key) -- walks the key's matches through the item's claim source (FindNext fills two words), hands each pair back to the source and returns how many there were
// Leaf: ?MatchesKey@CListItem@@QAEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EC70, 113 bytes (`ret 4`). Descriptive name (no PDB covers this library): the
//   manifest's "Container_IterateAndCount" is a placeholder; the name follows the landed callers, the visitors
//   CCollectFreeMatchesA/B::Visit 0x00C10150 / 0x00C10190 (`if (item->MatchesKey(m_key)) ...`).
// Callees: the item's slot 5 (+0x14, the claim source, re-fetched for every call), the source's FindNext slot 10
//   (+0x28: key, &first, &second) and Process slot 8 (+0x20: first, second).
// Shape: a rotated `while (FindNext(...))` loop with the count in edi (`inc edi` scheduled before the re-fetch) and the
//   key in ebx; the two out-words live in the 8-byte frame, `first` above `second`.
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the class was CVisitedItem; it is the CListItem of the visitors' callers.
#include "libpk/CItemList.h"

long CListItem::MatchesKey(long key)
{
    long count = 0;
    long first, second;
    while (GetClaimSource()->FindNext(key, &first, &second)) {
        GetClaimSource()->Process(first, second);
        ++count;
    }
    return count;
}