// Behaviour test for 0x00C0A860 LHA::CEventPlayOptions::OverrideLoopCount(int): stores the count and marks it as given, linked with the row object.
#include <cstdio>
namespace LHA { class CEventPlayOptions { public: void OverrideLoopCount(int loopCount); void OverrideInterruptable(bool interruptable); }; }   // OverrideLoopCount is the row

int main()
{
    unsigned char w[0x60], was[0x60]; int i; for (i = 0; i < 0x60; ++i) was[i] = w[i] = (unsigned char)(i + 1); was[0x26] = w[0x26] = 0x05;
    LHA::CEventPlayOptions* options = (LHA::CEventPlayOptions*)w; bool ok = true;
    options->OverrideLoopCount(-7); ok &= *(int*)(w + 0x48) == -7 && w[0x26] == 0x25;
    for (i = 0; i < 0x60; ++i) if (i != 0x26 && (i < 0x48 || i > 0x4b)) ok &= w[i] == was[i];
    std::printf(ok ? "PARITY_OK\n" : "00c0a860_TEST FAIL\n");
    return ok ? 0 : 1;
}
