// CMemoryAllocatorFixedSize::CreateChunk(void* mem) -- carve a chunk out of a raw heap block: align the header up to the allocator's alignment, clear it, then thread every area of the chunk onto the chunk's free list (each new area pushed at the head; area header = own index, next index, previous index, allocated flag; 0xFF ends a chain); returns the chunk
// Leaf: ?CreateChunk@CMemoryAllocatorFixedSize@@IAEPAVCMemoryAreaChunk@1@PAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A661D0, length 137 bytes. No callees.
// Layout (PDB): CMemoryAllocatorBase Alignment +0xc14, AlignmentShift +0xc18; CMemoryAllocatorFixedSize StatAreaSize +0xc2c (the area stride,
//   as in the landed GetAllocatedArea 0x00A66100), ChunkHeaderSize +0xc30, NoAreasPerChunk +0xc34; CMemoryAreaChunk (0x18) as in DeleteChunk.
// Shape: the header address is `(mem + Alignment - 1) >> shift << shift`; the area's four header bytes are stored next, previous, own index,
//   flag (in that source order); the head's own index is read into the next byte through an if/else, and ebx doubles as the zero register.
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATORFIXEDSIZE_CLASS
#define FABLE_RETAIL_CMEMORYALLOCATORFIXEDSIZE_CHUNKS
#include "fable_compiler.h"
#include "engine/CMemoryAllocatorFixedSize.h"

CMemoryAllocatorFixedSize::CMemoryAreaChunk* CMemoryAllocatorFixedSize::CreateChunk(void* mem)
{
    CMemoryAreaChunk* chunk = (CMemoryAreaChunk*)((((unsigned long)mem + Alignment - 1) >> AlignmentShift) << AlignmentShift);
    chunk->ThisChunkMem = mem;
    chunk->PNextChunk = 0;
    chunk->PPreviousChunk = 0;
    chunk->PFirstFreeArea = 0;
    chunk->PFirstAllocatedArea = 0;
    chunk->NoAllocatedAreas = 0;
    CMemoryArea* area = (CMemoryArea*)((unsigned char*)chunk + ChunkHeaderSize);
    for (unsigned long i = 0; i < NoAreasPerChunk; ++i) {
        area->NextAreaID = 0xff;
        area->PreviousAreaID = 0xff;
        area->AreaID = (unsigned char)i;
        area->AllocatorID = 0;
        if (chunk->PFirstFreeArea == 0)
            area->NextAreaID = 0xff;
        else
            area->NextAreaID = chunk->PFirstFreeArea->AreaID;
        if (chunk->PFirstFreeArea)
            chunk->PFirstFreeArea->PreviousAreaID = (unsigned char)i;
        chunk->PFirstFreeArea = area;
        area = (CMemoryArea*)((unsigned char*)area + StatAreaSize);
    }
    return chunk;
}
