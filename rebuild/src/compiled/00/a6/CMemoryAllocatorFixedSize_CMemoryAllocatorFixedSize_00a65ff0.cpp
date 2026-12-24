// CMemoryAllocatorFixedSize::CMemoryAllocatorFixedSize(void* heap, unsigned long chunk_size, unsigned long area_size, unsigned long alignment,
//   unsigned long flags, unsigned long internal_flags) -- derive the area, header and chunk sizes from the alignment; the chunk list starts empty
// Leaf: ??0CMemoryAllocatorFixedSize@@QAE@PAXKKKKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A65FF0. Class table 0x0129DB64. Callee: CMemoryAllocatorBase::CMemoryAllocatorBase(unsigned long).
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_OPERATOR_DELETE
#define FABLE_RETAIL_CMEMORYALLOCATORFIXEDSIZE_CLASS
#include "engine/CMemoryAllocatorFixedSize.h"

// The destructor is expanded in the deleting destructor 0x00A66600, which the compiler writes here with the class table.
inline CMemoryAllocatorFixedSize::~CMemoryAllocatorFixedSize()
{
}

CMemoryAllocatorFixedSize::CMemoryAllocatorFixedSize(void*, unsigned long chunk_size, unsigned long area_size, unsigned long alignment,
                                                     unsigned long flags, unsigned long internal_flags)
    : CMemoryAllocatorBase(alignment)
    , PCurrentAllocatorChunk(0)
    , AreaSize((area_size + 4 + alignment - 1) / alignment * alignment - 4)
    , StatAreaSize(AreaSize + 4)
    , ChunkHeaderSize(Align(0x1c) - 4)
    , NoAreasPerChunk((chunk_size - ChunkHeaderSize) / StatAreaSize)
    , ChunkSize(NoAreasPerChunk * StatAreaSize + ChunkHeaderSize)
    , Flags(flags)
    , InternalFlags(internal_flags)
    , ExtraMemUsedByOS(0)
    , NoEmptyChunks(0)
{
    PFirstChunk = 0;
    PLastChunk = 0;
}
