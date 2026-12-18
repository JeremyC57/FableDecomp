// Behaviour test for 009059d0 NCombatSequenceIsValidModules::IsAbleToSummon (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static bool f(int has, long n) { if (has) return n > 0; return false; }
int main(void)
{
    OK(f(1, 2)); OK(!f(1, 0)); OK(!f(0, 5));
    if (bad) { printf("009059d0_TEST FAIL\n"); return 1; }
    printf("009059d0_TEST PASS\n");
    return 0;
}
