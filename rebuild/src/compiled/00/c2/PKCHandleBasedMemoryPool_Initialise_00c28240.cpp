// PKCHandleBasedMemoryPool::Initialise(unsigned long poolSize, long memoryFlags) -- drop any previous buffer, allocate the pool plus 16 bytes, align the buffer to 16 and make the whole pool one free area
// Leaf: ?Initialise@PKCHandleBasedMemoryPool@@QAEXKJ@Z
// Name: descriptive (libpk has no PDB or RTTI): Ego_r.pdb names this function Initialise in the engine twin, CHandleBasedMemoryPool.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C28240, 73 bytes (`ret 8`). The libpk build of the engine's
//   CHandleBasedMemoryPool::Initialise (engine copy 0x00A02570 takes (size, multiThreaded, memoryFlags) and inlines the
//   free-area setup); the manifest's "CHandleBasedMemoryPool_Initialize" is descriptive.
// Callees: ReleaseBuffer @ 0x00C27E60 (landed), the audio allocator's alloc @ 0x00C16670 (`__fastcall`, size in ecx;
//   ReleaseBuffer frees through its partner 0x00C16680), CreateArea @ 0x00C27EA0, InsertFreeArea @ 0x00C27EF0.
// Shape: the second argument goes to +0x30 (MemoryFlags: the engine twin takes (size, multiThreaded, memoryFlags) and this build has no multiThreaded word; the only caller 0x00C224FB passes 0; MaxBlocksToTryOnPartialDefrag is +0x2c, 0x00C28870); with
//   the size assigned FIRST VC7.1 loads both arguments up front (size eax, flags ecx) and schedules the +0x30 store
//   ahead of the +0x0C one (the flags assigned first loads it alone through eax); the allocation size comes from
//   the argument register, PoolSize is re-read (edx) for CreateArea; the alignment is `(p + 15) / 16 * 16`
//   (`add eax,0Fh ; shr eax,4 ; shl eax,4`).
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

void* __fastcall PoolAlloc(unsigned long size);   // 0x00C16670

void PKCHandleBasedMemoryPool::Initialise(unsigned long poolSize, long memoryFlags)
{
    ReleaseBuffer();
    PoolSize = poolSize;
    MemoryFlags = memoryFlags;
    UnalignedBuffer = PoolAlloc(poolSize + 16);
    Buffer = (void*)(((unsigned long)UnalignedBuffer + 15) / 16 * 16);
    InsertFreeArea(CreateArea(Buffer, PoolSize, 0, 0));
}
