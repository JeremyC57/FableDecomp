// Behaviour test for 00413880 GConsoleEnableCodeSectionLoading (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int made = 0; static bool flag = false; static void f(bool v) { if (!made) made = 1; flag = v; }
int main(void)
{
    f(true); OK(made && flag); f(false); OK(made == 1 && !flag);
    if (bad) { printf("00413880_TEST FAIL\n"); return 1; }
    printf("00413880_TEST PASS\n");
    return 0;
}
