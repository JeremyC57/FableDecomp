// Behaviour test for 00c29e70 CSoundEventGroup::QueryPlaying (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct M { int calls; int arg; bool playing; M* Next; void Do(int a) { ++calls; arg = a; } };
static bool f(M* first) { bool p = false; for (M* i = first; i && !p; ) { M* n = i->Next; ++i->calls; p = i->playing; i = n; } return p; }
int main(void)
{
    M c = {0, 0, false, 0}; M b = {0, 0, true, &c}; M a = {0, 0, false, &b}; OK(f(&a) && c.calls == 0 && b.calls == 1); b.playing = false; OK(!f(&a) && c.calls == 1); OK(!f(0));
    if (bad) { printf("00c29e70_TEST FAIL\n"); return 1; }
    printf("00c29e70_TEST PASS\n");
    return 0;
}
