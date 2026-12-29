// Behaviour test for 0x01224600 the initializer of the float g_CUnprovenCosThreshold_01436e04, linked with the row's object: the start of the program runs it.
#include <cstdio>
extern float g_CUnprovenCosThreshold_01436e04;

int main()
{
    bool ok = g_CUnprovenCosThreshold_01436e04 > 11583.08f && g_CUnprovenCosThreshold_01436e04 < 11583.09f;
    std::printf(ok ? "01224600_TEST PASS\n" : "01224600_TEST FAIL\n");
    return ok ? 0 : 1;
}
