// Behaviour test for 00c29dd0 CSoundEventGroup::Set3DPosition (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct M { int calls; int arg; bool playing; M* Next; void Do(int a) { ++calls; arg = a; } };
static void f(M* first, int a) { for (M* i = first; i; ) { M* n = i->Next; i->Do(a); i = n; } }
int main(void)
{
    M b = {0, 0, false, 0}; M a = {0, 0, false, &b}; f(&a, 5); OK(a.calls == 1 && b.calls == 1 && b.arg == 5); f(0, 1); OK(a.calls == 1);
    if (bad) { printf("00c29dd0_TEST FAIL\n"); return 1; }
    printf("00c29dd0_TEST PASS\n");
    return 0;
}
