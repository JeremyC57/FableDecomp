// Behaviour test for 0x00404CE0: the result is the hot-key test's.
#include <cstdio>
static int g_n = 0; static bool Ignore(const void* m) { ++g_n; return m != 0; }
static bool Filter(void* m) { return Ignore(m); }
static bool Check() { int x; return Filter(&x) && !Filter(0) && g_n == 2; }
int main()
{
    bool ok = Check();
    std::printf(ok ? "00404ce0_TEST PASS\n" : "00404ce0_TEST FAIL\n");
    return ok ? 0 : 1;
}