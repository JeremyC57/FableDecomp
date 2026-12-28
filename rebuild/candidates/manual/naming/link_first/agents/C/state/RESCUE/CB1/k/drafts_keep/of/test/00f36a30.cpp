// Behaviour test for 0x00F36A30, NFractal::CHeteroTerrainFractal::GetFractalHeight(point) const. It links the row's object.
// The first octave, then each further one times its exponent (+8) times the sum so far, the point moving on by Lacunarity (+0x408), a part of an octave (+0x410) by
// its part. The sum plus 0.48 is divided by 1.5 and held between 0 and 1. The numbers are compared with the same rule in double precision.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?GetFractalHeight@CHeteroTerrainFractal@NFractal@@UBENABVC2DVector@@@Z")

#include <cmath>
struct Point { float X, Y; };
struct Noise { long P[512]; Point G2[512]; unsigned long Seed; };
static Noise g_noise;
static void Fill() { static const Point g[6] = { { 1, 0 }, { 0, -1 }, { -0.6f, 0.8f }, { 0.8f, 0.6f }, { -1, 0 }, { 0, 1 } }; for (int i = 0; i < 512; ++i) { g_noise.P[i] = (73 * (i & 255) + 19) & 255; g_noise.G2[i] = g[(i & 255) % 6]; } }
// The noise at a point: the four corners of its cell, each weighted with 3 t^2 - 2 t^3 in both directions, in double precision.
static double Model(float px, float py)
{
    double x = px + 4096.0, y = py + 4096.0; int ix = static_cast<int>(x), iy = static_cast<int>(y); double fx = x - ix, fy = y - iy, sx = fx * fx * (3 - 2 * fx), sy = fy * fy * (3 - 2 * fy), sum = 0;
    for (int dx = 0; dx < 2; ++dx) for (int dy = 0; dy < 2; ++dy) { const Point& g = g_noise.G2[g_noise.P[g_noise.P[(ix + dx) & 255] + ((iy + dy) & 255)]]; sum += (dx ? sx : 1 - sx) * (dy ? sy : 1 - sy) * ((fx - dx) * g.X + (fy - dy) * g.Y); }
    return sum;
}
struct Fractal { void* VTable; long Pad; double Exponent[128]; double Lacunarity, Octaves; const Noise* Source; };
extern "C" double __fastcall Run(const Fractal* fractal, int, const Point* point);
#define CHECK(x) if (!(x)) { std::printf("00f36a30_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static Fractal f; f.Source = &g_noise; Fill(); int low = 0, high = 0, between = 0;
    for (int big = 0; big < 2; ++big) for (int o = 4; o <= 28; ++o) for (int j = 0; j < 32; ++j) {
        f.Octaves = o * 0.25; f.Lacunarity = 1.125 + big; for (int i = 0; i < 128; ++i) f.Exponent[i] = big ? 40.0 / (i + 1) : 1.0 / (i + 1);
        Point p = { (j - 16) * 0.067f, (j % 7 - 3) * 0.137f }, kept = p; double value = Model(p.X, p.Y); float x = static_cast<float>(p.X * f.Lacunarity), y = static_cast<float>(p.Y * f.Lacunarity); int i = 1;
        for (; i < f.Octaves; ++i) { value += Model(x, y) * f.Exponent[i] * value; x = static_cast<float>(x * f.Lacunarity); y = static_cast<float>(y * f.Lacunarity); }
        double part = f.Octaves - static_cast<int>(f.Octaves); if (part != 0) value += part * Model(x, y) * f.Exponent[i] * value;
        value = (value + 0.48) / 1.5; if (value < 0) { value = 0; ++low; } else if (value > 1) { value = 1; ++high; } else ++between;
        CHECK(std::fabs(Run(&f, 0, &p) - value) < (big ? 0.002 : 0.00001)); CHECK(p.X == kept.X && p.Y == kept.Y);
    }
    CHECK(low > 5 && high > 5 && between > 100);
    std::printf("00f36a30_TEST PASS\n");
    return 0;
}
