// Behaviour test for 009056f0 NCombatSequenceIsValidModules::IsToFireRangedWeaponAtTarget (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int sub = 1, alive = 1, loaded = 1, aimed = 0, fleeing = 0, clear = 1; static bool f(void) { if (!sub) return false; if (alive) { if (loaded) { if (aimed || fleeing) { if (clear) return true; return false; } } } return false; }
int main(void)
{
    OK(!f()); aimed = 1; OK(f()); clear = 0; OK(!f()); clear = 1; aimed = 0; fleeing = 1; OK(f()); loaded = 0; OK(!f()); loaded = 1; sub = 0; OK(!f()); sub = 1; alive = 0; OK(!f());
    if (bad) { printf("009056f0_TEST FAIL\n"); return 1; }
    printf("009056f0_TEST PASS\n");
    return 0;
}
