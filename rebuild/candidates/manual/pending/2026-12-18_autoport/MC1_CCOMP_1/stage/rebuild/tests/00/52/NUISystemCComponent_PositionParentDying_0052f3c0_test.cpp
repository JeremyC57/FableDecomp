// Behaviour test for 0052f3c0 NUISystem::CComponent::PositionParentDying (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { C *PPositionParent; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
void f(C &c, C *p) { if (c.PPositionParent == p) c.PPositionParent = 0; }
int main(void)
{
    C c;
    C d, e; c.PPositionParent = &d; f(c, &e); OK(c.PPositionParent == &d); f(c, &d); OK(c.PPositionParent == 0);
    if (bad) { printf("0052f3c0_TEST FAIL\n"); return 1; }
    printf("0052f3c0_TEST PASS\n");
    return 0;
}
