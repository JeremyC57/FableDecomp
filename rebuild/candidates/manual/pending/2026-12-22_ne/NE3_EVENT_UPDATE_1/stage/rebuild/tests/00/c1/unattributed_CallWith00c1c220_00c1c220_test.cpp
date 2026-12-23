// Init sets the default reverb parameters, the 21 values of the block at 0x012B3238, on this object.
#include "../src/compiled/00/c1/unattributed_CallWith00c1c220_00c1c220.cpp"
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00c1c220_TEST FAIL: %s\n", #x); return 1; }
static int calls; static void* object; static LHA::CReverbParameters seen;
void CAudioResources::SetReverbParameters(const LHA::CReverbParameters& p) { ++calls; object = this; seen = p; }
int main()
{
    static double room[4]; int i;
    static const float expected[21] = { -10000, -10000, -10000, 0.1f, 0.1f, 0.1f, -10000, 0, -10000, 0, 0.1f, 0, 0, 0.075f, 0, 0.04f, 0, 100, 20, 0, 0 };
    reinterpret_cast<CAudioResources*>(room)->Init();
    CHECK(calls == 1 && object == room && sizeof(seen) == 84);
    for (i = 0; i < 21; ++i) CHECK(seen.Parameters[i] == expected[i]);
    std::printf("00c1c220_TEST PASS\n");
    return 0;
}
