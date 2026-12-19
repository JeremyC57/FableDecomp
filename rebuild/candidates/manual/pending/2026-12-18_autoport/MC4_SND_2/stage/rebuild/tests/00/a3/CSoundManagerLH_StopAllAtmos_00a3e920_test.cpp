// Behaviour test for 00a3e920 CSoundManagerLH::StopAllAtmos (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int present = 1; static const void* map = (const void*)1; static int calls = 0;
static void f() { if (present) { ++calls; map = 0; } }
int main(void)
{
    f(); OK(calls == 1 && map == 0); present = 0; f(); OK(calls == 1);
    if (bad) { printf("00a3e920_TEST FAIL\n"); return 1; }
    printf("00a3e920_TEST PASS\n");
    return 0;
}
