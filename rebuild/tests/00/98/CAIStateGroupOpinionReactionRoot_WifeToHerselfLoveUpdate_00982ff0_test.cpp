#include <cstdio>
static int g_att = -1;
struct Root { int pad[5]; bool Base(int a) { g_att = a; return a == 13; } bool WifeToHerselfLoveUpdate() { return Base(13); } };
int main()
{
    Root r; bool b = r.WifeToHerselfLoveUpdate();
    if (!b || g_att != 13) { std::printf("00982ff0_TEST FAIL\n"); return 1; }
    std::printf("00982ff0_TEST PASS\n");
    return 0;
}