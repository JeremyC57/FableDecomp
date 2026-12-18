// Behaviour test for 00905510 NCombatSequenceIsValidModules::IsTargetHealthOver75Percent (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static bool f(float me, float target) { if (target > 0.75f) return true; return false; }
int main(void)
{
    OK(f(0.0f, 0.8f)); OK(!f(1.0f, 0.75f)); OK(!f(1.0f, 0.5f));
    if (bad) { printf("00905510_TEST FAIL\n"); return 1; }
    printf("00905510_TEST PASS\n");
    return 0;
}
