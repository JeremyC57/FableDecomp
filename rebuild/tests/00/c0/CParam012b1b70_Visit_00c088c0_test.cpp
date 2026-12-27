// Behaviour test for 00c088c0 CParam_012b1b70::Visit (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int purged = 0; struct H { void DeleteUnreferencedSamples() { ++purged; } };
struct V { virtual void Visit(void* item) { static_cast<H*>(item)->DeleteUnreferencedSamples(); } };
int main(void)
{
    H h; V v; v.Visit(&h); OK(purged == 1);
    if (bad) { printf("00c088c0_TEST FAIL\n"); return 1; }
    printf("00c088c0_TEST PASS\n");
    return 0;
}
