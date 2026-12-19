// Behaviour test for 00a3e6a0 CSoundManagerLH::SetReverbParameters (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct R { float v[21]; }; static R block; static int present = 1;
static void f(const R& r) { if (present) { for (int i = 0; i < 21; ++i) block.v[i] = r.v[i]; } }
int main(void)
{
    R r; for (int i = 0; i < 21; ++i) r.v[i] = (float)i; f(r); OK(block.v[0] == 0.0f && block.v[20] == 20.0f); present = 0; r.v[0] = 9; f(r); OK(block.v[0] == 0.0f);
    if (bad) { printf("00a3e6a0_TEST FAIL\n"); return 1; }
    printf("00a3e6a0_TEST PASS\n");
    return 0;
}
