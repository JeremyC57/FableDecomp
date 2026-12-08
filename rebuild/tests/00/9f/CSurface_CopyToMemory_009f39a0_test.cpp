// Behaviour test for CSurface::CopyToMemory (0x009F39A0): a copy of the row's logic on a stand-alone surface. A failed lock copies
// nothing; a non-linear format copies the whole locked block; a linear one copies src box height rows of width * byte depth bytes,
// stepping the locked pitch on the surface side and the given (or, when 0, the locked) pitch on the memory side.
#include <stdio.h>
#include <string.h>
struct Box { long TLX, TLY, BRX, BRY; long GetWidth() const { return BRX - TLX; } long GetHeight() const { return BRY - TLY; } };
struct Surface {
    unsigned char* mem; long pitch; long width, height, depth; bool linear; bool lockOk; int unlocks;
    void CopyToMemory(const Box* dest_area, void* pdest, const Box* src_area, long dest_pitch)
    {
        Box src_rect;
        if (src_area) src_rect = *src_area;
        else if (dest_area) { src_rect.TLX = 0; src_rect.TLY = 0; src_rect.BRX = dest_area->GetWidth(); src_rect.BRY = dest_area->GetHeight(); }
        else { src_rect.TLX = 0; src_rect.TLY = 0; src_rect.BRX = width; src_rect.BRY = height; }
        if (!lockOk) return;
        if (dest_pitch == 0) dest_pitch = pitch;
        if (!linear) {
            memcpy(pdest, mem, pitch * height);
        } else {
            unsigned char* ubdest = (unsigned char*)pdest;
            long line_length = width * depth;
            for (long y = 0; y < src_rect.GetHeight(); ++y)
                memcpy(ubdest + y * dest_pitch, mem + y * pitch, line_length);
        }
        ++unlocks;
    }
};
int main()
{
    int fails = 0;
    unsigned char surf[4 * 8]; for (int i = 0; i < 32; ++i) surf[i] = (unsigned char)(i + 1);
    Surface s = { surf, 8, 2, 4, 2, true, true, 0 };
    unsigned char out[64];
    // linear, whole surface, pitch 0 -> locked pitch 8: 4 rows of 4 bytes at stride 8
    memset(out, 0, sizeof out); s.CopyToMemory(0, out, 0, 0);
    for (int y = 0; y < 4; ++y) for (int x = 0; x < 8; ++x) { int want = x < 4 ? surf[y * 8 + x] : 0; if (out[y * 8 + x] != want) ++fails; }
    // linear, src box of height 2 and a tight pitch of 4
    Box b = { 1, 1, 2, 3 }; memset(out, 0, sizeof out); s.CopyToMemory(0, out, &b, 4);
    for (int i = 0; i < 4; ++i) if (out[i] != surf[i] || out[4 + i] != surf[8 + i]) ++fails;
    if (out[8] != 0) ++fails;
    // linear, no src box: dest box height 1
    Box d = { 0, 0, 2, 1 }; memset(out, 0, sizeof out); s.CopyToMemory(&d, out, 0, 4);
    if (out[0] != 1 || out[3] != 4 || out[4] != 0) ++fails;
    // non-linear: the whole block
    s.linear = false; memset(out, 0, sizeof out); s.CopyToMemory(0, out, &b, 4);
    if (memcmp(out, surf, 32) != 0 || out[32] != 0) ++fails;
    // failed lock: nothing copied, no unlock
    int before = s.unlocks; s.lockOk = false; memset(out, 0, sizeof out); s.CopyToMemory(0, out, 0, 0);
    if (out[0] != 0 || s.unlocks != before) ++fails;
    if (s.unlocks != 4) ++fails;
    if (fails) { printf("009f39a0_TEST FAIL %d\n", fails); return 1; }
    printf("009f39a0_TEST PASS\n");
    return 0;
}