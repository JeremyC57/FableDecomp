#include <cstdio>
static int g_att = -1;
struct Root { int pad[5]; bool Base(int a) { g_att = a; return a == 16; } bool WifeFeelingDislikeUpdate() { return Base(16); } };
int main()
{
    Root r; bool b = r.WifeFeelingDislikeUpdate();
    if (!b || g_att != 16) { std::printf("00983060_TEST FAIL\n"); return 1; }
    std::printf("00983060_TEST PASS\n");
    return 0;
}