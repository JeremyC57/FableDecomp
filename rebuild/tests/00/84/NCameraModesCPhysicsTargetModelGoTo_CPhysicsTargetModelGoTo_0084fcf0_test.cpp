// Behaviour test for 0084fcf0 NCameraModes::CPhysicsTargetModelGoTo constructor (plain C++98 model): the two references are kept.
#include <stdio.h>
struct B { int x; }; struct M { int y; };
struct Sub { B& Owner; const M& CameraManager; Sub(B& o, const M& m) : Owner(o), CameraManager(m) {} virtual ~Sub() {} };
struct GoTo : Sub { GoTo(B& o, const M& m) : Sub(o, m) {} };
int main(void)
{
    B b; M m; GoTo g(b, m);
    if (&g.Owner != &b || &g.CameraManager != &m) { printf("0084fcf0_TEST FAIL\n"); return 1; }
    printf("0084fcf0_TEST PASS\n");
    return 0;
}
