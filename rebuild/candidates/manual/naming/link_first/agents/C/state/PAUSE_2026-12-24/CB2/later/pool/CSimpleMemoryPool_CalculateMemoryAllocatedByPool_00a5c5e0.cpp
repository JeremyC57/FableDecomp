// Leaf: ?CalculateMemoryAllocatedByPool@CSimpleMemoryPool@@QBEKXZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_COMPLETE_ENUM_PASS23
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_ALLOCATED_SIZE
#include "engine/CSimpleMemoryPool.h"

unsigned long CSimpleMemoryPool::CalculateMemoryAllocatedByPool() const
{
    unsigned long total = 0;
    for (const CMemoryBlock* block = FirstMemoryBlock; block; block = block->NextBlock)
        total += block->BlockSize;
    return total;
}
