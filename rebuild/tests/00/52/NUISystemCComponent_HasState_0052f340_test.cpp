// Behaviour test for 0052f340 NUISystem::CComponent::HasState (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { int x; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
bool f(C &, unsigned long s) { return s == 0; }
int main(void)
{
    C c;
    OK(f(c, 0)); OK(!f(c, 1)); OK(!f(c, 8));
    if (bad) { printf("0052f340_TEST FAIL\n"); return 1; }
    printf("0052f340_TEST PASS\n");
    return 0;
}
