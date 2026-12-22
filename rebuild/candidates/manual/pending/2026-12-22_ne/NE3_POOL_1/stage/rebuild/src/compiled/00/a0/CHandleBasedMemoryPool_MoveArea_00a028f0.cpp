// CHandleBasedMemoryPool::MoveArea(CHeader* source, CHeader* dest) -- defragmentation step: copy the resource's bytes into the free area `dest` (virtual slot 1), take `dest` off its free list, trim it to the source size, move the header fields and the handle table entry across, adjust the allocated-size padding difference and free `source`
// Leaf: ?MoveArea@CHandleBasedMemoryPool@@AAEXPAVCHeader@1@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A028F0, 163 bytes, `ret 8`.
// Callees: this pool's virtual slot 1 (+4: move the resource bytes; arguments resource, handle, from, to, size),
//   CHandleBasedMemoryPool::ResizeArea @ 0x00A02410 and CHandleBasedMemoryPool::InsertFreeArea @ 0x00A01DA0 (both landed).
// Layout: Ego_r.pdb CHandleBasedMemoryPool names (AllocatedSize +0x10, FreeLists +0x38, Handles +0x438: the first word of
//   retail's 12-byte CArray is the slot array); engine/CHandleBasedMemoryPool.h flattens the vptr into a `void*`, so the
//   virtual slot needs the local polymorphic model (as in the landed ValidateResources 0x00A02AD0). CHeader is the
//   Ego_r.pdb 32-byte record (Resource, Handle, Size, Padding, Status, Locked, RefAvailable, NextAvailable,
//   PrevContiguous, NextContiguous).
// Shape: the free-list unlink of `dest` is an inline member (`if (RefAvailable && Status == 'N')`, one zero register for
//   the status and both link clears); the padding adjustment is `AllocatedSize += dest->Padding - source->Padding`.
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names).
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_RESIZEAREA
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::MoveArea(CHeader* source, CHeader* dest)
{
    long size = source->Size;
    MoveResource(source->Resource, source->Handle, (char*)source + 0x20, (char*)dest + 0x20, size);
    RemoveFreeArea(dest);
    ResizeArea(dest, size);
    dest->Resource = source->Resource;
    dest->Status = source->Status;
    dest->Handle = source->Handle;
    dest->Locked = source->Locked;
    Handles[source->Handle].Header = dest;
    AllocatedSize += dest->Padding - source->Padding;
    source->Status = 'N';
    InsertFreeArea(source);
}