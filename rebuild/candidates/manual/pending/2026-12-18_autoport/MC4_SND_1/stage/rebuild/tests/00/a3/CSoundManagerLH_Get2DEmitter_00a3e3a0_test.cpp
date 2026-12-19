// Behaviour test for 00a3e3a0 CSoundManagerLH::Get2DEmitter (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct M { int pad[17]; void* emitter; void* receiver; }; static void* f(M* m, int which) { return which ? m->receiver : m->emitter; }
int main(void)
{
    int a = 1, b = 2; M m; m.emitter = &a; m.receiver = &b; OK(f(&m, 0) == &a); OK(f(&m, 1) == &b);
    if (bad) { printf("00a3e3a0_TEST FAIL\n"); return 1; }
    printf("00a3e3a0_TEST PASS\n");
    return 0;
}
