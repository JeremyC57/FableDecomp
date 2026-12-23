// Leaf: ?InternalDeallocate@CMemoryAllocator@@IAEXPAX@Z
// CMemoryAllocator::InternalDeallocate(void* block) -- release a tracked block: find its sub-allocator by ID, take its byte count off the per-tracking-ID total (from the debug info at the end of the block), fill the area with 0xCD, hand it back to the sub-allocator and count one allocation fewer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2920, length 155 bytes.
// Callees: CMemoryAllocator::GetAllocationSize @ 0x009F2390 (twice, the first result discarded -- the same inline debug-info accessor as the
//   landed InitDebugInfo 0x009F28D0), the sub-allocator's virtual slots 3 (GetAllocationSize) and 1 (Deallocate).
// Globals: reserved region bounds 0x013CAAA4 / 0x013CAAA8; CMemoryAllocator::AllocatorInfo 0x01396868
//   (Ego_r.pdb + FableWin.pdb; 28-byte records, PAllocator +0x18). Was a global stand-in over local models.
// Layout (PDB CMemoryAllocator): MemoryAllocatedPerTrackingID[256] +0, NoAllocations +0x40c, NoAllocators +0x410; the debug info
//   (guard, tracking ID, size) is the 12 bytes at block + size - 0x14.
// Shape: the area (block - 4) is computed up front into ebp; the fill is the memset intrinsic (`rep stosd ; rep stosb` with 0xCDCDCDCD).
#include "fable_compiler.h"
#include <string.h>
extern unsigned char* g_pRegionStart;       // 0x013CAAA4
extern unsigned char* g_pRegionEnd;         // 0x013CAAA8
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATOR_GETALLOCATIONSIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE
#include "engine/CMemoryAllocatorBase.h"
#include "engine/CMemoryAllocator.h"
struct SDebugInfo {
    long          Guard;
    unsigned long TrackingID;
    long          Size;
};
FABLE_FORCEINLINE unsigned char GetAllocatorID(void* block)
{
    if ((unsigned char*)block >= g_pRegionStart && (unsigned char*)block < g_pRegionEnd)
        return (unsigned char)((unsigned long)((unsigned char*)block - g_pRegionStart) >> 24);
    return ((unsigned char*)block)[-5];
}
FABLE_FORCEINLINE SDebugInfo* GetDebugInfo(CMemoryAllocator* allocator, void* block)
{
    allocator->GetAllocationSize(block);
    return (SDebugInfo*)((unsigned char*)block + allocator->GetAllocationSize(block) - 0x14);
}
void CMemoryAllocator::InternalDeallocate(void* block)
{
    void* area = (unsigned char*)block - 4;
    unsigned long id = GetAllocatorID(block);
    if (id < NoAllocators) {
        CMemoryAllocatorBase* allocator = AllocatorInfo[id].PAllocator;
        SDebugInfo* info = GetDebugInfo(this, block);
        MemoryAllocatedPerTrackingID[info->TrackingID] -= info->Size;
        memset(area, 0xcd, allocator->GetAllocationSize(area));
        allocator->Deallocate(area);
        --NoAllocations;
    }
}