// Behaviour test for 00a3e850 CSoundManagerLH::InitAtmos (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int present = 1; static const void* gotmap = 0; static float w = 0, dd = 0; static long gm = 0;
static void f(const void* m, float weight, float dist, long mask) { if (present) { gotmap = m; w = weight; dd = dist; gm = mask; } }
int main(void)
{
    int map; f(&map, 0.5f, 10.0f, 3); OK(gotmap == &map && w == 0.5f && dd == 10.0f && gm == 3); present = 0; f(0, 1, 1, 1); OK(gotmap == &map);
    if (bad) { printf("00a3e850_TEST FAIL\n"); return 1; }
    printf("00a3e850_TEST PASS\n");
    return 0;
}
