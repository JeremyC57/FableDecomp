// Behaviour test for 0097c730 NEntityEvents::CEventCreatureCharging::GetType (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
int f() { return 0x25; }
int main(void)
{
    OK(f() == 0x25);
    if (bad) { printf("0097c730_TEST FAIL\n"); return 1; }
    printf("0097c730_TEST PASS\n");
    return 0;
}
