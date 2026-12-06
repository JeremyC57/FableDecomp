#include <cstdio>
static int g_att = -1;
struct Root { int pad[5]; bool Base(int a) { g_att = a; return a == 17; } bool WifeGeneralHateUpdate() { return Base(17); } };
int main()
{
    Root r; bool b = r.WifeGeneralHateUpdate();
    if (!b || g_att != 17) { std::printf("009830a0_TEST FAIL\n"); return 1; }
    std::printf("009830a0_TEST PASS\n");
    return 0;
}