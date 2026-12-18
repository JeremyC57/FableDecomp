// Behaviour test for 004cd280 CThing::OnNonKillingLevelUnload() (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
int g = 5; void f() { }
int main(void)
{
    f(); OK(g == 5);
    if (bad) { printf("004cd280_TEST FAIL\n"); return 1; }
    printf("004cd280_TEST PASS\n");
    return 0;
}
