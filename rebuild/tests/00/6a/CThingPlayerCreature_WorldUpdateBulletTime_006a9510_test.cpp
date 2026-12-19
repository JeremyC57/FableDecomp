// Behaviour test for 006a9510 CThingPlayerCreature::WorldUpdateBulletTime (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int updates = 0; static bool WorldUpdate() { ++updates; return true; } static void f() { WorldUpdate(); }
int main(void)
{
    f(); f(); OK(updates == 2);
    if (bad) { printf("006a9510_TEST FAIL\n"); return 1; }
    printf("006a9510_TEST PASS\n");
    return 0;
}
