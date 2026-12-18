// Behaviour test for 0052f290 NUISystem::CComponent::GetRelativeRenderZoom (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { V2 RelativeRenderZoom; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
V2 f(C &c) { return c.RelativeRenderZoom; }
int main(void)
{
    C c;
    c.RelativeRenderZoom.X = 2; c.RelativeRenderZoom.Y = 3; V2 r = f(c); OK(r.X == 2 && r.Y == 3);
    if (bad) { printf("0052f290_TEST FAIL\n"); return 1; }
    printf("0052f290_TEST PASS\n");
    return 0;
}
