// Links the row's object: NBBBMaths::CCylinder::GetFirstIntersectionWithTriangle(corners, position, normal). Checked against a model (below: the triangle's plane cuts the cylinder in an ellipse; the first point where an edge crosses it, else the first
// corner in it, else the first corner when the triangle holds the middle; the point must lie between the caps) on seven triangles with known answers and on 20000 random ones. C3DVector::AccurateNormalise is bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
#include <cmath>
struct V3 { float X, Y, Z; V3() {} V3(float x, float y, float z) : X(x), Y(y), Z(z) {} };
struct V2 { float X, Y; V2() {} V2(float x, float y) : X(x), Y(y) {} };
static V3 sub(V3 a, V3 b) { return V3(a.X - b.X, a.Y - b.Y, a.Z - b.Z); }
static V3 add(V3 a, V3 b) { return V3(a.X + b.X, a.Y + b.Y, a.Z + b.Z); }
static V3 mul(V3 a, float s) { return V3(a.X * s, a.Y * s, a.Z * s); }
static float dot(V3 a, V3 b) { return a.X * b.X + a.Y * b.Y + a.Z * b.Z; }
static V3 cross(V3 a, V3 b) { return V3(a.Y * b.Z - a.Z * b.Y, a.Z * b.X - a.X * b.Z, a.X * b.Y - a.Y * b.X); }
static V3 norm(V3 a) { float m = std::sqrt(dot(a, a)); return m > 0 ? mul(a, 1.0f / m) : a; }
static const float D = 1e-4f;   // DELTA_NOTIONAL_ZERO
static bool InTri(const V2* p, V2 pos)
{
    V2 e(p[0].X - p[2].X, p[0].Y - p[2].Y), t(pos.X - p[2].X, pos.Y - p[2].Y);
    float sign = e.X * t.Y - e.Y * t.X;
    for (int i = 0; i != 2; ++i) {
        e = V2(p[i + 1].X - p[i].X, p[i + 1].Y - p[i].Y); t = V2(pos.X - p[i].X, pos.Y - p[i].Y);
        float c = e.X * t.Y - e.Y * t.X;
        if ((sign > 0 && c < 0) || (sign < 0 && c > 0)) return false;
    }
    return true;
}
struct Cyl { float Radius; V3 AxisBottom, AxisTop; };
static bool Try(const Cyl& c, V3 centre, V3 ma, V3 mi, V3 ax, float h, V2 pos, V3& ip, V3& on)
{
    V3 p = add(add(centre, mul(ma, pos.X)), mul(mi, pos.Y));
    V3 out = sub(p, c.AxisBottom);
    float hp = dot(out, ax) / (h * h);
    if (hp > -D && hp < 1.0f + D) { ip = p; on = sub(out, mul(ax, hp)); return true; }
    return false;
}
static int g_path;
static bool Hit(const Cyl& c, const V3* tri, V3& ip, V3& on)
{
    g_path = 0;
    V3 ax = sub(c.AxisTop, c.AxisBottom); float h = std::sqrt(dot(ax, ax));
    V3 n = cross(sub(tri[1], tri[0]), sub(tri[2], tri[0]));
    if (!(dot(n, n) > D * D)) return false;
    n = norm(n);
    float pd = dot(n, tri[0]), ca = dot(n, ax) / h;
    if (ca < -1) ca = -1; else if (ca > 1) ca = 1;
    if (!(std::fabs(ca) > D)) return false;
    V3 centre = add(c.AxisBottom, mul(ax, (pd - dot(n, c.AxisBottom)) / (ca * h)));
    V3 mi = cross(ax, n);
    if (!(dot(mi, mi) > D * D)) {
        mi.Z = 0;
        if (std::fabs(n.X) > std::fabs(n.Y)) { mi.Y = 1; mi.X = std::fabs(n.X) > D ? -(n.Y / n.X) : 0; }
        else { mi.X = 1; mi.Y = std::fabs(n.Y) > D ? -(n.X / n.Y) : 0; }
    }
    mi = norm(mi); V3 ma = norm(cross(mi, n));
    float r1 = c.Radius, r2 = c.Radius / ca;
    V2 pts[3], hits[6]; int np = 0, nh = 0;
    for (int k = 0; k < 3; ++k) { V3 o = sub(tri[k], centre); pts[np++] = V2(dot(o, ma), dot(o, mi)); }
    float r2s = r2 * r2, r1s = r1 * r1, pp = r2 * r1, pps = pp * pp;
    for (int i = 0; i < 3; ++i) {
        V2 s = pts[(i + 2) % 3], e = pts[(i + 3) % 3], l(e.X - s.X, e.Y - s.Y);
        float a = l.X * r1 * l.X * r1 + l.Y * r2 * l.Y * r2;
        float b = 2.0f * (l.Y * (s.Y * r2s) + l.X * (s.X * r1s));
        float cc = s.X * r1 * s.X * r1 + s.Y * r2 * s.Y * r2 - pps;
        float d = b * b - 4.0f * a * cc;
        if (d > 0) {
            d = std::sqrt(d);
            float l1 = (-b + d) / (2 * a), l2 = (-b - d) / (2 * a);
            if (l1 > -D && l1 < 1 + D) hits[nh++] = (V2(s.X + l1 * l.X, s.Y + l1 * l.Y));
            if (l2 > -D && l2 < 1 + D) hits[nh++] = (V2(s.X + l2 * l.X, s.Y + l2 * l.Y));
        }
    }
    for (size_t i = 0; i < (size_t)nh; ++i) if (Try(c, centre, ma, mi, ax, h, hits[i], ip, on)) { g_path = 1; return true; }
    long inside = 0;
    for (size_t i = 0; i < 3; ++i) {
        float lim = r2s;
        if (std::fabs(pts[i].Y) > D) { float sl = pts[i].X / pts[i].Y; sl = sl / r2 * r1; sl = sl * sl; lim = (r2s * sl + r1s) / (sl + 1); }
        if (pts[i].X * pts[i].X + pts[i].Y * pts[i].Y < lim) ++inside;
    }
    if (inside > 0) for (size_t i = 0; i < 3; ++i) if (Try(c, centre, ma, mi, ax, h, pts[i], ip, on)) { g_path = 2; return true; }
    if (InTri(pts, V2(0, 0)) && Try(c, centre, ma, mi, ax, h, pts[0], ip, on)) { g_path = 3; return true; }
    return false;
}
static bool Near(float a, float b) { return std::fabs(a - b) < 1e-3f; }
extern "C" const float Small; const float Small = 1e-4f; struct Corners { const V3 *first, *last, *end; };
extern "C" V3* __fastcall Normalise(V3* self, int) { float l = std::sqrt(self->X * self->X + self->Y * self->Y + self->Z * self->Z); self->X /= l; self->Y /= l; self->Z /= l; return self; }
extern "C" bool __fastcall Row(const Cyl* self, int, const Corners* corners, V3* position, V3* normal);
#pragma comment(linker, "/alternatename:@Row@20=?GetFirstIntersectionWithTriangle@CCylinder@NBBBMaths@@QBE_NABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@1@Z")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Small")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Normalise@8")
static bool Close(const V3& a, const V3& b) { return std::fabs(a.X - b.X) < 0.02f && std::fabs(a.Y - b.Y) < 0.02f && std::fabs(a.Z - b.Z) < 0.02f; }
static int g_paths[4], g_off = 0;
static int Both(const Cyl& c, const V3* t, V3& position, V3& normal) { NewHeap(); V3 a(77, 77, 77), b(77, 77, 77), p(77, 77, 77), n(77, 77, 77); bool want = Hit(c, t, a, b); Corners l = { t, t + 3, t + 3 }; Cyl was = c; bool got = Row(&c, 0, &l, &p, &n); position = p; normal = n; ++g_paths[g_path]; CHECK(g_wrong == 0 && Live() == 0 && std::memcmp(&was, &c, sizeof(c)) == 0); if (got != want || !Close(a, p) || !Close(b, n)) ++g_off; return got ? g_path : -1; }
static unsigned long g_seed = 1; static float Next(float size) { g_seed = g_seed * 1103515245 + 12345; return ((g_seed >> 16 & 0x7FFF) / 16384.0f - 1) * size; }
int main()
{
    V3 ip, on; Cyl c; c.Radius = 1.0f; c.AxisBottom = V3(0, 0, 0); c.AxisTop = V3(0, 0, 2); int run, i;
    V3 t1[3] = { V3(0, 0, 1), V3(2, 0, 1), V3(0, 2, 1) }; CHECK(Both(c, t1, ip, on) == 1 && Near(std::sqrt(ip.X * ip.X + ip.Y * ip.Y), 1) && Near(ip.Z, 1) && Near(on.Z, 0) && Near(std::sqrt(on.X * on.X + on.Y * on.Y), 1));      // crosses the circle
    V3 t2[3] = { V3(0.1f, 0, 1), V3(0.2f, 0, 1), V3(0.1f, 0.1f, 1) }; CHECK(Both(c, t2, ip, on) == 2 && Near(ip.X, 0.1f) && Near(ip.Y, 0) && Near(on.X, 0.1f) && Near(on.Z, 0));      // inside: the first corner
    V3 t3[3] = { V3(-10, -10, 1), V3(10, -10, 1), V3(0, 10, 1) }; CHECK(Both(c, t3, ip, on) == 3 && Near(ip.X, -10) && Near(ip.Y, -10) && Near(on.Z, 0));      // round the circle: the first corner
    V3 t4[3] = { V3(-10, -10, 5), V3(10, -10, 5), V3(0, 10, 5) }; CHECK(Both(c, t4, ip, on) == -1); V3 t5[3] = { V3(1, 0, 0), V3(1, 1, 0), V3(1, 0, 1) }; CHECK(Both(c, t5, ip, on) == -1); V3 t6[3] = { V3(0, 0, 0), V3(1, 1, 1), V3(2, 2, 2) }; CHECK(Both(c, t6, ip, on) == -1);      // above the cap, along the axis, no area
    V3 t7[3] = { V3(-3, 0, -1.6f), V3(3, 0, 3.6f), V3(0, 3, 1) }; CHECK(Both(c, t7, ip, on) == 1 && Near(std::sqrt(ip.X * ip.X + ip.Y * ip.Y), 1) && Near(ip.Z, 1 + ip.X * 13.0f / 15.0f) && Near(on.Z, 0)); CHECK(g_off == 0);      // a slanted plane
    for (run = 0; run < 20000; ++run) { float size = run % 4 == 0 ? 8.0f : run % 4 == 1 ? 3.0f : run % 4 == 2 ? 1.5f : 0.6f; V3 at(Next(2), Next(2), Next(2)), t[3]; c.Radius = 1.1f + Next(1); c.AxisBottom = at; do c.AxisTop = V3(at.X + (run % 5 ? Next(3) : 0), at.Y + (run % 5 ? Next(3) : 0), at.Z + Next(3)); while (dot(sub(c.AxisTop, at), sub(c.AxisTop, at)) < 0.25f); bool flat = run % 7 == 0; V3 mid = add(at, mul(sub(c.AxisTop, at), 0.5f)); float z = mid.Z + Next(1); for (i = 0; i < 3; ++i) t[i] = V3(mid.X + Next(size), mid.Y + Next(size), flat ? z : mid.Z + Next(size)); Both(c, t, ip, on); }
    CHECK(g_paths[0] > 1000 && g_paths[1] > 1000 && g_paths[2] > 300 && g_paths[3] > 100); if (g_off > 0) { ++g_bad; std::printf("%d of 20000 differ (%d %d %d %d)\n", g_off, g_paths[0], g_paths[1], g_paths[2], g_paths[3]); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a593f0_TEST PASS\n");
    return 0;
}
