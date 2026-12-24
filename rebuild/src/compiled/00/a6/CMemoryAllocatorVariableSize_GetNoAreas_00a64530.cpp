// CMemoryAllocatorVariableSize::GetNoFreeAreas() -- the number of free areas in all chunks.
// Leaf: ?GetNoFreeAreas@CMemoryAllocatorVariableSize@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A64530, 48 bytes; slot 8 of the table 0x0129DB1C. Name: Ego_r.pdb and FableWin.pdb.
// Shape: no frame; the current alignment is set first (0x013D28D8, 0x013D28D4), as in the class's other public methods.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#include "engine/CMemoryAllocatorVariableSize.h"

unsigned long CMemoryAllocatorVariableSize::GetNoFreeAreas()
{
    SetCurrentAlignment();
    unsigned long total = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk)
        total += chunk->NoFreeAreas;
    return total;
}
