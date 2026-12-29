// Behaviour test for 0x006A4CF0, CThingPhysical::OnDie. It links the row's object.
// It calls CThing::OnDie once on the same object and nothing else.
#include <cstdio>

#define CHECK(x) if (!(x)) { std::printf("006a4cf0_TEST FAIL line %d\n", __LINE__); return 1; }
int main();
static int g_calls; static void* g_self;
class CThing { friend int main(); protected: virtual void OnDie(); };
void CThing::OnDie() { ++g_calls; g_self = this; }
class CThingPhysical : public CThing { friend int main(); protected: virtual void OnDie(); };
int main()
{
    static long thing[2][64];
    for (int i = 0; i < 2; ++i) { g_calls = 0; g_self = 0; ((CThingPhysical*)thing[i])->CThingPhysical::OnDie(); CHECK(g_calls == 1 && g_self == thing[i]) }
    for (int j = 0; j < 128; ++j) CHECK(thing[j / 64][j % 64] == 0)
    std::printf("PASS_006a4cf0\n");
    return 0;
}
