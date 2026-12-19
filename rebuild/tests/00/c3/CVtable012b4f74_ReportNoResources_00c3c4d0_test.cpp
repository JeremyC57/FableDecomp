// Behaviour test for 00c3c4d0 CVtable_012b4f74::ReportNoResources (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct C { virtual long ReportNoResources(void*) { return -9; } };
int main(void)
{
    C c; OK(c.ReportNoResources(0) == -9);
    if (bad) { printf("00c3c4d0_TEST FAIL\n"); return 1; }
    printf("00c3c4d0_TEST PASS\n");
    return 0;
}
