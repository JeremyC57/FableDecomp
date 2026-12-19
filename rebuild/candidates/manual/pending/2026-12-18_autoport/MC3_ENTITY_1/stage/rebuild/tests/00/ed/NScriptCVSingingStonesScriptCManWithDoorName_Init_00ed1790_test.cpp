// Behaviour test for 00ed1790 NScript::CV_SingingStonesScript::CManWithDoorName::Init (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct G { int persistent; void SetThingPersistent(int, bool b) { persistent = b; } }; static void f(G &g) { g.SetThingPersistent(1, true); }
int main(void)
{
    G g; g.persistent = 0; f(g); OK(g.persistent == 1);
    if (bad) { printf("00ed1790_TEST FAIL\n"); return 1; }
    printf("00ed1790_TEST PASS\n");
    return 0;
}
