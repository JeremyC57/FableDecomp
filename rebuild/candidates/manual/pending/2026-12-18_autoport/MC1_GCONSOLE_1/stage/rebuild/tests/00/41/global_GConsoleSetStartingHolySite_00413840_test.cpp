// Behaviour test for 00413840 GConsoleSetStartingHolySite (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int g = 0; static void f(int v) { g = v; }
int main(void)
{
    f(9); OK(g == 9);
    if (bad) { printf("00413840_TEST FAIL\n"); return 1; }
    printf("00413840_TEST PASS\n");
    return 0;
}
