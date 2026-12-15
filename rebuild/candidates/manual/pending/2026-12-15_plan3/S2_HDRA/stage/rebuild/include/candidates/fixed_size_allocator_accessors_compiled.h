#ifndef FABLETLC_FIXED_SIZE_ALLOCATOR_ACCESSORS_COMPILED_H
#define FABLETLC_FIXED_SIZE_ALLOCATOR_ACCESSORS_COMPILED_H

#include <stddef.h>
#include "rebuild_abi.h"

struct CFixedSizeAllocatorNode
{
    fable_u8 Unknown00[4];
    long AreaCount;
    CFixedSizeAllocatorNode* Next;
};

class CMemoryAllocatorFixedSize
{
public:
    fable_u8 Unknown0004[0xC18];   // +0x04 (PLAN3 S2_HDRA: the vptr at +0x00 was this pad's first dword; the members below are virtual in retail, Ego_r / FableWin UAE)
    CFixedSizeAllocatorNode* ControlledAreas;
    fable_u8 UnknownC20[8];
    unsigned long AllocationSize;
    unsigned long AllocationSizeIncludingHeader;
    unsigned long HeaderSize;
    unsigned long AreaCapacity;
    unsigned long ControlledAreaSize;
    fable_u8 UnknownC3C[8];
    unsigned long BaseControlledMemory;

    virtual void ConsolidateFreeAreas();
    virtual unsigned long GetAllocationSize(void* allocation);
    virtual unsigned long GetTotalMemoryControlledByAllocator();
    virtual unsigned long GetAllocationSizeIncludingHeader(void* allocation);
    virtual unsigned long GetHeaderOverhead();
    virtual unsigned long GetLargestFreeAreaSize();
    virtual unsigned long GetNoFreeAreas();
    virtual unsigned long GetNoAllocatedAreas();
    virtual unsigned long GetTotalMemoryAllocated();
    virtual float GetFragmentation();
};

FABLE_STATIC_ASSERT(offsetof(CFixedSizeAllocatorNode, AreaCount) == 0x04);
FABLE_STATIC_ASSERT(offsetof(CFixedSizeAllocatorNode, Next) == 0x08);
FABLE_STATIC_ASSERT(offsetof(CMemoryAllocatorFixedSize, ControlledAreas) == 0xC1C);
FABLE_STATIC_ASSERT(offsetof(CMemoryAllocatorFixedSize, AllocationSize) == 0xC28);
FABLE_STATIC_ASSERT(offsetof(CMemoryAllocatorFixedSize, AllocationSizeIncludingHeader) == 0xC2C);
FABLE_STATIC_ASSERT(offsetof(CMemoryAllocatorFixedSize, HeaderSize) == 0xC30);
FABLE_STATIC_ASSERT(offsetof(CMemoryAllocatorFixedSize, AreaCapacity) == 0xC34);
FABLE_STATIC_ASSERT(offsetof(CMemoryAllocatorFixedSize, ControlledAreaSize) == 0xC38);
FABLE_STATIC_ASSERT(offsetof(CMemoryAllocatorFixedSize, BaseControlledMemory) == 0xC44);

#endif
