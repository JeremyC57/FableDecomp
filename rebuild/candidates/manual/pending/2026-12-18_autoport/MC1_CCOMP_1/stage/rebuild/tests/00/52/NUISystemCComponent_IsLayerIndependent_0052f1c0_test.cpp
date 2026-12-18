// Behaviour test for 0052f1c0 NUISystem::CComponent::IsLayerIndependent (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { unsigned char Flags; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
bool f(const C &c) { return (c.Flags >> 5) & 1; }
int main(void)
{
    C c;
    c.Flags = 0x20; OK(f(c)); c.Flags = 0xDF; OK(!f(c)); c.Flags = 0xFF; OK(f(c));
    if (bad) { printf("0052f1c0_TEST FAIL\n"); return 1; }
    printf("0052f1c0_TEST PASS\n");
    return 0;
}
