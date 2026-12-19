// Behaviour test for 00c5e330 CSalOutputKS::NotifyProc (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static unsigned int frames = 2, count = 3, waits = 0; static unsigned int seq[4] = {0, 1, 0, 2}; static unsigned int wait() { return seq[waits++]; }
static unsigned long f() { while (wait() != frames) { if (count) --count; } return 0; }
int main(void)
{
    OK(f() == 0); OK(waits == 4 && count == 0);
    if (bad) { printf("00c5e330_TEST FAIL\n"); return 1; }
    printf("00c5e330_TEST PASS\n");
    return 0;
}
