// CHandleBasedMemoryPool::Initialise(unsigned long poolSize, bool multiThreaded, unsigned long memoryFlags) -- reset the pool, set up its critical section when multi-threaded, allocate PoolSize + 16 bytes from the global allocator, align the buffer to 16 and make the whole pool one free area
// Leaf: ?Initialise@CHandleBasedMemoryPool@@QAEXK_NK@Z
// Inline: the header inlines CMemoryAllocator::Deallocate and Destroy (engine/CMemoryAllocator.h opt-in
//   FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE) are plain inline; VC7.1 expands both here at its default threshold (NF145 sweep:
//   MATCH with no inline control; the nf140 FABLE_FORCEINLINE is gone from the header).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02570, length 151 bytes.
// Callees: CHandleBasedMemoryPool::Uninitialise 0x00A02190, InitializeCriticalSection (IAT 0x0143FEE4), CMemoryAllocator::Create 0x009F2870,
// CMemoryAllocator::EnterSynchronisation 0x009F2000, CMemoryAllocator::InternalAllocate 0x009F2A40, CMemoryAllocator::LeaveSynchronisation 0x009F2010, InsertFreeArea 0x00A01DA0.
// Shape: GFAllocateFromGlobalAllocator inlined (size from the argument register, flags in edi); the initial free area by the inline helper.
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names, retail layout).
// Globals: the global CMemoryAllocator @ 0x013CAA90 and its destroy-when-empty flag @ 0x013CAA94 (as the
// landed GFFreeFromGlobalAllocator 0x009A4350 / CFileInstaller::InitBuffers 0x009C5310).
#include "fable_compiler.h"
// NF140 (q4197 / q4198): the allocation is the inline public static CMemoryAllocator::Allocate(size, flags) of engine/CMemoryAllocator.h
// (Ego_r.pdb / FableWin.pdb ?Allocate@CMemoryAllocator@@SIPAXKK@Z, inline in release): ?Create@CMemoryAllocator@@KIXXZ 0x009F2870, the protected
// statics ?EnterSynchronisation@CMemoryAllocator@@KIXXZ 0x009F2000 / ?LeaveSynchronisation@CMemoryAllocator@@KIXXZ 0x009F2010 (both PDBs),
// PMemoryAllocator 0x013CAA90 and InternalAllocate 0x009F2A40, as the landed 0x009A3640 binds them.
// NF140 (q4197 / q4198): the frees are the inline public static CMemoryAllocator::Deallocate(block) (FableWin.pdb ?Deallocate@CMemoryAllocator@@SIXPAX@Z,
// out of line at 0x009A4350; engine/CMemoryAllocator.h opt-in FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE, the body of the landed 0x009F2B20).
#define FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE
#include "engine/CMemoryAllocator.h"
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_INITIALISE
#include "engine/CHandleBasedMemoryPool.h"
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);   // IAT 0x0143FEE4

void CHandleBasedMemoryPool::Initialise(unsigned long poolSize, bool multiThreaded, unsigned long memoryFlags)
{
    Uninitialise();
    MultiThreaded = multiThreaded;
    if (multiThreaded)
        InitializeCriticalSection(&CriticalSection);
    PoolSize = poolSize;
    MemoryFlags = memoryFlags;
    UnalignedBuffer = CMemoryAllocator::Allocate(PoolSize + 16, MemoryFlags);
    Buffer = (void*)(((unsigned long)UnalignedBuffer + 15) / 16 * 16);
    CHeader* area = (CHeader*)Buffer;
    area->Size = PoolSize - sizeof(CHeader);
    area->Padding = 0;
    area->Status = 'N';
    area->Locked = 0;
    area->PrevContiguous = 0;
    area->NextContiguous = 0;
    area->Resource = 0;
    InsertFreeArea(area);
}