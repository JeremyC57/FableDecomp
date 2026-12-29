// Behaviour test for 0x00F35C60, NFractal::CNoise::PerlinNoise(point) const. It links the row's object.
// The noise is compared with the same rule in double precision; it repeats after 256 in both directions and is 0 at whole numbers.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?PerlinNoise@CNoise@NFractal@@QBEMABVC2DVector@@@Z")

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
extern "C" float __fastcall Run(const Noise* noise, int, const Point* point);
#define CHECK(x) if (!(x)) { std::printf("00f35c60_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const float c[] = { -4096.0f, -4095.75f, -3840.25f, -3840.0f, -100.25f, -2.0f, -0.75f, 0.0f, 0.25f, 0.5f, 1.0f, 2.75f, 100.25f, 255.75f, 256.25f }; Fill();
    for (int x = 0; x < 15; ++x) for (int y = 0; y < 15; ++y) {
        Point p = { c[x], c[y] }, right = { c[x] + 256, c[y] }, up = { c[x], c[y] + 256 }; float v = Run(&g_noise, 0, &p);
        CHECK(std::fabs(v - Model(p.X, p.Y)) < 0.00001); CHECK(std::fabs(v - Run(&g_noise, 0, &right)) < 0.00001 && std::fabs(v - Run(&g_noise, 0, &up)) < 0.00001);
    }
    for (int x = -4; x <= 4; ++x) for (int y = -4; y <= 4; ++y) { Point p = { static_cast<float>(x), static_cast<float>(y) }; CHECK(Run(&g_noise, 0, &p) == 0.0f); }
    std::printf("00f35c60_TEST PASS\n");
    return 0;
}
