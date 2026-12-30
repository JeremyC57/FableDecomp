// Links the row's object: CPSCRenderSprite::GetComponentCost. With a sprite bank: two polygons per particle (or twice the number of crossed sprites when flag 0x40 is set) and the square of the larger of the start and end sizes
// (11 bits for 0 to 20, two decimals), scaled by the largest scale of the system. With a trail bank: two polygons and the area width * length (at most 2, half of it). Compared with the same sums in double.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Cost { float Polys, Pixels, Two, Render; };
struct System { unsigned char a[0x50]; unsigned long Flags; unsigned char b[0xC]; float Scale[3]; unsigned long After; };         // bit 7 of the flags: particles are scaled
static unsigned long g_self[0x20]; static System g_system;
static double Near(double a, double b) { double d = a - b; if (d < 0) d = -d; double m = b < 0 ? -b : b; return d <= m * 1e-5 + 1e-5; }
static double Rounded(double value) { double v = value * 100; long n = (long)(v + 0.5); return n / 100.0; }              // two decimals
static double Largest(double s) { return s * (g_system.Flags & 0x80 ? (g_system.Scale[0] > g_system.Scale[1] ? (g_system.Scale[0] > g_system.Scale[2] ? g_system.Scale[0] : g_system.Scale[2]) : (g_system.Scale[1] > g_system.Scale[2] ? g_system.Scale[1] : g_system.Scale[2])) : 1.0); }
static void Field(int offset, int shift, int bits, unsigned long value) { unsigned long& w = g_self[offset / 4]; unsigned long mask = ((1u << bits) - 1) << shift; w = (w & ~mask) | (value << shift & mask); }
extern "C" void __fastcall Row(void* self, int, Cost* cost, const System* system, float particles, float);
#pragma comment(linker, "/alternatename:@Row@24=?GetComponentCost@CPSCRenderSprite@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z")
static const float g_scales[4][3] = { { 1, 1, 1 }, { 2, 0.5f, 0.25f }, { 0.5f, 3, 1.5f }, { 0.5f, 0.75f, 4 } };
static void Trail(double* want, double particles, unsigned long width, unsigned long length)
{
    double w = Largest(Rounded(width * 10.0 / 1023)), l = length * 0.001; if (l > 2) l = 2; l = Largest(l * 0.5); double area = w * l * particles; want[0] += 2 * particles; want[1] += area; want[3] += area + 2 * particles;
}
int main()
{
    static const unsigned long sizes[6] = { 0, 3, 700, 1234, 2046, 2047 }; int bank, i, j, k, f;
    for (bank = 0; bank < 4; ++bank) for (i = 0; i < 6; ++i) for (j = 0; j < 6; ++j) for (k = 0; k < 4; ++k) for (f = 0; f < 4; ++f) {
        std::memset(g_self, f & 1 ? 0xFF : 0, sizeof(g_self)); std::memset(&g_system, 0x5A, sizeof(g_system)); g_system.Flags = f & 2 ? 0x80 : 0xFFFFFF7F; std::memcpy(g_system.Scale, g_scales[k], 12);
        unsigned long crossed = (unsigned long)(5 * k + j + 1) & 31, length = (unsigned long)(j == 0 ? 4095 : 511 * j), width = sizes[i] / 2; bool flag = (i + j + k) % 2 == 0;
        g_self[3] = bank & 1 ? 7 : 0; g_self[4] = bank & 2 ? 9 : 0; Field(0x28, 15, 11, sizes[i]); Field(0x2C, 7, 11, sizes[j]); Field(0x20, 18, 1, flag); Field(0x28, 10, 5, crossed); Field(0x30, 21, 10, width); Field(0x24, 10, 12, length);
        Cost c = { 10, 20, 30, 40 }; double want[4] = { 10, 20, 30, 40 }, particles = 1.5 + 3 * k, a = Rounded(sizes[i] * 20.0 / 2047), b = Rounded(sizes[j] * 20.0 / 2047), size = Largest(a > b ? a : b), polys = (flag ? 2.0 * crossed : 2.0) * particles;
        if (bank & 1) { want[0] += polys; want[3] += size * size * particles + polys; } if (bank & 2) Trail(want, particles, width, length);
        Row(g_self, 0, &c, &g_system, (float)particles, 77.0f); CHECK(Near(c.Polys, want[0]) && Near(c.Pixels, want[1]) && c.Two == 30 && Near(c.Render, want[3]));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00af90c0_TEST PASS\n");
    return 0;
}
