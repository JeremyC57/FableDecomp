// Behaviour test for 0x012248b0 the initializer of the float g_CUnprovenCosThreshold_014378b4, linked with the row's object: the start of the program runs it.
#include <cstdio>
extern float g_CUnprovenCosThreshold_014378b4;

int main()
{
    bool ok = g_CUnprovenCosThreshold_014378b4 > 11583.08f && g_CUnprovenCosThreshold_014378b4 < 11583.09f;
    std::printf(ok ? "012248b0_TEST PASS\n" : "012248b0_TEST FAIL\n");
    return ok ? 0 : 1;
}
