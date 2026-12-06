#include <cstdio>
static int g_att = -1;
struct Root { int pad[5]; bool Base(int a) { g_att = a; return a == 13; } bool WifeClothingLoveUpdate() { return Base(13); } };
int main()
{
    Root r; bool b = r.WifeClothingLoveUpdate();
    if (!b || g_att != 13) { std::printf("00986010_TEST FAIL\n"); return 1; }
    std::printf("00986010_TEST PASS\n");
    return 0;
}