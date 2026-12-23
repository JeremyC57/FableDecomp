// Behaviour test of 0x00CADC10: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CBASEVIDEORENDERER
#include "engine/CBaseVideoRenderer.h"
class CRendererPosPassThru { public: unsigned char m_raw[0x50]; long RegisterMediaTime(IMediaSample* pMediaSample); };
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);
static bool Free(void* section) { return ((long*)section)[2] == 0 && ((long*)section)[3] == 0; }   // RecursionCount, OwningThread
struct Sample {                                 // IMediaSample's vtable
    virtual long __stdcall v0() { return 0; } virtual long __stdcall v1() { return 0; } virtual long __stdcall v2() { return 0; }
    virtual long __stdcall v3() { return 0; } virtual long __stdcall v4() { return 0; }
    virtual long __stdcall GetTime(REFERENCE_TIME* start, REFERENCE_TIME* end) { *start = 0x100000002i64; *end = 0x300000004i64; return m_result; }
    long m_result;
};
int main()
{
    static __int64 mem[10]; memset(mem, 0x55, sizeof(mem));
    CRendererPosPassThru* p = (CRendererPosPassThru*)mem; Sample s;
    InitializeCriticalSection((CRITICAL_SECTION*)&p->m_raw[0x1c]);
    REFERENCE_TIME* start = (REFERENCE_TIME*)&p->m_raw[0x38]; int* reset = (int*)&p->m_raw[0x48];
    s.m_result = -3;
    CHECK(p->RegisterMediaTime((IMediaSample*)&s) == -3 && start[0] == 0x5555555555555555i64 && *reset == 0x55555555);
    s.m_result = 0;
    CHECK(p->RegisterMediaTime((IMediaSample*)&s) == 0 && start[0] == 0x100000002i64 && start[1] == 0x300000004i64 && *reset == 0);
    CHECK(Free(&p->m_raw[0x1c]));
    if (g_fail) return 1;
    printf("00cadc10_TEST PASS\n");
    return 0;
}
