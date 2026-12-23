// Behaviour test of 0x00CAF890: links with the row's object, the callees are supplied here.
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
int main()
{
    CCmdQueue* q = Queue(); AT(int, 0x64) = 1; AT(REFERENCE_TIME, 0x68) = 9;
    CHECK(q->CCmdQueue::EndRun() == 0 && AT(int, 0x64) == 0 && AT(REFERENCE_TIME, 0x68) == 9 && g_advise == 1);
    CHECK(Free(&AT(CRITICAL_SECTION, 8)));
    if (g_fail) return 1;
    printf("00caf890_TEST PASS\n");
    return 0;
}
