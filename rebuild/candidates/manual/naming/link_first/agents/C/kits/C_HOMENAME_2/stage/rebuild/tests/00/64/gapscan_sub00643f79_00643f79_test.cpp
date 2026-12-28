// Behaviour test for 0x00643F79: CDrawQuestInfo::UpdateTimer(timer, seconds) -- empty
// The object stays as it is, for several numbers and times.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* info, void* edx, long timer, float seconds);
#pragma comment(linker, "/alternatename:@Function@16=?UpdateTimer@CDrawQuestInfo@NPlayerGui@@QAEXJM@Z")
int main()
{
    char info[0x100]; memset(info, 0x5A, sizeof info);
    for (long timer = -1; timer < 5; ++timer) Function(info, 0, timer, timer * 1.5f);
    for (int i = 0; i < (int)sizeof info; ++i) CHECK(info[i] == 0x5A);
    printf(g_fails ? "00643f79_TEST FAIL\n" : "PASS_00643f79\n");
    return g_fails ? 1 : 0;
}
