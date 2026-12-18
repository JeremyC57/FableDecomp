// Behaviour test for 0052f1f0 NUISystem::CComponent::GetDefIndex (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { long DefIndex; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
long f(const C &c) { return c.DefIndex; }
int main(void)
{
    C c;
    c.DefIndex = 1234; OK(f(c) == 1234); c.DefIndex = -1; OK(f(c) == -1);
    if (bad) { printf("0052f1f0_TEST FAIL\n"); return 1; }
    printf("0052f1f0_TEST PASS\n");
    return 0;
}
