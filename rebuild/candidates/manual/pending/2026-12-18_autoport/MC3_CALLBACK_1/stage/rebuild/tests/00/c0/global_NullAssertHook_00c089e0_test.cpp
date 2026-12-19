// Behaviour test for 00c089e0 _global::NullAssertHook (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int calls = 0; static void f(const char*) { ++calls; }
int main(void)
{
    f("x"); f(0); OK(calls == 2);
    if (bad) { printf("00c089e0_TEST FAIL\n"); return 1; }
    printf("00c089e0_TEST PASS\n");
    return 0;
}
