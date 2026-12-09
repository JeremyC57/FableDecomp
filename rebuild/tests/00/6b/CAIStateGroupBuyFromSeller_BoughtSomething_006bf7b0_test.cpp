// Test for row 0x006BF7B0 CTCBuyableHouse::ForceCheckIfWeNeedToCreateAnything: a local model (FrameToNextCheckIfWeNeedToCreateAnything
// +0x34) with a stub CWorld::GetFrame; the next check is due at the current frame.
#include <stdio.h>
#include <stddef.h>
static long g_frame;
class CWorld { public: static long __fastcall GetFrame() { return g_frame; } };
class CTCBuyableHouse {
public:
    void Force() { ForceCheckIfWeNeedToCreateAnything(); }
    char _pad00[0x34];
    long FrameToNextCheckIfWeNeedToCreateAnything;       // +0x34
private:
    void ForceCheckIfWeNeedToCreateAnything();
};
void CTCBuyableHouse::ForceCheckIfWeNeedToCreateAnything() { FrameToNextCheckIfWeNeedToCreateAnything = CWorld::GetFrame(); }
int main() {
    if (offsetof(CTCBuyableHouse, FrameToNextCheckIfWeNeedToCreateAnything) != 0x34) return 1;
    CTCBuyableHouse house;
    house.FrameToNextCheckIfWeNeedToCreateAnything = 1000;
    g_frame = 0x12345678;
    house.Force();
    if (house.FrameToNextCheckIfWeNeedToCreateAnything != 0x12345678) return 1;
    printf("BOUGHT_SOMETHING PASS\n");
    return 0;
}
