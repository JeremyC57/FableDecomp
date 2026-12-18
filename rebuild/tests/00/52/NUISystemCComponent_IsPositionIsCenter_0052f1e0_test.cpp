// Behaviour test for 0052f1e0 NUISystem::CComponent::IsPositionIsCenter (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { unsigned char FlagsSetTwo; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
bool f(const C &c) { return (c.FlagsSetTwo >> 1) & 1; }
int main(void)
{
    C c;
    c.FlagsSetTwo = 2; OK(f(c)); c.FlagsSetTwo = 0xFD; OK(!f(c));
    if (bad) { printf("0052f1e0_TEST FAIL\n"); return 1; }
    printf("0052f1e0_TEST PASS\n");
    return 0;
}
