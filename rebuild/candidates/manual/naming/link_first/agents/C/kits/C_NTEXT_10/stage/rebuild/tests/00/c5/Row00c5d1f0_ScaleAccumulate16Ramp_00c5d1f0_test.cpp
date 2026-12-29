// Behaviour test for 0x00C5D1F0 SalMixerSSE2::sse2MixFade, reached through the one caller in its file (sixteen blocks), linked with the row object.
#include <cstdio>
namespace SalMixerSSE2 { void __stdcall MixBlock16(const short* src, long* dst, short initial, short step); }   // calls the row
static __declspec(align(16)) short src[16 * 8 + 8]; static __declspec(align(16)) long dst[16 * 8 + 8];
static int High(int product) { int h = product / 65536; return product < 0 && product % 65536 ? h - 1 : h; }                 // the high word of the product
static short Sat(int v) { return (short)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); }                                  // paddsw
static bool Run(int initial, int step)
{
    int i, gain[8]; bool ok = true;
    for (i = 0; i < 8; ++i) gain[i] = (short)(initial + i * step);
    for (i = 0; i < 136; ++i) { src[i] = (short)(i * 509 - 31000); dst[i] = 1000 - i; }
    SalMixerSSE2::MixBlock16(src, dst, (short)initial, (short)step);
    for (i = 0; i < 128; ++i) { ok &= dst[i] == 1000 - i + 2 * High(src[i] * gain[i & 7]); gain[i & 7] = Sat(gain[i & 7] + (short)(step * 8)); }
    for (; i < 136; ++i) ok &= dst[i] == 1000 - i;                            // sixteen blocks, not one more
    return ok;
}

int main()
{
    bool ok = Run(16384, 0) && Run(0, 100) && Run(20000, -200) && Run(32000, 90) && Run(-20000, 150);   // the fourth one saturates
    std::printf(ok ? "00c5d1f0_TEST PASS\n" : "00c5d1f0_TEST FAIL\n");
    return ok ? 0 : 1;
}
