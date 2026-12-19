// Behaviour test for 00c5d720 _global::WaveOutProc (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static long queued = 3; static int locks = 0; static void f(unsigned int msg) { if (msg == 0x3BD) { ++locks; --queued; } }
int main(void)
{
    f(0x3BB); OK(queued == 3 && locks == 0); f(0x3BD); OK(queued == 2 && locks == 1);
    if (bad) { printf("00c5d720_TEST FAIL\n"); return 1; }
    printf("00c5d720_TEST PASS\n");
    return 0;
}
