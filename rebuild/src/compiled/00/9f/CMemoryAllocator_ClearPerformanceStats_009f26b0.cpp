// CMemoryAllocator::ClearPerformanceStats() -- enter and leave the allocator's critical section (the release build keeps only the
// EnterSynchronisation / LeaveSynchronisation pair around the compiled-out statistics reset)
// Leaf: ?ClearPerformanceStats@CMemoryAllocator@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F26B0, `push 13CAA70h ; call [0143FE0Ch] ; push 13CAA70h ; call [0143FE10h] ; ret`
//   (KERNEL32 EnterCriticalSection / LeaveCriticalSection through the IAT on the allocator lock 0x013CAA70).
// Identity: Ego_r.pdb / FableWin.pdb ?ClearPerformanceStats@CMemoryAllocator@@QAEXXZ (public, no arguments; Ego_r donor order
//   ClearPerformanceStats / NewFrame = retail 0x009F26B0 / 0x009F26D0), the spelling landed binder 0x004189C2 binds (engine/
//   CMemoryAllocator.h FABLE_RETAIL_CMEMORYALLOCATOR_CLEARPERFORMANCESTATS). `this` is not read: ecx is never touched.
// wfm4 TFM: was a free __fastcall function with two invented IAT pointer globals (g_clearFn0 / g_clearFn1) and an invented lock
//   global; now the class member on the engine header, the KERNEL32 imports by their own names (as landed 0x0098E0D0 and the
//   CMemoryAllocator siblings bind them) and the lock under the spelling the CMemoryAllocator rows already use (0x009F2000 /
//   0x009F2310). The lock is a file-level CRITICAL_SECTION in lib_memoryallocator.obj, a local-data name in none of the three PDB name
//   sets (R-WFM4-3: the landed spelling is kept).
#define FABLE_RETAIL_CMEMORYALLOCATOR_CLEARPERFORMANCESTATS
#include "engine/CMemoryAllocator.h"
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);   // IAT 0x0143FE0C
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);   // IAT 0x0143FE10
extern unsigned char g_allocatorLock[24];   // 0x013CAA70 (CRITICAL_SECTION)

void CMemoryAllocator::ClearPerformanceStats()
{
    EnterCriticalSection(g_allocatorLock);
    LeaveCriticalSection(g_allocatorLock);
}
