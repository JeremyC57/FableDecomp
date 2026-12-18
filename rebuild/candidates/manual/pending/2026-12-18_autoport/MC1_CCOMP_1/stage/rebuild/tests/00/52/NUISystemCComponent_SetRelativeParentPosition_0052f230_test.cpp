// Behaviour test for 0052f230 NUISystem::CComponent::SetRelativeParentPosition (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { V2 RelativeParentPosition; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
void f(C &c, V2 &p) { c.RelativeParentPosition = p; }
int main(void)
{
    C c;
    V2 p; p.X = 1; p.Y = 2; f(c, p); OK(c.RelativeParentPosition.X == 1 && c.RelativeParentPosition.Y == 2);
    if (bad) { printf("0052f230_TEST FAIL\n"); return 1; }
    printf("0052f230_TEST PASS\n");
    return 0;
}
