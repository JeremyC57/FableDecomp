// Behaviour test for 00905530 NCombatSequenceIsValidModules::IsMyHealthBelow30Percent (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static bool f(float me, float target) { if (me < 0.3f) return true; return false; }
int main(void)
{
    OK(f(0.2f, 1.0f)); OK(!f(0.3f, 0.0f)); OK(!f(0.9f, 0.0f));
    if (bad) { printf("00905530_TEST FAIL\n"); return 1; }
    printf("00905530_TEST PASS\n");
    return 0;
}
