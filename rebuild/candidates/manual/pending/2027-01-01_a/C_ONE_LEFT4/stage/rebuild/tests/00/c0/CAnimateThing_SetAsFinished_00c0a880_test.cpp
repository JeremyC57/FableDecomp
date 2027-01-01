// Behaviour test for 0x00C0A880 LHA::CEventPlayOptions::OverrideInterruptable(bool): stores the flag and marks it as given, linked with the row object.
#include <cstdio>
namespace LHA { class CEventPlayOptions { public: void OverrideLoopCount(int loopCount); void OverrideInterruptable(bool interruptable); }; }   // OverrideInterruptable is the row

int main()
{
    unsigned char w[0x60], was[0x60]; int i; for (i = 0; i < 0x60; ++i) was[i] = w[i] = (unsigned char)(i + 1); was[0x26] = w[0x26] = 0x05;
    LHA::CEventPlayOptions* options = (LHA::CEventPlayOptions*)w; bool ok = true;
    options->OverrideInterruptable(true); ok &= w[0x54] == 1 && w[0x26] == 0x85;
    options->OverrideInterruptable(false); ok &= w[0x54] == 0 && w[0x26] == 0x85;
    for (i = 0; i < 0x60; ++i) if (i != 0x26 && i != 0x54) ok &= w[i] == was[i];
    std::printf(ok ? "BEHAVIOR_OK\n" : "00c0a880_TEST FAIL\n");
    return ok ? 0 : 1;
}
