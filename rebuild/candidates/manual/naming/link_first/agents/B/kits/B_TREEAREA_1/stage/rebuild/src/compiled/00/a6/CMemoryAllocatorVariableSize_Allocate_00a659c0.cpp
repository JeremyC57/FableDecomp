// CMemoryAllocatorVariableSize::Allocate(unsigned long) -- allocate an aligned area, growing the chunk list when needed.
// Leaf: ?Allocate@CMemoryAllocatorVariableSize@@UAEPAXK@Z
// Retail: 0x00a659c0, 140 bytes, virtual thiscall.
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_TREEAREA_BODY
#include "engine/CMemoryAllocatorVariableSize.h"
// GetTreeAreaWithSizeGreaterThanOrEqualTo (0x00A64C10): the header body (TREEAREA_BODY opt-in), one pick-any copy shared with its row.
void* CMemoryAllocatorVariableSize::Allocate(unsigned long size)
{
    SetCurrentAlignment();
    CMemoryArea* parea = AllocateMemoryFromExistingChunks(size);
    if (!parea) {
        if (NewChunk(size))
            parea = AllocateMemoryFromExistingChunks(size);
    }
    if (parea)
        return parea->GetDataStart();
    return 0;
}