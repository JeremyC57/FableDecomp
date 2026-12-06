#include <cstdio>
struct Root { bool HideUpdate() { return false; } };
int main()
{
    if (!(!Root().HideUpdate())) { std::printf("00982df0_TEST FAIL\n"); return 1; }
    std::printf("00982df0_TEST PASS\n");
    return 0;
}