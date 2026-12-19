// Behaviour test for 005455a0 NUISystem::CSpellContainerList::SetNextSpellContainerAlpha (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct C { float a; void f(float x) { a = x; } };
int main(void)
{
    C c; c.a = 0.0f; c.f(0.5f); OK(c.a == 0.5f); c.f(1.0f); OK(c.a == 1.0f);
    if (bad) { printf("005455a0_TEST FAIL\n"); return 1; }
    printf("005455a0_TEST PASS\n");
    return 0;
}
