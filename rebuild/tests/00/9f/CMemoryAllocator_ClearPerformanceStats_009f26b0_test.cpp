// Behaviour test for 0x009F26B0 CMemoryAllocator::ClearPerformanceStats: links the row object (the member is not defined here) and
// drives it on a real KERNEL32 critical section stored in the allocator lock 0x013CAA70.
//   1. A helper thread holds the lock: the call must block until the helper leaves (EnterCriticalSection on this lock).
//   2. After the call the lock is free and not owned (LeaveCriticalSection balanced the enter).
//   3. Re-entrant use while this thread already owns the lock leaves the recursion count where it was.
#define FABLE_RETAIL_CMEMORYALLOCATOR_CLEARPERFORMANCESTATS
#include "engine/CMemoryAllocator.h"
#include <stdio.h>

extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
__declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
__declspec(dllimport) void* __stdcall CreateThread(void*, unsigned long, unsigned long (__stdcall*)(void*), void*, unsigned long, unsigned long*);
__declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*);
__declspec(dllimport) int __stdcall SetEvent(void*);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
__declspec(dllimport) int __stdcall CloseHandle(void*);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
}

struct LockView { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; unsigned long SpinCount; };
unsigned char g_allocatorLock[24];   // 0x013CAA70
static LockView* view() { return reinterpret_cast<LockView*>(g_allocatorLock); }

static void* g_ready;
static long g_released;   // read only after a KERNEL32 call returns
static unsigned long __stdcall holder(void*)
{
    EnterCriticalSection(g_allocatorLock);
    SetEvent(g_ready);
    Sleep(200);
    g_released = 1;
    LeaveCriticalSection(g_allocatorLock);
    return 0;
}

static int fails;
static void check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++fails; } }

int main()
{
    InitializeCriticalSection(g_allocatorLock);
    CMemoryAllocator* allocator = reinterpret_cast<CMemoryAllocator*>(0x1234);   // `this` is never read

    // 1 + 2: contended lock.
    g_ready = CreateEventA(0, 1, 0, 0);
    void* thread = CreateThread(0, 0, holder, 0, 0, 0);
    WaitForSingleObject(g_ready, 0xFFFFFFFF);
    check(g_released == 0, "helper still holds the lock before the call");
    allocator->ClearPerformanceStats();
    check(g_released == 1, "the call waited for the lock");
    WaitForSingleObject(thread, 0xFFFFFFFF);
    CloseHandle(thread); CloseHandle(g_ready);
    check(view()->RecursionCount == 0 && view()->OwningThread == 0, "lock released after the call");

    // 3: owned by this thread already.
    EnterCriticalSection(g_allocatorLock);
    allocator->ClearPerformanceStats();
    check(view()->RecursionCount == 1, "recursion count unchanged");
    check((unsigned long)view()->OwningThread == GetCurrentThreadId(), "still owned by this thread");
    LeaveCriticalSection(g_allocatorLock);
    check(view()->RecursionCount == 0, "balanced");

    DeleteCriticalSection(g_allocatorLock);
    if (fails == 0) printf("009f26b0_TEST PASS\n");
    return fails;
}
