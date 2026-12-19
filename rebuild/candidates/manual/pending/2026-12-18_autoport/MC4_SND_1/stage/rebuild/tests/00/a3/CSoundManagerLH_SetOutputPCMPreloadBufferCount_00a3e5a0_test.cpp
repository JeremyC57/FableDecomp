// Behaviour test for 00a3e5a0 CSoundManagerLH::SetOutputPCMPreloadBufferCount (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int calls = 0, present = 1; static double got = 0;
static void f(double v) { if (present) { ++calls; got = v; } }
int main(void)
{
    f(2.5); OK(calls == 1 && got == 2.5); present = 0; f(9.0); OK(calls == 1 && got == 2.5);
    if (bad) { printf("00a3e5a0_TEST FAIL\n"); return 1; }
    printf("00a3e5a0_TEST PASS\n");
    return 0;
}
