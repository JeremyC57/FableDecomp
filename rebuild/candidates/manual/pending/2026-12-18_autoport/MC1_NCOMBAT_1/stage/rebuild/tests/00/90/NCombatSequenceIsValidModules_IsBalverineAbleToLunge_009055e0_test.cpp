// Behaviour test for 009055e0 NCombatSequenceIsValidModules::IsBalverineAbleToLunge (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static bool f(bool can_lunge, bool knocked) { if (can_lunge && !knocked) return true; return false; }
int main(void)
{
    OK(f(true, false)); OK(!f(true, true)); OK(!f(false, false));
    if (bad) { printf("009055e0_TEST FAIL\n"); return 1; }
    printf("009055e0_TEST PASS\n");
    return 0;
}
