// Behaviour test of 0x00C6AF50: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class Engine { public: virtual ~Engine() { } virtual void Commit(void*, bool) { } virtual bool Process(void* in, bool valid, void** out, unsigned int n); };   // slot 2
class CFloatReverbEngine { public: bool Process(void* pvInput, bool bInputValid, void** ppvOutput, unsigned int uiNumSamples); unsigned char m_raw[0x52c]; };
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static bool g_result = true; static int g_calls = 0; static void* g_self = 0; static bool g_valid = false;
bool Engine::Process(void* in, bool valid, void** out, unsigned int n)
{
    CHECK(this == g_self && in == (void*)1 && out == (void**)2 && (n == 128 || n == 1) && valid == g_valid); ++g_calls; return g_result;
}
int main()
{
    static CFloatReverbEngine e; Engine model;
    g_self = &e.m_raw[0x28c]; memcpy(g_self, &model, 4);
    long& limit = *(long*)&e.m_raw[0x524]; long& count = *(long*)&e.m_raw[0x528];
    limit = 128;
    CHECK(e.Process((void*)1, false, (void**)2, 128) && count == 128);
    CHECK(e.Process((void*)1, false, (void**)2, 128) && count == 256);           // twice the decay time is still allowed
    CHECK(!e.Process((void*)1, false, (void**)2, 1) && count == 257);
    g_valid = true;
    CHECK(e.Process((void*)1, true, (void**)2, 128) && count == 0);              // valid input starts the count again
    count = 5; g_result = false; g_valid = false;
    CHECK(!e.Process((void*)1, false, (void**)2, 128) && count == 0 && g_calls == 5);
    if (g_fail) return 1;
    printf("00c6af50_TEST PASS\n");
    return 0;
}
