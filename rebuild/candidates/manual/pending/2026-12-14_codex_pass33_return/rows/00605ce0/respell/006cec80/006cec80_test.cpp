#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <limits.h>
#include <stdio.h>
class CTCWife { public: bool IsMarriedToThePlayer() const; };
class CWorld { public: static long __fastcall GetFrame(); static void SetFixtureFrame(long frame) { Frame = frame; } private: static long Frame; };
long CWorld::Frame = 0;
#ifndef FABLE_TEST_NATIVE_PANEL
inline long __fastcall CWorld::GetFrame() { return Frame; }
#endif
int main()
{
    const long frames[] = {LONG_MIN, -1024, -1, 0, 1, 1024, LONG_MAX};
    long wife[0xec/4] = {0};
    for (unsigned i = 0; i < 8192; ++i) {
        long frame = i < 49 ? frames[i%7] : static_cast<long>(i*2654435761u);
        long marriage = i < 49 ? frames[(i/7)%7] : (i%3 ? static_cast<long>(i*1103515245u) : frame);
        wife[0x20/4] = marriage;
        CWorld::SetFixtureFrame(frame);
        assert(CWorld::GetFrame() == frame);
        assert(reinterpret_cast<CTCWife*>(wife)->IsMarriedToThePlayer() == (marriage <= frame));
        assert(wife[0x20/4] == marriage && CWorld::GetFrame() == frame);
    }
    puts("006cec80_TEST PASS 8192 signed frame and equality cases");
    return 0;
}
