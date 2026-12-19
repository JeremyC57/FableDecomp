// Behaviour test for 00c574a0 CVtable_012b8ed4::LockChunk (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct C { virtual void* LockChunk() { return frame; } unsigned char frame[0x600]; };
int main(void)
{
    C c; OK(c.LockChunk() == c.frame);
    if (bad) { printf("00c574a0_TEST FAIL\n"); return 1; }
    printf("00c574a0_TEST PASS\n");
    return 0;
}
