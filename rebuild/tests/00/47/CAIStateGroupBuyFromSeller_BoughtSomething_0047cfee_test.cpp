// Test for row 0x0047CFEE CWorld::SetAsStarting3DRendering: a local CWorld model (FrameStarted3DRendering +0x8C) with a stub
// GetFrame; the member stores the current world frame.
#include <cstdio>
#include <cstddef>
static long g_frame;
class CWorld {
public:
    static long __fastcall GetFrame() { return g_frame; }
    void SetAsStarting3DRendering();
    char _pad00[0x8c];
    long FrameStarted3DRendering;                        // +0x8c
};
void CWorld::SetAsStarting3DRendering() { FrameStarted3DRendering = GetFrame(); }
int main() {
    if (offsetof(CWorld, FrameStarted3DRendering) != 0x8c) { printf("FAIL layout\n"); return 1; }
    CWorld world;
    world.FrameStarted3DRendering = 0;
    g_frame = 0x1234abcd;
    world.SetAsStarting3DRendering();
    if (world.FrameStarted3DRendering != 0x1234abcd) { printf("FAIL\n"); return 1; }
    g_frame = 7;
    world.SetAsStarting3DRendering();
    if (world.FrameStarted3DRendering != 7) { printf("FAIL\n"); return 1; }
    printf("BUYFROMSELLER_OK\n");
    return 0;
}
