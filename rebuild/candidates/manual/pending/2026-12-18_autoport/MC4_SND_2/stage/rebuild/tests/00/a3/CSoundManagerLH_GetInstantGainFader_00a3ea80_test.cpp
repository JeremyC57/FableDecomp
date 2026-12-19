// Behaviour test for 00a3ea80 CSoundManagerLH::GetInstantGainFader (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static long lowest(unsigned long m) { for (unsigned long i = 0; i < 32; ++i) if (m & (1u << i)) return (long)i; return -1; }
static int present = 1; static float faders[4] = {0.1f, 0.2f, 0.3f, 0.4f};
static float f(unsigned long mask) { if (!present) return 0.0f; return faders[lowest(mask)]; }
int main(void)
{
    OK(f(0x4) == 0.3f && f(0x6) == 0.2f); present = 0; OK(f(1) == 0.0f);
    if (bad) { printf("00a3ea80_TEST FAIL\n"); return 1; }
    printf("00a3ea80_TEST PASS\n");
    return 0;
}
