// CMemoryAllocatorVariableSize::GetAllocatedArea(long index) -- publish the alignment pair to the area-header globals, then walk every chunk's allocated-area list counting areas; the data pointer (area + the aligned header size) of the index-th area, or null
// Leaf: ?GetAllocatedArea@CMemoryAllocatorVariableSize@@UAEPAXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A652D0, 96 bytes, `ret 4`. Name: Ego_r.pdb ?GetAllocatedArea@CMemoryAllocatorVariableSize@@UAEPAXJ@Z;
//   the catalog label agrees (twin of the landed CMemoryAllocatorFixedSize::GetAllocatedArea 0x00A66100).
// Layout: Ego_r.pdb CMemoryAllocatorBase Alignment +0xC14, AlignmentShift +0xC18; CMemoryAllocatorVariableSize PFirstChunk
//   +0xC1C; CMemoryAreaChunk PNextChunk +0x20, PFirstAllocatedArea +0x30; CMemoryArea PNextArea +0.
// Globals: 0x013D28D8 / 0x013D28D4 take AlignmentShift / Alignment.
// Shape: the members stored straight to the globals and the aligned header size read back FROM THE GLOBALS on the found
//   exit (VC forwards the stored registers: Alignment stays in ebx, the index is loaded lazily into edi); the local-copy form
//   of the landed GetAllocationSizeIncludingHeader swaps ebx/edi here. The count is compared with the index at the top of
//   the inner walk.
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#include "engine/CMemoryAllocatorVariableSize.h"

void* CMemoryAllocatorVariableSize::GetAllocatedArea(long index)
{
    SetCurrentAlignment();
    long count = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk) {
        for (CMemoryArea* area = chunk->PFirstAllocatedArea; area; area = area->PNextArea) {
            if (count == index)
                return area->GetDataStart();
            ++count;
        }
    }
    return 0;
}
