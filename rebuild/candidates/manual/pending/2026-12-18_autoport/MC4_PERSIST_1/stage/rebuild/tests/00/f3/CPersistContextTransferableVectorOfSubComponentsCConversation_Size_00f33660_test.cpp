// Behaviour test for 00f33660 CPersistContext_TransferableVectorOfSubComponents<CConversation>::Size (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct E { char b[0x5c]; }; static long f(E* b, E* e) { return (long)(e - b); }
int main(void)
{
    E v[3]; OK(f(v, v + 3) == 3 && f(v, v) == 0);
    if (bad) { printf("00f33660_TEST FAIL\n"); return 1; }
    printf("00f33660_TEST PASS\n");
    return 0;
}
