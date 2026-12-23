// Behaviour test of 0x00CAAB30: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBasePin.h"
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);
static bool Free(void* section) { return ((long*)section)[2] == 0 && ((long*)section)[3] == 0; }   // RecursionCount, OwningThread
struct Pin {                                    // CBasePin's vtable, m_Connected at +0x18
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {} virtual void v4() {}
    virtual long Active() { ++m_active; return m_result; }
    virtual long Inactive() { ++m_inactive; return m_result; }
    int m_active, m_inactive; long m_result; int m_pad[2]; void* m_Connected;
};
static Pin g_pin[4];
struct Filter {                                 // CBaseFilter's vtable, m_State +0x14, m_pLock +0x38
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {} virtual void v4() {} virtual void v5() {}
    virtual int GetPinCount() { return 4; }
    virtual void* GetPin(int n) { return &g_pin[n]; }
    int m_pad[4]; int m_State; int m_pad2[8]; void* m_pLock; int m_pad3[8];
};
static void Reset(Filter& f, int state) { f.m_State = state; for (int i = 0; i < 4; ++i) { g_pin[i].m_active = g_pin[i].m_inactive = 0; g_pin[i].m_result = 0; g_pin[i].m_Connected = &f; } }
int main()
{
    CHECK((char*)&g_pin[0].m_Connected - (char*)&g_pin[0] == 0x18);
    static Filter f; CRITICAL_SECTION cs; InitializeCriticalSection(&cs); f.m_pLock = &cs;
    CHECK((char*)&f.m_State - (char*)&f == 0x14 && (char*)&f.m_pLock - (char*)&f == 0x38);
    CBaseFilter* p = (CBaseFilter*)&f;
    Reset(f, 0);
    CHECK(p->CBaseFilter::Stop() == 0 && f.m_State == 0 && g_pin[0].m_inactive == 0);              // stopped already: no pin is asked
    Reset(f, 2); g_pin[1].m_Connected = 0;
    CHECK(p->CBaseFilter::Stop() == 0 && f.m_State == 0);
    CHECK(g_pin[0].m_inactive == 1 && g_pin[1].m_inactive == 0 && g_pin[2].m_inactive == 1 && g_pin[3].m_inactive == 1 && g_pin[0].m_active == 0);
    Reset(f, 1); g_pin[0].m_result = 1; g_pin[1].m_result = -5; g_pin[2].m_result = -6;
    CHECK(p->CBaseFilter::Stop() == -5 && f.m_State == 0 && g_pin[3].m_inactive == 1);             // the first error, but every pin is stopped
    CHECK(Free(&cs));
    if (g_fail) return 1;
    printf("00caab30_TEST PASS\n");
    return 0;
}
