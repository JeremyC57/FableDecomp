// CHandleBasedMemoryPool::Defragment() -- full defragment: unless shut down, disabled or locked, slide every allocated area down to the next free offset (moving its resource bytes through the virtual MoveResource and re-pointing its handle), rebuild the header chain, then turn the tail into one free area and re-insert it
// Leaf: ?Defragment@CHandleBasedMemoryPool@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02730, length 380 bytes (Ego_r.pdb `?Defragment@CHandleBasedMemoryPool@@QAEXXZ`).
// Callees: KERNEL32 EnterCriticalSection (IAT 0x0143FE0C) / LeaveCriticalSection (IAT 0x0143FE10), this pool's virtual
//   slot 1 MoveResource(void* resource, long handle, void* from, void* to, unsigned long size), InsertFreeArea(CHeader*)
//   @ 0x00A01DA0.
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names, retail layout).
// Shape: BeginCritical(false)/EndCritical inline; the walk keeps the running offset and the last moved header; an area
//   that is already in place is skipped without becoming the new predecessor; header fields are written in retail's order; the free lists are cleared with memset (a
//   for loop also gives `rep stosd` but loads edi before ecx).
#include <string.h>
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_INITIALISE
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::Defragment()
{
    if (ShutdownFlag || !EnableDefrag)
        return;
    BeginCritical(false);
    if (LockCount <= 0) {
        CHeader* prev = 0;
        unsigned long offset = 0;
        CHeader* area = (CHeader*)Buffer;
        while (area) {
            CHeader* next = area->NextContiguous;
            if (!area->RefAvailable) {
                CHeader* dest = (CHeader*)((char*)Buffer + offset);
                long size = area->Size;
                unsigned char locked = area->Locked;
                if (area != dest || area->Padding != 0) {
                    long handle = area->Handle;
                    void* resource = area->Resource;
                    Handles[handle].Header = 0;
                    MoveResource(resource, handle, area + 1, dest + 1, size);
                    Handles[handle].Header = dest;
                    dest->Size = size;
                    dest->Resource = resource;
                    dest->Handle = handle;
                    dest->Padding = 0;
                    dest->Status = 'T';
                    dest->Locked = locked;
                    dest->RefAvailable = 0;
                    dest->NextAvailable = 0;
                    dest->PrevContiguous = prev;
                    dest->NextContiguous = 0;
                    if (prev)
                        prev->NextContiguous = dest;
                    prev = dest;
                }
                offset += size + sizeof(CHeader);
            }
            area = next;
        }
        AllocatedSize = offset;
        memset(FreeLists, 0, sizeof(FreeLists));
        unsigned long remaining = PoolSize - offset;
        if (remaining > sizeof(CHeader)) {
            CHeader* freeArea = (CHeader*)((char*)Buffer + offset);
            freeArea->Size = remaining - sizeof(CHeader);
            freeArea->Padding = 0;
            freeArea->Status = 'N';
            freeArea->Locked = 0;
            freeArea->PrevContiguous = prev;
            freeArea->NextContiguous = 0;
            freeArea->Resource = 0;
            if (prev)
                prev->NextContiguous = freeArea;
            InsertFreeArea(freeArea);
        }
    }
    EndCritical();
}