// Behaviour test for 00cdd040 CPersistContext_TransferableVector<bool>::Size (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct E { char b[0x5c]; }; static long f(E* b, E* e) { return (long)(e - b); }
int main(void)
{
    E v[3]; OK(f(v, v + 3) == 3 && f(v, v) == 0);
    if (bad) { printf("00cdd040_TEST FAIL\n"); return 1; }
    printf("00cdd040_TEST PASS\n");
    return 0;
}
