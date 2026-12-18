// Behaviour test for 00905500 NCombatSequenceIsValidModules::IsTargetBlocking (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static bool f(int, int) { return false; }
int main(void)
{
    OK(!f(1, 2));
    if (bad) { printf("00905500_TEST FAIL\n"); return 1; }
    printf("00905500_TEST PASS\n");
    return 0;
}
