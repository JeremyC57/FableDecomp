// CMemoryAllocator::GetNoAllocatedAreas() -- under the allocator lock, sum the allocated areas of every sub-allocator of the allocator-info table (0x01396868, 28-byte records, PAllocator at +0x18; count NoAllocators +0x410) through virtual slot 9 (+0x24)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2550, length 77 bytes.
// Name fix (NF34, 2026-11-16): Ego_r.pdb + FableWin.pdb ?GetNoAllocatedAreas@CMemoryAllocator@@QAEKXZ (was GetWastedSpace); slot 9 of the shared engine/CMemoryAllocatorBase.h interface has the same name.
// Leaf: ?GetNoAllocatedAreas@CMemoryAllocator@@QAEKXZ
// Callees: EnterCriticalSection / LeaveCriticalSection on the allocator lock @ 0x013CAA70 (IAT 0x0143FE0C / 0x0143FE10), the sub-allocators' virtual slot 9. Shape: the sum in ebp, the table pointer stepped by 0x1c in edi, the count (+0x410) re-read after every call, `ret`.
// Table: CMemoryAllocator::AllocatorInfo 0x01396868 (Ego_r.pdb + FableWin.pdb, 30 records of 28 bytes, PAllocator +0x18). Was a stand-in table that began at the first PAllocator.
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATOR_SAVEBINARY_PASS23
#include "engine/CMemoryAllocatorBase.h"
#include "engine/CMemoryAllocator.h"

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);   // IAT 0x0143FE0C
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);   // IAT 0x0143FE10
extern unsigned char g_allocatorLock[24];   // 0x013CAA70: the allocator critical section (descriptive; the 0x009F2310 / 0x009F2450 spelling)

unsigned long CMemoryAllocator::GetNoAllocatedAreas()
{
    unsigned long total = 0;
    EnterCriticalSection(g_allocatorLock);
    for (unsigned long i = 0; i < NoAllocators; ++i)
        total += AllocatorInfo[i].PAllocator->GetNoAllocatedAreas();   // CMemoryAllocatorBase virtual slot 9
    LeaveCriticalSection(g_allocatorLock);
    return total;
}
