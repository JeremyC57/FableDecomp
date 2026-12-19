// Behaviour test for 0x00B122C0 NParticleEngine::CPSCEmitterGeneric::InterpolateTo (model of the row's logic): enum / parameter-id fields
// take the target's value only past t = 0.5; quantised fields (one-bit flags included) become round(a * (1 - t) + b * t); the spline's
// tension is blended and its control points interpolated element-wise (missing elements count as the zero vector).
#include <cstdio>
#include <cmath>
#include <vector>
static long Round(float v) { return (long)floor(v + 0.5f); }
static unsigned long Blend(unsigned long a, unsigned long b, float t) { return (unsigned long)Round(a * (1.0f - t) + b * t); }
static unsigned long Select(unsigned long a, unsigned long b, float t) { return t > 0.5f ? b : a; }
struct P { float x, y, z; };
struct Model { unsigned long type, posParam, size, solid, pps; unsigned short scalingZ; float tension; std::vector<P> points; bool hasSpline; };
static void Interp(Model& m, const Model& o, float t)
{
    m.type = Select(m.type, o.type, t); m.posParam = Select(m.posParam, o.posParam, t);
    m.size = Blend(m.size, o.size, t); m.solid = Blend(m.solid, o.solid, t) & 1; m.pps = Blend(m.pps, o.pps, t) & 0x3fff;
    m.scalingZ = (unsigned short)(Blend(m.scalingZ, o.scalingZ, t) & 0x7ff);
    if (m.hasSpline) {
        m.tension = m.tension * (1.0f - t) + o.tension * t;
        size_t n = m.points.size() > o.points.size() ? m.points.size() : o.points.size();
        std::vector<P> r(n);
        for (size_t i = 0; i < n; ++i) {
            P a = i < m.points.size() ? m.points[i] : P(); P b = i < o.points.size() ? o.points[i] : P();
            if (i >= m.points.size()) { a.x = a.y = a.z = 0; } if (i >= o.points.size()) { b.x = b.y = b.z = 0; }
            r[i].x = a.x * (1 - t) + b.x * t; r[i].y = a.y * (1 - t) + b.y * t; r[i].z = a.z * (1 - t) + b.z * t;
        }
        m.points = r;
    }
}
int main()
{
    bool ok = true;
    Model a = {}; a.type = 1; a.posParam = 10; a.size = 100; a.solid = 0; a.pps = 1000; a.scalingZ = 2047; a.tension = 0.5f; a.hasSpline = true;
    P p0 = { 0, 0, 0 }, p1 = { 2, 4, 6 }; a.points.push_back(p0);
    Model b = a; b.type = 3; b.posParam = 20; b.size = 300; b.solid = 1; b.pps = 3000; b.scalingZ = 1; b.tension = 1.0f; b.points.clear(); b.points.push_back(p1); b.points.push_back(p1);
    Model m = a; Interp(m, b, 0.25f);
    ok = ok && m.type == 1 && m.posParam == 10 && m.size == 150 && m.solid == 0 && m.pps == 1500 && m.scalingZ == 1536;   // 1535.5 rounds up (to even)
    ok = ok && m.points.size() == 2 && m.points[0].x == 0.5f && m.points[1].z == 1.5f && fabs(m.tension - 0.625f) < 1e-6f;
    m = a; Interp(m, b, 0.75f);
    ok = ok && m.type == 3 && m.posParam == 20 && m.size == 250 && m.solid == 1 && m.pps == 2500;
    m = a; Interp(m, b, 0.5f); ok = ok && m.type == 1 && m.posParam == 10;           // exactly halfway keeps the own value
    m = a; m.hasSpline = false; Interp(m, b, 1.0f); ok = ok && m.points.size() == 1 && m.tension == 0.5f;
    std::printf(ok ? "00b122c0_TEST PASS\n" : "00b122c0_TEST FAIL\n");
    return ok ? 0 : 1;
}
