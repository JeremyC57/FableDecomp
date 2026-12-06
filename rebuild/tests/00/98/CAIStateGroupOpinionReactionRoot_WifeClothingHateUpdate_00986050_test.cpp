#include <cstdio>
static int g_att = -1;
struct Root { int pad[5]; bool Base(int a) { g_att = a; return a == 17; } bool WifeClothingHateUpdate() { return Base(17); } };
int main()
{
    Root r; bool b = r.WifeClothingHateUpdate();
    if (!b || g_att != 17) { std::printf("00986050_TEST FAIL\n"); return 1; }
    std::printf("00986050_TEST PASS\n");
    return 0;
}