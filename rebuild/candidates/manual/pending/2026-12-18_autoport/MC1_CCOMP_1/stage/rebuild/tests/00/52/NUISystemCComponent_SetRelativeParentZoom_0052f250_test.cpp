// Behaviour test for 0052f250 NUISystem::CComponent::SetRelativeParentZoom (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { V2 RelativeParentZoom; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
void f(C &c, V2 &p) { c.RelativeParentZoom = p; }
int main(void)
{
    C c;
    V2 p; p.X = 0.5f; p.Y = 4; f(c, p); OK(c.RelativeParentZoom.X == 0.5f && c.RelativeParentZoom.Y == 4);
    if (bad) { printf("0052f250_TEST FAIL\n"); return 1; }
    printf("0052f250_TEST PASS\n");
    return 0;
}
