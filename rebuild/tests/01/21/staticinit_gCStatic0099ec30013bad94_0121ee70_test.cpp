// Behaviour test for 0121ee70: a file-static object copy-constructed from another file-static object is built once, after its
// source, before main, and is not destroyed before main returns (the dynamic initializer + atexit registration retail emits).
#include <cstdio>
static int g_c = 0, g_copy = 0, g_d = 0, g_from = 0;
struct S { int v; S(int x) : v(x) { ++g_c; } S(const S& o) : v(o.v) { ++g_copy; g_from = o.v; } ~S() { ++g_d; } };
namespace { S g_source(7); S g_legacy(g_source); }
int main()
{
    if (g_c != 1 || g_copy != 1 || g_from != 7 || g_legacy.v != 7 || g_d != 0) { std::printf("0121ee70_TEST FAIL\n"); return 1; }

    std::printf("0121ee70_TEST PASS\n");
    return 0;
}
