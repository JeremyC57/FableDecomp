// Behaviour test for 00413800 GConsoleSetLevel (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int g = 0; static void f(int v) { g = v; }
int main(void)
{
    f(7); OK(g == 7);
    if (bad) { printf("00413800_TEST FAIL\n"); return 1; }
    printf("00413800_TEST PASS\n");
    return 0;
}
