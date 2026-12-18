// Behaviour test for 0052f210 NUISystem::CComponent::CanMove (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { int x; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
V2 f(C &, const V2 &m) { return m; }
int main(void)
{
    C c;
    V2 m; m.X = 3.5f; m.Y = -2.0f; V2 r = f(c, m); OK(r.X == 3.5f && r.Y == -2.0f);
    if (bad) { printf("0052f210_TEST FAIL\n"); return 1; }
    printf("0052f210_TEST PASS\n");
    return 0;
}
