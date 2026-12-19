// Behaviour test for 00404a70 NUISystem::CIME::Callback_free (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static void *freed = 0; static void model_free(void *p) { freed = p; } static void f(void *p) { model_free(p); }
int main(void)
{
    int x; f(&x); OK(freed == &x); f(0); OK(freed == 0);
    if (bad) { printf("00404a70_TEST FAIL\n"); return 1; }
    printf("00404a70_TEST PASS\n");
    return 0;
}
