// Behaviour test for 0x00ADD690, C3DBoundingSphere::FastBuildFromPoints(points, count). It links the row's object.
// The centre is the centre of the box around all points and the origin; the radius reaches the farthest point. Without points it is all 0.
// The numbers are compared with the same rule in double precision.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@16=?FastBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@J@Z")

#include <cmath>
struct Vector { float X, Y, Z; };
struct Sphere { Vector Center; float Radius; };
static bool Near(double a, double b) { return std::fabs(a - b) < 0.00002 * (1 + std::fabs(b)); }
static double Away(const Vector& a, const double* c) { double x = a.X - c[0], y = a.Y - c[1], z = a.Z - c[2]; return x * x + y * y + z * z; }
// The box around the points and the origin, its centre, and the farthest point from it.
static double Fast(const Vector* p, int n, double* c)
{
    double lo[3] = { 0, 0, 0 }, hi[3] = { 0, 0, 0 };
    for (int i = 0; i < n; ++i) { double v[3] = { p[i].X, p[i].Y, p[i].Z }; for (int k = 0; k < 3; ++k) { if (v[k] < lo[k]) lo[k] = v[k]; if (v[k] > hi[k]) hi[k] = v[k]; } }
    for (int k = 0; k < 3; ++k) c[k] = (lo[k] + hi[k]) / 2;
    double far = 0; for (int i = 0; i < n; ++i) if (Away(p[i], c) > far) far = Away(p[i], c);
    return std::sqrt(far);
}
static void Points(Vector* p, int pattern)
{
    for (int i = 0; i < 17; ++i) {
        float x = (i % 5) * 1.5f + 1, y = (i % 3) * 2 + 0.25f, z = (12 - i) * 0.5f + (i % 7) * 0.125f;
        if (pattern == 1) { x = -x; y = -y; z = -z - 9; }
        if (pattern == 2) { if (i % 2) x = -x; if (i % 3) z = -z; }
        if (pattern == 3) { x = 7; y = -2; z = 3; }
        if (pattern > 3) { x *= 0.5f; y *= 0.5f; z *= 0.5f; }
        p[i].X = x; p[i].Y = y; p[i].Z = z;
    }
    if (pattern > 3) { float* v = &p[(pattern - 4) / 6].X + (pattern - 4) / 2 % 3; *v = pattern % 2 ? -90.0f - pattern : 90.0f + pattern; }      // one point lies far out: each of the first nine, in each direction
}
extern "C" void __fastcall Run(Sphere* sphere, int, const Vector* points, long count);
#define CHECK(x) if (!(x)) { std::printf("00add690_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    for (int pattern = 0; pattern < 58; ++pattern) for (int n = 0; n <= 17; ++n) {
        Vector p[17]; Points(p, pattern); Sphere s[2]; std::memset(s, 0x55, sizeof s); double c[3], r = Fast(p, n, c);
        Run(&s[0], 0, p, n); CHECK(Near(s[0].Center.X, c[0]) && Near(s[0].Center.Y, c[1]) && Near(s[0].Center.Z, c[2]) && Near(s[0].Radius, r));
        CHECK(*reinterpret_cast<unsigned long*>(&s[1]) == 0x55555555ul);
    }
    std::printf("00add690_TEST PASS\n");
    return 0;
}
