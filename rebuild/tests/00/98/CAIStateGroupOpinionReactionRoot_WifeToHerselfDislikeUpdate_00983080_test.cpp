#include <cstdio>
static int g_att = -1;
struct Root { int pad[5]; bool Base(int a) { g_att = a; return a == 16; } bool WifeToHerselfDislikeUpdate() { return Base(16); } };
int main()
{
    Root r; bool b = r.WifeToHerselfDislikeUpdate();
    if (!b || g_att != 16) { std::printf("00983080_TEST FAIL\n"); return 1; }
    std::printf("00983080_TEST PASS\n");
    return 0;
}