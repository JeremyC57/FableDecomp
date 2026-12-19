// Behaviour test for 00c271b0 _global::FullRange (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static float f(long, long, long, long) { return 1.0f; }
int main(void)
{
    OK(f(1, 2, 3, 4) == 1.0f); OK(f(0, 0, 0, 0) == 1.0f);
    if (bad) { printf("00c271b0_TEST FAIL\n"); return 1; }
    printf("00c271b0_TEST PASS\n");
    return 0;
}
