// Behaviour test for 0052f2b0 NUISystem::CComponent::SetRelativeRenderPosition (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { V2 RelativeRenderPosition; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
void f(C &c, V2 p) { c.RelativeRenderPosition = p; }
int main(void)
{
    C c;
    V2 p; p.X = -1; p.Y = 6; f(c, p); OK(c.RelativeRenderPosition.X == -1 && c.RelativeRenderPosition.Y == 6);
    if (bad) { printf("0052f2b0_TEST FAIL\n"); return 1; }
    printf("0052f2b0_TEST PASS\n");
    return 0;
}
