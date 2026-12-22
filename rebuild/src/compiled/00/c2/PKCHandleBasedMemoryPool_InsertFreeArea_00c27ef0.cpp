// PKCHandleBasedMemoryPool::InsertFreeArea_00c27ef0(CHeader* area) -- fold the area's padding into its size (a compound add on the member: the padding converted first), push it on the free list for its size bucket (size >> 9, capped at 255; the lists at +0x3c) with the back link maintained, and raise the largest-free-area word (+0x1c) when it is bigger
// Leaf: ?InsertFreeArea_00c27ef0@PKCHandleBasedMemoryPool@@QAEXPAUCHeader@@@Z
// Vendor naming wave V1 (one address, one name): 0x00C27EF0 ?InsertFreeArea_00c27ef0@PKCHandleBasedMemoryPool@@QAEXPAUCHeader@@@Z (was ?InsertFreeArea@PKCHandleBasedMemoryPool@@QAEXPAUSFreeArea_00c27ef0@@@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27EF0, length 96 bytes.
// Shape: `movsx` of the padding short, `shr edx,9 ; cmp edx,0FFh ; jb`, `lea edx,[ecx+edx*4+3Ch]`, `ret 4`.
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

void PKCHandleBasedMemoryPool::InsertFreeArea_00c27ef0(CHeader* area)
{
    area->Size += area->Padding;
    long size = area->Size;
    unsigned long bucket = (unsigned long)size >> 9;
    area->Padding = 0;
    if (bucket >= 0xff)
        bucket = 0xff;
    CHeader** head = &FreeLists[bucket];
    area->RefAvailable = head;
    CHeader* old = *head;
    area->NextAvailable = old;
    if (old)
        old->RefAvailable = &area->NextAvailable;
    *head = area;
    if (LargestFreeArea < area->Size)
        LargestFreeArea = area->Size;
}
