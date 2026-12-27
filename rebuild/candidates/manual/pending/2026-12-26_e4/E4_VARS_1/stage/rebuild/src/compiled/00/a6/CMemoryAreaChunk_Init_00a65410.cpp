// CMemoryAreaChunk::Init(void*, long, CMemoryAllocatorVariableSize*) -- set up a chunk over a raw block: clear the lists and counters, turn the whole block into one free area and file it in the free list
// Leaf: ?Init@CMemoryAreaChunk@CMemoryAllocatorVariableSize@@QAEXPAXJPAV2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A65410, 112 bytes (padding included).
// Shape: the parent pointer first, then the list heads (+0x20..+0x30) and counters (+4, +8, +0x10,
// +0x14) zeroed from one register; the first CMemoryArea sits at the start of the block and gets
// size - CMemoryArea::GetHeaderSize() (the `add 1Fh ; shr cl ; shl cl` rounding with the
// alignment globals 0x013D28D4/0x013D28D8); TotalDataSize takes that size, FreeDataSize is 0 until
// InsertAreaIntoFreeList (0x00A650F0) adds the area. Layouts from the PDB (CMemoryAreaChunk 52 bytes,
// CMemoryArea 32 bytes).
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOC_FROM_AREA
#include "engine/CMemoryAllocatorVariableSize.h"

void CMemoryAllocatorVariableSize::CMemoryAreaChunk::Init(void* memory, long size, CMemoryAllocatorVariableSize* parent)
{
    PParentAllocator = parent;
    PNextChunk = 0;
    PPreviousChunk = 0;
    PFirstFreeArea = 0;
    PLastFreeArea = 0;
    PFirstAllocatedArea = 0;
    NoFreeAreas = 0;
    NoAllocatedAreas = 0;
    LargestFreeAreaSize = 0;
    SmallestFreeAreaSize = 0;
    long dataSize = size - CMemoryArea::GetHeaderSize();
    CMemoryArea* area = CMemoryArea::Create(memory, this, dataSize);
    TotalDataSize = dataSize;
    FreeDataSize = 0;
    InsertAreaIntoFreeList(area);
}
