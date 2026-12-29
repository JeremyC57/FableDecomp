// PKCHandleBasedMemoryPool::ResizeArea(CHeader* area, long newSize) -- shrink an area to newSize: more than a header's worth of spare bytes becomes a new free area after it, otherwise the spare is kept as the area's padding
// Leaf: ?ResizeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@J@Z
// Name: descriptive (libpk has no PDB or RTTI): Ego_r.pdb names this function ResizeArea in the engine twin, CHandleBasedMemoryPool; the callers
//   0x00C28580 and 0x00C28B80 spell it so. It had the generated link-only name ResizeArea_00c28290 while it shared a class name with the engine's 0x00A02410.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C28290, 71 bytes (`ret 8`). The libpk build of the engine's
//   CHandleBasedMemoryPool::ResizeArea (engine copy 0x00A02410: an unsigned spare test and the header built inline);
//   the manifest's "Thiscall_BlockAllocationShrink" is propagated.
// Callees: CreateArea @ 0x00C27EA0 (at `area + newSize + 0x20`, the spare bytes, between the area and its physical
//   successor), InsertFreeArea @ 0x00C27EF0.
// Shape: the spare is SIGNED here (`cmp eax,20h ; jle`); each arm stores the new size and has its own epilogue, the
//   small-spare arm then the padding word.
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

void PKCHandleBasedMemoryPool::ResizeArea(CHeader* area, long newSize)
{
    long spare = area->Size - newSize;
    if (spare > (long)sizeof(CHeader)) {
        InsertFreeArea(CreateArea((char*)area + newSize + sizeof(CHeader), spare, area, area->NextContiguous));
        area->Size = newSize;
    } else {
        area->Size = newSize;
        area->Padding = (short)spare;
    }
}
