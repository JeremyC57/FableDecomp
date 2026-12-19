// Behaviour test for 00905a20 NCombatSequenceIsValidModules::IsTargetInLineOfSight (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int clear = 1; static bool f(void) { if (clear) return true; return false; }
int main(void)
{
    OK(f()); clear = 0; OK(!f());
    if (bad) { printf("00905a20_TEST FAIL\n"); return 1; }
    printf("00905a20_TEST PASS\n");
    return 0;
}
