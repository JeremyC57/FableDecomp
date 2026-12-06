#include <cstdio>
static int g_att = -1;
struct Root { int pad[5]; bool Base(int a) { g_att = a; return a == 14; } bool WifeClothingLikeUpdate() { return Base(14); } };
int main()
{
    Root r; bool b = r.WifeClothingLikeUpdate();
    if (!b || g_att != 14) { std::printf("00986020_TEST FAIL\n"); return 1; }
    std::printf("00986020_TEST PASS\n");
    return 0;
}