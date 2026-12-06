#include <cstdio>
static int g_att = -1;
struct Root { int pad[5]; bool Base(int a) { g_att = a; return a == 15; } bool WifeGeneralNeutralUpdate() { return Base(15); } };
int main()
{
    Root r; bool b = r.WifeGeneralNeutralUpdate();
    if (!b || g_att != 15) { std::printf("00983040_TEST FAIL\n"); return 1; }
    std::printf("00983040_TEST PASS\n");
    return 0;
}