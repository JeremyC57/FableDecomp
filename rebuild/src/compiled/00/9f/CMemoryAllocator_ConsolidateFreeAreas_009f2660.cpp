// CMemoryAllocator::ConsolidateFreeAreas() -- under the allocator lock, ask every sub-allocator of the allocator-info table (0x01396868, 28-byte records, PAllocator at +0x18; count NoAllocators +0x410) to consolidate its free areas (virtual slot 13, +0x34)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2660, length 80 bytes.
// Leaf: ?ConsolidateFreeAreas@CMemoryAllocator@@QAEXXZ
// Callees: EnterCriticalSection / LeaveCriticalSection on the allocator lock @ 0x013CAA70, the sub-allocators' virtual slot 13. Shape: the table pointer stepped by 0x1c in edi, the count re-read after every call, `ret`.
// Table: CMemoryAllocator::AllocatorInfo 0x01396868 (Ego_r.pdb + FableWin.pdb, 30 records of 28 bytes, PAllocator +0x18). Was a stand-in table that began at the first PAllocator.
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATOR_CONSOLIDATEFREEAREAS
#include "engine/CMemoryAllocatorBase.h"
#include "engine/CMemoryAllocator.h"

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);   // IAT 0x0143FE0C
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);   // IAT 0x0143FE10
extern unsigned char g_allocatorLock[24];   // 0x013CAA70: the allocator critical section (descriptive; the 0x009F2310 / 0x009F2450 spelling)

void CMemoryAllocator::ConsolidateFreeAreas()
{
    EnterCriticalSection(g_allocatorLock);
    for (unsigned long i = 0; i < NoAllocators; ++i)
        AllocatorInfo[i].PAllocator->ConsolidateFreeAreas();
    LeaveCriticalSection(g_allocatorLock);
}
