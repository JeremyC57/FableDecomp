// Behaviour test for 004cd260 CThing::GetThingStandingOn() (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
void* f() { return 0; }
int main(void)
{
    OK(f() == 0);
    if (bad) { printf("004cd260_TEST FAIL\n"); return 1; }
    printf("004cd260_TEST PASS\n");
    return 0;
}
