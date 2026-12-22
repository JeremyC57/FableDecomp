// CHandleBasedMemoryPool::InitialiseFromPreallocatedBuffer(void* buffer, unsigned long size, bool multiThreaded) -- reset the pool, set up its critical section when multi-threaded, and run it over the caller's buffer trimmed to 16-byte boundaries at both ends (no memory flags), the whole pool one free area
// Leaf: ?InitialiseFromPreallocatedBuffer@CHandleBasedMemoryPool@@QAEXPAXK_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02610, length 109 bytes.
// Callees: CHandleBasedMemoryPool::Uninitialise 0x00A02190, InitializeCriticalSection (IAT 0x0143FEE4), InsertFreeArea 0x00A01DA0.
// Shape: the end rounded down and the start rounded up with `shr/shl 4`; the pool size is their difference; the initial free area by the inline helper.
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names, retail layout).
// Globals: the global CMemoryAllocator @ 0x013CAA90 and its destroy-when-empty flag @ 0x013CAA94 (as the
// landed GFFreeFromGlobalAllocator 0x009A4350 / CFileInstaller::InitBuffers 0x009C5310).
// Naming (NF491 sr491): self ?InitialiseFromPreallocatedBuffer@CHandleBasedMemoryPool@@QAEXPAXJ_N@Z -> ?InitialiseFromPreallocatedBuffer@CHandleBasedMemoryPool@@QAEXPAXK_N@Z (int p1; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#include "fable_compiler.h"
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_INITIALISE
#include "engine/CHandleBasedMemoryPool.h"
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);   // IAT 0x0143FEE4

void CHandleBasedMemoryPool::InitialiseFromPreallocatedBuffer(void* buffer, unsigned long size, bool multiThreaded)
{
    Uninitialise();
    MultiThreaded = multiThreaded;
    if (multiThreaded)
        InitializeCriticalSection(&CriticalSection);
    unsigned long start = (unsigned long)buffer;
    unsigned long end = start + size;
    start = (start + 15) / 16 * 16;
    end = end / 16 * 16;
    Buffer = (void*)start;
    PoolSize = (long)(end - start);
    MemoryFlags = 0;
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