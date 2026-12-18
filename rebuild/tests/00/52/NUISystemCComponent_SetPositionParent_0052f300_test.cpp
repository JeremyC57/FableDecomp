// Behaviour test for 0052f300 NUISystem::CComponent::SetPositionParent (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { C *PPositionParent; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
void f(C &c, C *p) { c.PPositionParent = p; }
int main(void)
{
    C c;
    C d; f(c, &d); OK(c.PPositionParent == &d); f(c, 0); OK(c.PPositionParent == 0);
    if (bad) { printf("0052f300_TEST FAIL\n"); return 1; }
    printf("0052f300_TEST PASS\n");
    return 0;
}
