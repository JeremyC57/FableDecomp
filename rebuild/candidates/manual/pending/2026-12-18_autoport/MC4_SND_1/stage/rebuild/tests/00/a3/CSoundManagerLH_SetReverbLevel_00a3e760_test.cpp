// Behaviour test for 00a3e760 CSoundManagerLH::SetReverbLevel (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int calls = 0, present = 1; static double ga = 0, gb = 0;
static void f(double a, double b) { if (present) { ++calls; ga = a; gb = b; } }
int main(void)
{
    f(0.5, 250.0); OK(calls == 1 && ga == 0.5 && gb == 250.0); present = 0; f(1.0, 2.0); OK(calls == 1 && ga == 0.5);
    if (bad) { printf("00a3e760_TEST FAIL\n"); return 1; }
    printf("00a3e760_TEST PASS\n");
    return 0;
}
