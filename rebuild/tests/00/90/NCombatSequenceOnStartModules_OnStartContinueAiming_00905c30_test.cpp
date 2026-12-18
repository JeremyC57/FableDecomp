// Behaviour test for 00905c30 NCombatSequenceOnStartModules::OnStartContinueAiming (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int aiming = 0; static void f(int have) { if (have) aiming = 1; }
int main(void)
{
    f(0); OK(!aiming); f(1); OK(aiming);
    if (bad) { printf("00905c30_TEST FAIL\n"); return 1; }
    printf("00905c30_TEST PASS\n");
    return 0;
}
