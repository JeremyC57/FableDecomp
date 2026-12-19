// Behaviour test for 00cdd440 NScript::CQ_SunnyvaleMasterScript::vcall{8} (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct B { virtual int a() { return 1; } virtual int b() { return 2; } virtual int c() { return 3; } };
struct S : B { virtual int c() { return 30; } };
int main(void)
{
    S s; int (B::*m)() = &B::c; OK((s.*m)() == 30);
    if (bad) { printf("00cdd440_TEST FAIL\n"); return 1; }
    printf("00cdd440_TEST PASS\n");
    return 0;
}
