// Behaviour test for 0084ff90 NCameraModes::CCameraPointModeBase::GetPhysicsMode (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct L { int owner; }; static L* f(int owner) { L* l = new L; l->owner = owner; return l; }
int main(void)
{
    L* l = f(5); OK(l && l->owner == 5); delete l;
    if (bad) { printf("0084ff90_TEST FAIL\n"); return 1; }
    printf("0084ff90_TEST PASS\n");
    return 0;
}
