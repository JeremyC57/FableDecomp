// CHandleBasedMemoryPool::InsertFreeArea(CHeader* area) -- fold the area's padding into its size, link it at the head of the free list for its size bucket (size >> 9, capped at 255), and raise LargestFreeArea
// Leaf: ?InsertFreeArea@CHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A01DA0, length 81 bytes.
// Callees: none. Shape: the padding sign-extended (`movsx`), the bucket index unsigned (`shr ; cmp ,0FFh ; jb`), the bucket address kept in edx and stored as the back link,
// the old head's back link pointed at the area's next field (edi), the signed compare with LargestFreeArea (`jge`), `ret 4`.
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names).
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::InsertFreeArea(CHeader* area)
{
    area->Size += area->Padding;
    area->Padding = 0;
    unsigned long bucket = (unsigned long)area->Size >> 9;
    if (bucket >= 255)
        bucket = 255;
    CHeader** list = &FreeLists[bucket];
    area->RefAvailable = list;
    CHeader* head = *list;                         // read once, after the back link store (retail tests the loaded value after the store through the area)
    area->NextAvailable = head;
    if (head)
        head->RefAvailable = &area->NextAvailable;
    *list = area;
    if (LargestFreeArea < area->Size)
        LargestFreeArea = area->Size;
}