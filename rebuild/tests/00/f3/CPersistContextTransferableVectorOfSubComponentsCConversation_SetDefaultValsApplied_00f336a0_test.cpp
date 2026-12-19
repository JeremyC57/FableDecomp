// Behaviour test for 00f336a0 CPersistContext_TransferableVectorOfSubComponents<CConversation>::SetDefaultValsApplied (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct E { unsigned char Setup : 1, Template : 1, DefaultValsApplied : 1; }; static void f(E* v, long i, bool b) { v[i].DefaultValsApplied = b; }
int main(void)
{
    E v[2]; v[1].Setup = 1; v[1].Template = 0; v[1].DefaultValsApplied = 0; f(v, 1, true); OK(v[1].DefaultValsApplied && v[1].Setup && !v[1].Template); f(v, 1, false); OK(!v[1].DefaultValsApplied);
    if (bad) { printf("00f336a0_TEST FAIL\n"); return 1; }
    printf("00f336a0_TEST PASS\n");
    return 0;
}
