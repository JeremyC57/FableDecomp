// CMemoryAllocator::GetHeaderOverhead() -- Sum allocator statistics under the allocator lock.
// Leaf: ?GetHeaderOverhead@CMemoryAllocator@@QAEKXZ
// Identity: Own allocator virtual slot12; VariableSize/FixedSize vtables129db1c/129db64 and original PDB GetHeaderOverhead API. Table and owner layout independently supported by destructor009f2310; NoAllocators+1040. Do not reuse mislabeled neighboring sum names.
// Table: CMemoryAllocator::AllocatorInfo 0x01396868 (Ego_r.pdb + FableWin.pdb, 30 records of 28 bytes, PAllocator +0x18). Was a global stand-in over local models.
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATOR_STATISTICS
#include "engine/CMemoryAllocatorBase.h"
#include "engine/CMemoryAllocator.h"

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);   // IAT 0x0143FE0C
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);   // IAT 0x0143FE10
extern unsigned char g_allocatorLock[24];   // 0x013CAA70: the allocator critical section (descriptive; the 0x009F2310 / 0x009F2450 spelling)

unsigned long CMemoryAllocator::GetHeaderOverhead()
{
    unsigned long total = 0;
    EnterCriticalSection(g_allocatorLock);
    for (unsigned long i = 0; i < NoAllocators; ++i)
        total += AllocatorInfo[i].PAllocator->GetHeaderOverhead();   // CMemoryAllocatorBase virtual slot 12
    LeaveCriticalSection(g_allocatorLock);
    return total;
}
