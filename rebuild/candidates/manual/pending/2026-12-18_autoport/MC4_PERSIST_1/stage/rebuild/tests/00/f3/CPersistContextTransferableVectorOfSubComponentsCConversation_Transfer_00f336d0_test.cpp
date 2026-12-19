// Behaviour test for 00f336d0 CPersistContext_TransferableVectorOfSubComponents<CConversation>::Transfer (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int hits = -1; struct E { int id; void Transfer() { hits = id; } }; static void f(E* v, long i) { v[i].Transfer(); }
int main(void)
{
    E v[3]; v[2].id = 7; f(v, 2); OK(hits == 7);
    if (bad) { printf("00f336d0_TEST FAIL\n"); return 1; }
    printf("00f336d0_TEST PASS\n");
    return 0;
}
