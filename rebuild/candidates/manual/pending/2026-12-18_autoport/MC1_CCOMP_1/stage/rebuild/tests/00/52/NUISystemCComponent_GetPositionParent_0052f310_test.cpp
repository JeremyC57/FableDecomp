// Behaviour test for 0052f310 NUISystem::CComponent::GetPositionParent (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { C *PPositionParent; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
C *f(C &c) { return c.PPositionParent; }
int main(void)
{
    C c;
    C d; c.PPositionParent = &d; OK(f(c) == &d);
    if (bad) { printf("0052f310_TEST FAIL\n"); return 1; }
    printf("0052f310_TEST PASS\n");
    return 0;
}
