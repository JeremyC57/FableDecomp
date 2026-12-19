// Behaviour test for 00b11bd0 NParticleEngine::CPSCEmitterGeneric::GetUpdateParam (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct V { float x, y, z; }; static bool have = true; static int calcs = 0; static unsigned Calc() { ++calcs; return 77; }
static bool Get(V& o, unsigned key) { if (!have || key != 77) return false; o.x = 1; o.y = 2; o.z = 3; return true; }
static bool f(V& d, unsigned idx, bool tan) { if (idx != 0) return false; d.z = d.y = d.x = 0; if (!tan) { static unsigned key = Calc(); V o; if (Get(o, key)) { d.x += o.x; d.y += o.y; d.z += o.z; } } return true; }
int main(void)
{
    V d; d.x = 5; OK(!f(d, 1, false) && d.x == 5); OK(f(d, 0, true) && d.x == 0 && calcs == 0); OK(f(d, 0, false) && d.x == 1 && d.z == 3 && calcs == 1); have = false; OK(f(d, 0, false) && d.y == 0 && calcs == 1);
    if (bad) { printf("00b11bd0_TEST FAIL\n"); return 1; }
    printf("00b11bd0_TEST PASS\n");
    return 0;
}
