// Behaviour test for 00ce10a0 CActiveEntityScriptBase::OnInterrupted (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int hits = 0; struct E { void OnInterrupted() { ++hits; } };
static void f(E* e) { if (e) e->OnInterrupted(); }
int main(void)
{
    E e; f(&e); OK(hits == 1); f(0); OK(hits == 1);
    if (bad) { printf("00ce10a0_TEST FAIL\n"); return 1; }
    printf("00ce10a0_TEST PASS\n");
    return 0;
}
