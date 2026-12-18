// Behaviour test for 0064427c NPlayerGui::CDrawRenown::ClearPrimitivesIfNecessary (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int cleared = 0; void f(bool drawing, int* bar) { if (!drawing && bar) ++cleared; }
int main(void)
{
    int b = 0; f(true, &b); f(false, 0); OK(cleared == 0); f(false, &b); OK(cleared == 1);
    if (bad) { printf("0064427c_TEST FAIL\n"); return 1; }
    printf("0064427c_TEST PASS\n");
    return 0;
}
