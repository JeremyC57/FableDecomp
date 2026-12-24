// CMemoryAllocator::~CMemoryAllocator() -- tear down the global allocator: free the audit buffer, release every sub-allocator of the allocator-info table, free the fifteen size-to-allocator maps and delete the allocator lock
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2310, length 116 bytes.
// Leaf: ??1CMemoryAllocator@@IAE@XZ
// Callees: free @ 0x00BFEA14, CMemoryAllocatorBase::operator delete @ 0x00A66750 (`__fastcall`, the allocator in ecx), KERNEL32 DeleteCriticalSection (IAT 0x0143FDE4) on the lock 0x013CAA70.
// Globals: CMemoryAllocator::AllocatorInfo 0x01396868 (Ego_r.pdb + FableWin.pdb; 28-byte records, PAllocator of record 0 at 0x01396880). Was a global stand-in.
// Layout (PDB CMemoryAllocator, 0x49c, no vtable): MemoryAuditBuffer +0x404, NoAllocators +0x410, AllocSizeToAllocator*[15] +0x460.
// Shape: the info loop re-reads NoAllocators after each call (table walked by ebx += 0x1c); the 15-entry loop becomes a pointer walk with a countdown.
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);   // IAT 0x0143FDE4
extern "C" void __cdecl free(void* p);                                               // 0x00BFEA14
extern unsigned char g_allocatorLock[24];   // 0x013CAA70
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_OPERATOR_DELETE
#include "engine/CMemoryAllocatorBase.h"
#define FABLE_RETAIL_CMEMORYALLOCATOR_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE
#include "engine/CMemoryAllocator.h"

CMemoryAllocator::~CMemoryAllocator()
{
    if (MemoryAuditBuffer)
        free(MemoryAuditBuffer);
    for (unsigned long i = 0; i < NoAllocators; ++i)
        delete AllocatorInfo[i].PAllocator;   // no virtual destructor in the base: only the class operator delete 0x00A66750
    for (int j = 0; j < 15; ++j)
        if (AllocSizeToAllocator[j])
            free(AllocSizeToAllocator[j]);
    DeleteCriticalSection(g_allocatorLock);
}