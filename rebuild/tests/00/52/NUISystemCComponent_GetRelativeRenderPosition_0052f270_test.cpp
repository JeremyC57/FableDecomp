// Behaviour test for 0052f270 NUISystem::CComponent::GetRelativeRenderPosition (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { V2 RelativeRenderPosition; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
V2 f(C &c) { return c.RelativeRenderPosition; }
int main(void)
{
    C c;
    c.RelativeRenderPosition.X = 9; c.RelativeRenderPosition.Y = 8; V2 r = f(c); OK(r.X == 9 && r.Y == 8);
    if (bad) { printf("0052f270_TEST FAIL\n"); return 1; }
    printf("0052f270_TEST PASS\n");
    return 0;
}
