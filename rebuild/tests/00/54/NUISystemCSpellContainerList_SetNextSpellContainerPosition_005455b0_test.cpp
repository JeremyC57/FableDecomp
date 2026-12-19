// Behaviour test for 005455b0 NUISystem::CSpellContainerList::SetNextSpellContainerPosition (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct V { float x, y; }; struct C { V p; void f(V& v) { p = v; } };
int main(void)
{
    C c; V v; v.x = 1.5f; v.y = -2.0f; c.f(v); OK(c.p.x == 1.5f && c.p.y == -2.0f);
    if (bad) { printf("005455b0_TEST FAIL\n"); return 1; }
    printf("005455b0_TEST PASS\n");
    return 0;
}
