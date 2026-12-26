// CMemoryAllocatorVariableSize::NewChunkDemandPaged(void*, long) -- turn a caller-supplied (demand-paged) block into a chunk: header at the start, the rest initialised as one free area, chunk pushed on the front of the chunk list
// Leaf: ?NewChunkDemandPaged@CMemoryAllocatorVariableSize@@IAEPAVCMemoryAreaChunk@1@PAXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A65830, 108 bytes.
// Shape: the area size is computed into a local BEFORE the DemandPaged (+0x1d) byte store, which
// may alias the alignment globals, so the header size is recomputed for the pointer argument (a
// single expression CSEs it); then CMemoryAreaChunk::Init (0x00A65410) over the block past
// the aligned chunk header (GetHeaderSize(), 52 rounded up: `add 33h ; shr cl ; shl cl`, computed once per argument
// because the alignment globals 0x013D28D4/0x013D28D8 are re-read), size minus the same header, and
// this allocator as parent; then the chunk is linked in front of PFirstChunk (+0xc1c, re-read after
// the store) and returned.
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_CTOR
#include "engine/CMemoryAllocatorVariableSize.h"

CMemoryAllocatorVariableSize::CMemoryAreaChunk* CMemoryAllocatorVariableSize::NewChunkDemandPaged(void* memory, long size)
{
    CMemoryAreaChunk* chunk = (CMemoryAreaChunk*)memory;
    long areaSize = size - CMemoryAreaChunk::GetHeaderSize();
    chunk->DemandPaged = true;
    chunk->Init((char*)chunk + CMemoryAreaChunk::GetHeaderSize(), areaSize, this);
    chunk->PNextChunk = PFirstChunk;
    if (PFirstChunk)
        PFirstChunk->PPreviousChunk = chunk;
    chunk->PPreviousChunk = 0;
    PFirstChunk = chunk;
    return chunk;
}
