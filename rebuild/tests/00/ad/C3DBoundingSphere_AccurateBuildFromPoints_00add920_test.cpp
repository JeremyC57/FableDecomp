// Behaviour test for 0x00ADD920, C3DBoundingSphere::AccurateBuildFromPoints(points, count, error). It links the row's object.
// It starts from the sphere of FastBuildFromPoints. While the step (first 0.25) is above `error`, the centre moves by step * way to the farthest point, and
// the step shrinks to three quarters each time the farthest point is no nearer than the best so far. The best centre and its radius are the result.
// The numbers are compared with the same rule in double precision; without points the sphere stays as the fast one, all 0.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@20=?AccurateBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@JM@Z")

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
extern "C" void __fastcall Run(Sphere* sphere, int, const Vector* points, long count, float error);
#define CHECK(x) if (!(x)) { std::printf("00add920_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const float limit[] = { 0.3f, 0.25f, 0.2f, 0.1f, 0.02f, 0.001f }; int better = 0;
    for (int pattern = 0; pattern < 58; ++pattern) for (int n = 0; n <= 17; ++n) for (int l = 0; l < 6; ++l) {
        Vector p[17]; Points(p, pattern); Sphere s; std::memset(&s, 0x55, sizeof s); double c[3], best[3], r = Fast(p, n, c), least = 1e30, step = 0.25; std::memcpy(best, c, sizeof c);
        Run(&s, 0, p, n, limit[l]);
        if (!n) { CHECK(s.Center.X == 0 && s.Center.Y == 0 && s.Center.Z == 0 && s.Radius == 0); continue; }
        int steps = 0;
        while (step > limit[l]) {
            double far = 0; int at = 0; for (int i = 0; i < n; ++i) if (Away(p[i], c) > far) { far = Away(p[i], c); at = i; }
            bool nearer = far < least; if (nearer) { least = far; std::memcpy(best, c, sizeof c); }
            c[0] += (p[at].X - c[0]) * step; c[1] += (p[at].Y - c[1]) * step; c[2] += (p[at].Z - c[2]) * step; if (!nearer) step *= 0.75; ++steps;
        }
        double root = std::sqrt(least); if (steps && root < r * 0.98) ++better;
        if (!steps) { CHECK(Near(s.Center.X, best[0]) && Near(s.Center.Y, best[1]) && Near(s.Center.Z, best[2]) && s.Radius > 9.9e14f && s.Radius < 1.01e15f); continue; }      // no step at all: the radius is the root of the first limit, 1e30
        double inside = 0; double got[3] = { s.Center.X, s.Center.Y, s.Center.Z }; for (int i = 0; i < n; ++i) if (Away(p[i], got) > inside) inside = Away(p[i], got);
        CHECK(std::fabs(s.Radius - std::sqrt(inside)) < 0.0005 * (1 + s.Radius));      // the radius belongs to the centre
        CHECK(std::fabs(s.Radius - root) < 0.01 * (1 + root) && s.Radius < r * 1.0001 + 0.0001);
        if (steps < 4) CHECK(Near(s.Center.X, best[0]) && Near(s.Center.Y, best[1]) && Near(s.Center.Z, best[2]) && Near(s.Radius, root));
    }
    CHECK(better > 20);
    std::printf("00add920_TEST PASS\n");
    return 0;
}
