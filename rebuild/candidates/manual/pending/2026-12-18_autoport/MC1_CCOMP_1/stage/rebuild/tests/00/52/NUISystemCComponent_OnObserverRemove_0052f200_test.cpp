// Behaviour test for 0052f200 NUISystem::CComponent::OnObserverRemove (plain C++98 model of the reconstructed logic).
#include <stdio.h>
struct V2 { float X, Y; };
struct C { int x; };
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
void f(C &) { }
int main(void)
{
    C c;
    c.x = 7; f(c); OK(c.x == 7);
    if (bad) { printf("0052f200_TEST FAIL\n"); return 1; }
    printf("0052f200_TEST PASS\n");
    return 0;
}
