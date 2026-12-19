// Behaviour test for 00f33680 CPersistContext_TransferableVectorOfSubComponents<CConversation>::AreDefaultValsApplied (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct E { unsigned char Setup : 1, Template : 1, DefaultValsApplied : 1; }; static bool f(E* v, long i) { return v[i].DefaultValsApplied != 0; }
int main(void)
{
    E v[2]; v[0].DefaultValsApplied = 0; v[1].DefaultValsApplied = 1; v[1].Setup = 0; OK(!f(v, 0) && f(v, 1));
    if (bad) { printf("00f33680_TEST FAIL\n"); return 1; }
    printf("00f33680_TEST PASS\n");
    return 0;
}
