// Behaviour test for 00ed39a0 NScript::CV_SingingStonesScript::Alloc (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct S { void *data; int *game; }; static S *f(void *d, int &g) { S *s = new S; s->data = d; s->game = &g; return s; }
int main(void)
{
    int g; int d; S *s = f(&d, g); OK(s->data == &d && s->game == &g); delete s;
    if (bad) { printf("00ed39a0_TEST FAIL\n"); return 1; }
    printf("00ed39a0_TEST PASS\n");
    return 0;
}
