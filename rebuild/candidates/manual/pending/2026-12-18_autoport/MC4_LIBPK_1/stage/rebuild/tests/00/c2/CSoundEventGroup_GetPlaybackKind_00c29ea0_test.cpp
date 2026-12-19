// Behaviour test for 00c29ea0 CSoundEventGroup::GetPlaybackKind (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct M { int calls; int arg; bool playing; M* Next; void Do(int a) { ++calls; arg = a; } };
static int f(M* first) { first->Do(3); return first->arg; }
int main(void)
{
    M b = {0, 0, false, 0}; M a = {0, 0, false, &b}; OK(f(&a) == 3 && a.calls == 1 && b.calls == 0);
    if (bad) { printf("00c29ea0_TEST FAIL\n"); return 1; }
    printf("00c29ea0_TEST PASS\n");
    return 0;
}
