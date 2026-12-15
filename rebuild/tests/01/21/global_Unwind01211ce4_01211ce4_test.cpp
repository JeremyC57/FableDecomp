// Behaviour test for 0x00c165a0 (PKCCustomDrivers::PKCCustomDrivers): the reconstructed logic run over a host model of its callees.
#include <cstdio>
#include <cstring>
#include <cmath>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; std::printf("check failed line %d\n", __LINE__); } } while (0)
struct CHelper { void* source; CHelper(void* s) : source(s) {} };
struct PKCCustomDrivers {
    virtual ~PKCCustomDrivers() { delete m_pHelper; }
    void* m_pSource; CHelper* m_pHelper;
    PKCCustomDrivers(void* source) : m_pSource(source), m_pHelper(0) { m_pHelper = new CHelper(m_pSource); }
};
static void Run()
{
    int token = 5;
    PKCCustomDrivers a(&token);
    CHECK(a.m_pSource == &token && a.m_pHelper != 0 && a.m_pHelper->source == &token);
}

int main()
{
    Run();
    if (g_fail) { std::printf("00c165a0_TEST FAIL\n"); return 1; }
    std::printf("01211ce4_TEST PASS\n");
    return 0;
}