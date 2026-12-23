// Behaviour test of 0x00CB0040: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CCmdQueue.h"
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);
static bool Free(void* section) { return ((long*)section)[2] == 0 && ((long*)section)[3] == 0; }   // RecursionCount, OwningThread
static int g_advise = 0;
void CCmdQueue::SetTimeAdvise() { ++g_advise; }
static __int64 g_mem[14];                       // the queue's storage: m_Lock +0x08, m_dwAdvise +0x54, m_pClock +0x60, m_bRunning +0x64, m_StreamTimeOffset +0x68
#define AT(type, offset) (*(type*)((char*)g_mem + (offset)))
static CCmdQueue* Queue() { memset(g_mem, 0, sizeof(g_mem)); InitializeCriticalSection(&AT(CRITICAL_SECTION, 8)); return (CCmdQueue*)g_mem; }
struct Clock {                                  // IReferenceClock's vtable
    virtual long __stdcall QueryInterface() { return 0; } virtual unsigned long __stdcall AddRef() { return ++m_refs; } virtual unsigned long __stdcall Release() { return --m_refs; }
    virtual long __stdcall GetTime() { return 0; } virtual long __stdcall AdviseTime() { return 0; } virtual long __stdcall AdvisePeriodic() { return 0; }
    virtual long __stdcall Unadvise(unsigned long cookie) { m_cookie = cookie; return 0; }
    int m_refs; unsigned long m_cookie;
};
int main()
{
    CCmdQueue* q = Queue(); static Clock a, b;
    CHECK(q->CCmdQueue::SetSyncSource((IReferenceClock*)&a) == 0 && AT(void*, 0x60) == &a && a.m_refs == 1 && g_advise == 1);
    CHECK(q->CCmdQueue::SetSyncSource((IReferenceClock*)&b) == 0 && AT(void*, 0x60) == &b && a.m_refs == 0 && a.m_cookie == 0 && b.m_refs == 1);
    AT(unsigned long, 0x54) = 77;
    CHECK(q->CCmdQueue::SetSyncSource(0) == 0 && AT(void*, 0x60) == 0 && b.m_refs == 0 && b.m_cookie == 77 && AT(unsigned long, 0x54) == 0 && g_advise == 3);
    CHECK(Free(&AT(CRITICAL_SECTION, 8)));
    if (g_fail) return 1;
    printf("00cb0040_TEST PASS\n");
    return 0;
}
