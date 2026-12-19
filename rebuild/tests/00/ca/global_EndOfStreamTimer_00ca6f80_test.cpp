// Behaviour test for 00ca6f80 _global::EndOfStreamTimer (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct R { int fired; void TimerCallback() { ++fired; } }; static void f(unsigned long user) { ((R*)user)->TimerCallback(); }
int main(void)
{
    R r; r.fired = 0; f((unsigned long)&r); OK(r.fired == 1);
    if (bad) { printf("00ca6f80_TEST FAIL\n"); return 1; }
    printf("00ca6f80_TEST PASS\n");
    return 0;
}
