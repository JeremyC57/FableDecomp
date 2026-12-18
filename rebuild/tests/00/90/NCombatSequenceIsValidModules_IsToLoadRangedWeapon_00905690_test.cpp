// Behaviour test for 00905690 NCombatSequenceIsValidModules::IsToLoadRangedWeapon (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int alive = 1, loaded = 0; static bool f(int have) { if (have && alive) { if (!loaded) return true; } return false; }
int main(void)
{
    OK(f(1)); OK(!f(0)); loaded = 1; OK(!f(1)); loaded = 0; alive = 0; OK(!f(1));
    if (bad) { printf("00905690_TEST FAIL\n"); return 1; }
    printf("00905690_TEST PASS\n");
    return 0;
}
