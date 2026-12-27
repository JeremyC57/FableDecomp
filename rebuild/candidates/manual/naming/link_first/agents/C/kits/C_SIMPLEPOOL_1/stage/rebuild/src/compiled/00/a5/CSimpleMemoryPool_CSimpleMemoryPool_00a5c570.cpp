// CSimpleMemoryPool -- a pool that hands out 16-byte aligned areas from large blocks and frees them together: all functions of its source file
// Leaf: ??0CSimpleMemoryPool@@QAE@KK@Z
// Retail: Fable.exe (TLC, VC7.1). The functions stand in the order of retail's file:
//   0x00A5C570 CSimpleMemoryPool(unsigned long, unsigned long)
//   0x00A5C5C0 SetCapacity                       0x00A5C5E0 CalculateMemoryAllocatedByPool
//   0x00A5C600 ClearMemoryBlocks                 0x00A5C670 CMemoryBlock(unsigned long)
//   0x00A5C6B0 CMemoryBlock(unsigned char*, unsigned long), no row yet
//   0x00A5C6E0 ~CMemoryBlock                     0x00A5C700 Free, no row yet
//   0x00A5C720 FreeAll                           0x00A5C790 Reset
//   0x00A5C7E0 SetMemoryPool                     0x00A5C850 CalculateMemoryAllocatedByClient
//   0x00A5C890 CreateNewMemoryBlock              0x00A5C910 Allocate
//   0x00A5C9B0 the deleting destructor of CMemoryBlock, slot 0 of its class table 0x0129D568
// Each of these addresses with a row has a file that only includes this one.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATOR_ALIGNED
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_COMPLETE_ENUM_PASS23
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_ALLOCATED_SIZE
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_RESET
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_FREEALL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_COMPLETE
#include "engine/CSimpleMemoryPool.h"
#include "engine/CMemoryAllocator.h"

CSimpleMemoryPool::CSimpleMemoryPool(unsigned long capacity, unsigned long growthGranularity)      // 0x00A5C570
{
    Root.Size = 0;
    Root.NextFreeArea = 0;
    FirstMemoryBlock = 0;
    Capacity = 0x400;
    GrowthGranularity = Align(growthGranularity);
    if (capacity != 0)
        Capacity = Align(capacity);
}

void CSimpleMemoryPool::SetCapacity(unsigned long capacity)                                        // 0x00A5C5C0
{
    Capacity = Align(capacity);
}

unsigned long CSimpleMemoryPool::CalculateMemoryAllocatedByPool() const                            // 0x00A5C5E0
{
    unsigned long total = 0;
    for (const CMemoryBlock* block = FirstMemoryBlock; block; block = block->NextBlock)
        total += block->BlockSize;
    return total;
}

void CSimpleMemoryPool::ClearMemoryBlocks()                                                        // 0x00A5C600
{
    if (FirstMemoryBlock) {
        if (FirstMemoryBlock->OwnsData) {
            CMemoryBlock* block = FirstMemoryBlock;
            while (block) {
                CMemoryBlock* next = block->NextBlock;
                delete block;
                block = next;
            }
        } else {
            delete FirstMemoryBlock;
        }
        FirstMemoryBlock = 0;
    }
}

inline CSimpleMemoryPool::CArea* CSimpleMemoryPool::CreateArea(void* data, unsigned long size)
{
    CArea* area = static_cast<CArea*>(data);
    area->Size = size - GetHeaderSize();
    area->Status = STATUS_FREE;
    return area;
}

inline void CSimpleMemoryPool::InsertFreeArea(CArea* area)
{
    area->NextFreeArea = Root.NextFreeArea;
    Root.NextFreeArea = area;
}

CSimpleMemoryPool::CMemoryBlock::CMemoryBlock(unsigned long size)                                  // 0x00A5C670
    : BlockSize(size), NextBlock(0)
{
    BlockData = static_cast<unsigned char*>(CMemoryAllocator::AllocateAligned(size, 16));
    OwnsData = true;
}

CSimpleMemoryPool::CMemoryBlock::CMemoryBlock(unsigned char* data, unsigned long size)             // 0x00A5C6B0
    : BlockSize(size), NextBlock(0)
{
    BlockData = data;
    OwnsData = false;
}

CSimpleMemoryPool::CMemoryBlock::~CMemoryBlock()                                                   // 0x00A5C6E0
{
    if (OwnsData)
        CMemoryAllocator::DeallocateAligned(BlockData);
}

void CSimpleMemoryPool::Free(void* data)                                                           // 0x00A5C700
{
    if (data) {
        CArea* area = reinterpret_cast<CArea*>(static_cast<unsigned char*>(data) - GetHeaderSize());
        area->Status = STATUS_FREE;
        InsertFreeArea(area);
    }
}

void CSimpleMemoryPool::FreeAll()                                                                  // 0x00A5C720
{
    Root.NextFreeArea = 0;
    if (FirstMemoryBlock && !FirstMemoryBlock->NextBlock) {
        CMemoryBlock* block = FirstMemoryBlock;
        InsertFreeArea(CreateArea(block->BlockData, block->BlockSize));
    } else {
        ClearMemoryBlocks();
    }
}

void CSimpleMemoryPool::Reset()                                                                    // 0x00A5C790
{
    ClearMemoryBlocks();
    Root.NextFreeArea = 0;
    Capacity = 0x400;
}

void CSimpleMemoryPool::SetMemoryPool(void* memory, unsigned long size)                            // 0x00A5C7E0
{
    Reset();
    FirstMemoryBlock = new CMemoryBlock(static_cast<unsigned char*>(memory), size);
    InsertFreeArea(CreateArea(FirstMemoryBlock->BlockData, FirstMemoryBlock->BlockSize));
    Capacity = size - GetHeaderSize();
}

unsigned long CSimpleMemoryPool::CalculateMemoryAllocatedByClient() const                          // 0x00A5C850
{
    unsigned long total = CalculateMemoryAllocatedByPool();
    for (const CArea* area = Root.NextFreeArea; area; area = area->NextFreeArea)
        total -= area->Size + GetHeaderSize();
    return total;
}

void CSimpleMemoryPool::CreateNewMemoryBlock(unsigned long size)                                   // 0x00A5C890
{
    CMemoryBlock* block = new CMemoryBlock(size + GetHeaderSize());
    InsertFreeArea(CreateArea(block->BlockData, block->BlockSize));
    if (FirstMemoryBlock)
        Capacity += size;
    block->NextBlock = FirstMemoryBlock;
    FirstMemoryBlock = block;
}

void* CSimpleMemoryPool::Allocate(unsigned long size)                                              // 0x00A5C910
{
    size = Align(size);
    CArea* previous = &Root;
    for (CArea* area = Root.NextFreeArea; area; area = area->NextFreeArea) {
        if (size <= area->Size) {
            previous->NextFreeArea = area->NextFreeArea;
            unsigned long remaining = area->Size - size;
            area->Status = STATUS_ALLOCATED;
            if (remaining > GetHeaderSize()) {
                InsertFreeArea(CreateArea(area->GetDataPointer() + size, remaining));
                area->Size = size;
            }
            return area->GetDataPointer();
        }
        previous = area;
    }
    unsigned long grow = Capacity;
    if (FirstMemoryBlock)
        grow = GrowthGranularity;
    CreateNewMemoryBlock(grow > size ? grow : size);
    return Allocate(size);
}
