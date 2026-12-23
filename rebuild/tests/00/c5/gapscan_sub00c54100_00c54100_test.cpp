// Behaviour test of 0x00C54100: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include "rebuild_abi.h"
#include "engine/CSalSwReverb.h"
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
int main()
{
    static double block[0x900 / 8];
    CHECK(((const CSalSwReverb*)block)->CSalSwReverb::IsSoftware());
    if (g_fail) return 1;
    printf("PASS_00c54100\n");
    return 0;
}
