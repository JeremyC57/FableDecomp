// CHandleBasedMemoryPool::ResizeArea(CHeader* area, long newSize) -- shrink an area: when more than a header's worth (32 bytes) is spare, carve a new free area after `newSize` bytes, link it physically and insert it in the free lists; otherwise keep the spare bytes as the area's padding
// Leaf: ?ResizeArea@CHandleBasedMemoryPool@@AAEXPAVCHeader@1@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02410, length 96 bytes.
// Callees: CHandleBasedMemoryPool::InsertFreeArea @ 0x00A01DA0 (on `this`). Shape: the spare computed unsigned (`cmp edx,20h ; jbe`), the new header at `area + newSize + 32`
// (`lea eax,[esi+ebx+20h]`), its words stored with a zero register (the type byte 'N' as an immediate), the physical successor kept in edi and re-linked after the test, `ret 8`.
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names).
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_RESIZEAREA
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::ResizeArea(CHeader* area, long newSize)
{
    unsigned long spare = area->Size - newSize;
    if (spare > 0x20) {
        CHeader* fresh = (CHeader*)((char*)area + newSize + 0x20);
        CHeader* next = area->NextContiguous;
        fresh->Size = spare - 0x20;
        fresh->Padding = 0;
        fresh->Status = 'N';
        fresh->Locked = 0;
        fresh->PrevContiguous = area;
        fresh->NextContiguous = next;
        fresh->Resource = 0;
        area->NextContiguous = fresh;
        if (next)
            next->PrevContiguous = fresh;
        InsertFreeArea(fresh);
        area->Size = newSize;
    } else {
        area->Size = newSize;
        area->Padding = (short)spare;
    }
}