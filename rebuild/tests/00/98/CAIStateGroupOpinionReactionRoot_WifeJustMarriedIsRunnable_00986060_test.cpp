#include <cstdio>
static bool rule(bool has, bool just, int att) { if (has && just && (att == 13 || att == 14)) return true; return false; }
int main()
{
    if (!(!rule(false,true,13) && !rule(true,false,13) && rule(true,true,13) && rule(true,true,14) && !rule(true,true,15))) { std::printf("00986060_TEST FAIL\n"); return 1; }
    std::printf("00986060_TEST PASS\n");
    return 0;
}