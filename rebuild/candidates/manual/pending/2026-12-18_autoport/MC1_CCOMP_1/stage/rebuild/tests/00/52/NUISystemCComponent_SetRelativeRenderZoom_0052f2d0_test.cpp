// Behaviour test for 0052f2d0 NUISystem::CComponent::SetRelativeRenderZoom (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { V2 RelativeRenderZoom; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
V2 f(C &c, V2 z) { c.RelativeRenderZoom = z; return c.RelativeRenderZoom; }
int main(void)
{
    C c;
    V2 z; z.X = 1.5f; z.Y = 2.5f; V2 r = f(c, z); OK(r.X == 1.5f && r.Y == 2.5f && c.RelativeRenderZoom.Y == 2.5f);
    if (bad) { printf("0052f2d0_TEST FAIL\n"); return 1; }
    printf("0052f2d0_TEST PASS\n");
    return 0;
}
