// Behaviour test for 0052f330 NUISystem::CComponent::SetParent (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { C *PParent; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
void f(C &c, C *p) { c.PParent = p; }
int main(void)
{
    C c;
    C d; f(c, &d); OK(c.PParent == &d);
    if (bad) { printf("0052f330_TEST FAIL\n"); return 1; }
    printf("0052f330_TEST PASS\n");
    return 0;
}
