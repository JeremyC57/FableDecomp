// CHandleBasedMemoryPool::EndShutdown() -- under the pool's lock: when a shutdown is pending, clear it, re-allocate the pool buffer (PoolSize + 16 with the pool's memory flags) from the global allocator, align it to 16 and make the whole pool one free area
// Leaf: ?EndShutdown@CHandleBasedMemoryPool@@QAEXXZ
// Inline: the header inlines CMemoryAllocator::Deallocate and Destroy (engine/CMemoryAllocator.h opt-in
//   FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE) are plain inline; VC7.1 expands both here at its default threshold (NF145 sweep:
//   MATCH with no inline control; the nf140 FABLE_FORCEINLINE is gone from the header).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02370, length 159 bytes.
// Callees: Enter/LeaveCriticalSection (IAT 0x0143FE0C / 0x0143FE10), CMemoryAllocator::Create 0x009F2870, CMemoryAllocator::EnterSynchronisation 0x009F2000,
// CMemoryAllocator::InternalAllocate 0x009F2A40, CMemoryAllocator::LeaveSynchronisation 0x009F2010, CHandleBasedMemoryPool::InsertFreeArea 0x00A01DA0.
// Shape: GFAllocateFromGlobalAllocator inlined; the initial free area built by an inline helper (Size = PoolSize - 32, the header fields zeroed, 'N').
// Model: the shared engine/CHandleBasedMemoryPool.h (retail layout: Handles 12 bytes, CriticalSection +0x44C).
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
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_ENDSHUTDOWN
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::EndShutdown()
{
    if (MultiThreaded)
        EnterCriticalSection(&CriticalSection);
    if (ShutdownFlag) {
        ShutdownFlag = false;
        UnalignedBuffer = CMemoryAllocator::Allocate(PoolSize + 16, MemoryFlags);
        Buffer = (void*)(((unsigned long)UnalignedBuffer + 15) / 16 * 16);
        // the whole pool as one free area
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
    if (MultiThreaded)
        LeaveCriticalSection(&CriticalSection);
}