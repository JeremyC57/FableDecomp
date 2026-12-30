// CBankFileAsyncData::SetupBuffer(bool) -- take the bank lock and acquire the read buffer from the movable pool or fallback allocator
// Leaf: ?SetupBuffer@CBankFileAsyncData@@AAE_N_N@Z
// Flags: /d2inlT78
// Inline-budget: /d2inlT78 (EXTRA_RULES 2026-11-08 preference 2; replaces the nf140 force-inline opt-in on
//   Allocate in engine/CMemoryAllocator.h) -- retail expands the header inline CMemoryAllocator::Allocate here; at the
//   default threshold it is called out of line (DIFFER 254v310). Sweep NF145: T74..T77 DIFFER, T78 is the smallest match (T78..T800
//   match); /d2inlS40 also matches (S15..S39 DIFFER).
// Retail: Fable.exe 0x009D52D0, 310 bytes. Callees include CCriticalSectionLock @ 0x00A62920 / 0x00A629A0, CBankFile::Align @ 0x009CBB90, CMovableResourceMemoryPool::AllocateResource @ 0x00A62E40, CHandleBasedMemoryPool::GetPointerFromHandle @ 0x00A026B0, and CMemoryAllocator::InternalAllocate @ 0x009F2A40.
// Offsets of CBankFileAsyncData (engine/CBankFileAsyncData.h): its +0x00 primary view, +0x04 CMovableResource secondary base, +0x10 length, +0x14 skipped bytes, +0x1c pool, +0x20 handle, +0x24 internal allocation size, and +0x28 bank follow landed CBankFileAsyncData siblings. Shared engine headers describe the actual pool, movable resource, CBankFile, and lock layouts.
// Name (round 7, NF53): AllocateResource 0x00A62E40 is ?AllocateResource@CMovableResourceMemoryPool@@QAE_NPAJPAVCMovableResource@@KK@Z and
//   GetPointerFromHandle 0x00A026B0 the inherited ?GetPointerFromHandle@CHandleBasedMemoryPool@@QAEPAXJ@Z (Ego_r.pdb / FableWin.pdb), on the
//   retail engine/CMovableResourceMemoryPool.h / CHandleBasedMemoryPool.h (FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL /
//   FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL); was the derived CMovableResourcePoolCalls view.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANKFILE_ALIGN
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_BANK_WAIT_PASS33
#define FABLE_RETAIL_CBANKFILEASYNC_POOLALLOCFLAGS_ONE
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#include "engine/CCriticalSectionLock.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/CMemoryAllocator.h"

bool CBankFileAsyncData::SetupBuffer(bool allocate)
{
    CCriticalSectionLock lock(BankFile.CriticalSection, !allocate);
    if (!lock.IsLocked())
        return false;
    if (Buffer)
        return true;
    if (MemoryPool) {
        unsigned long size = BankFile.Align(Length + SkipBytes);
        unsigned long flags = CBankFileAsync::PoolAllocFlags;
        if (!allocate)
            flags |= 3;
        if (MemoryPool->AllocateResource(&MemoryHandle, this, size, flags)) {
            Buffer = MemoryPool->GetPointerFromHandle(MemoryHandle);
            Data = (char*)Buffer + SkipBytes;
            return true;
        }
        if (!allocate)
            return false;
    }
    unsigned long fallbackSize = BankFile.Align(Length + SkipBytes);
    InternalAllocatedBufferSize = fallbackSize;
    void* buffer = CMemoryAllocator::Allocate(fallbackSize, 0);
    Data = (char*)buffer + SkipBytes;
    Buffer = buffer;
    return true;
}