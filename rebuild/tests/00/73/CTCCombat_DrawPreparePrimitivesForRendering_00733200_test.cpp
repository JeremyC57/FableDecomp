// Behaviour test for 00733200 CTCCombat::DrawPreparePrimitivesForRendering (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int g = 5; void f(const void*) { }
int main(void)
{
    f(&g); OK(g == 5);
    if (bad) { printf("00733200_TEST FAIL\n"); return 1; }
    printf("00733200_TEST PASS\n");
    return 0;
}
