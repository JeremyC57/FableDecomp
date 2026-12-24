// CMemoryAllocatorVariableSize::Deallocate(void* block) -- free the area of this block; a chunk without allocated areas is deleted,
// unless it is permanent.
// Leaf: ?Deallocate@CMemoryAllocatorVariableSize@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A65A50, 78 bytes; slot 1 of the table 0x0129DB1C.
// Callees: CMemoryAreaChunk::FreeArea 0x00A658E0 (thiscall on the chunk), DeleteChunk 0x00A65390 (thiscall on `this`).
// Shape: `this` in edi, the chunk in esi, `ret 4`. The area header stands in front of the block; its size is rounded up with the
//   alignment that SetCurrentAlignment has just stored (0x013D28D8, 0x013D28D4).
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_DELETECHUNK
#include "engine/CMemoryAllocatorVariableSize.h"

void CMemoryAllocatorVariableSize::Deallocate(void* block)
{
    SetCurrentAlignment();
    CMemoryArea* area = (CMemoryArea*)((char*)block - CMemoryArea::GetHeaderSize());
    CMemoryAreaChunk* chunk = area->PParentChunk;
    chunk->FreeArea(area);
    if (chunk->NoAllocatedAreas == 0 && !chunk->Permanent)
        DeleteChunk(chunk);
}
