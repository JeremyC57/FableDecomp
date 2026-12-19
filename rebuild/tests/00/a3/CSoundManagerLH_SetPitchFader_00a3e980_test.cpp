// Behaviour test for 00a3e980 CSoundManagerLH::SetPitchFader (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static long lowest(unsigned long m) { for (unsigned long i = 0; i < 32; ++i) if (m & (1u << i)) return (long)i; return -1; }
static int calls = 0, present = 1; static long fader = 99; static double got = 0;
static void f(unsigned long mask, double v) { if (present) { long i = lowest(mask); ++calls; fader = i; got = v; } }
int main(void)
{
    f(0x0c, 0.75); OK(calls == 1 && fader == 2 && got == 0.75); f(0, 1.0); OK(fader == -1); present = 0; f(1, 3.0); OK(calls == 2);
    if (bad) { printf("00a3e980_TEST FAIL\n"); return 1; }
    printf("00a3e980_TEST PASS\n");
    return 0;
}
