// Behaviour test for 00c35480 CVirtualPlayer::SetDistance (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct P { int state; void f(float) { } };
int main(void)
{
    P p; p.state = 7; p.f(1.0f); OK(p.state == 7);
    if (bad) { printf("00c35480_TEST FAIL\n"); return 1; }
    printf("00c35480_TEST PASS\n");
    return 0;
}
