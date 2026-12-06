#include <cstdio>
static bool rule(bool has, bool just, int att) { (void)att; if (has && just) return false; return true; }
int main()
{
    if (!(rule(false,true,13) && rule(true,false,13) && !rule(true,true,13))) { std::printf("00985ef0_TEST FAIL\n"); return 1; }
    std::printf("00985ef0_TEST PASS\n");
    return 0;
}