// Behaviour test for 0x00816410 NHitLocations::CPhysicalPrimitiveCylinder::GetClosestPointToPos2D(const CThing&, const C3DVector&, C3DVector&) const, linked with
// the row's object: the flattened axis makes an ellipse round its middle (half of the flat length along the axis, the radius across), or a circle of the radius if
// the axis is not longer than the radius. The answer is the nearer one of the two stationary points of the distance; line_out is the flat unit vector from the middle
// to it. The angle is found to 0.001 turns, so points are compared to 0.007 of the longer half axis. 600 positions are also held against 20000 points of the
// ellipse each.
#include <stdio.h>
#include <string.h>
#include <math.h>
static char g_log[128]; static void Log(const char* f, long a, long b) { char t[48]; sprintf(t, f, a, b); if (strlen(g_log) + strlen(t) < sizeof(g_log)) strcat(g_log, t); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;                                                                    // 0x0129BA3C
class C3DVector { public: float X, Y, Z; C3DVector& AccurateNormalise(); };
C3DVector& C3DVector::AccurateNormalise() { Log("N ", 0, 0); float m = (float)sqrt(X * X + Y * Y + Z * Z); X /= m; Y /= m; Z /= m; return *this; }
class CRightHandedSet { public: C3DVector Up, Forward; };
class CCharString { public: long Data; ~CCharString(); }; CCharString::~CCharString() { Log("~%ld ", Data, 0); }
class CDefString { public: long TablePos; bool operator==(const char* text) const; };
bool CDefString::operator==(const char* text) const { if (text[0]) Log("! ", 0, 0); return TablePos == -1; }        // 0x005B3440
class CDefStringTable { public: long Data; CCharString GetString(long at) const; };
CDefStringTable GDefStringTable;
CCharString CDefStringTable::GetString(long at) const { CCharString* s; CCharString r; r.Data = 0; s = &r; s->Data = this == &GDefStringTable ? at : -7; return r; }   // 0x009D49B0
struct Def { void** Vtable; long RefCount; unsigned char Pad[0x50]; float MeshHeightOffset, MeshHeight; };          // CThingBaseDef: +0x58 and +0x5c
struct Physics { void** Vtable; long Pad[2]; C3DVector Position; long Pad2[7]; float Radius; };                      // CTCPhysicsBase: +0xc and +0x34
static Def g_def; static Physics g_physics; static CRightHandedSet g_set; static C3DVector g_dummyPos; static long g_graphic, g_released;
class CThing { public: unsigned char Data[0x80]; }; static CThing g_thing;
class CThingCreatureBase { public: float GetCombatRadius() const; };
float CThingCreatureBase::GetCombatRadius() const { Log((void*)this == (void*)&g_thing ? "C " : "!C ", 0, 0); return 1.0f; }
namespace NGraphicAppearance { class CTCGraphicAppearance { public: bool GetDummyObject(const CCharString& name, long a, unsigned long b, C3DVector& at, CRightHandedSet& set, float scale) const; };
bool CTCGraphicAppearance::GetDummyObject(const CCharString& name, long a, unsigned long b, C3DVector& at, CRightHandedSet& set, float scale) const                                      // 0x004C08C0
{ Log((void*)this == (void*)&g_graphic && a == 0 && b == 0 && scale == 1.0f ? "D%ld " : "!D%ld ", name.Data, 0); at = g_dummyPos; set = g_set; return true; } }
static const CRightHandedSet* __fastcall GetRHSet(void* self) { Log(self == &g_physics ? "S " : "!S ", 0, 0); return &g_set; }
static void __fastcall Release(void* self) { ++g_released; }
static void __fastcall Trap(void*) { Log("trap ", 0, 0); }
static void* g_defVtable[2] = { (void*)Trap, (void*)Release }; static void* g_physicsVtable[80];
namespace NHitLocations { class CPhysicalPrimitiveCylinder { public:
    CDefString BaseName; float Radius, Height;                                                                       // +4, +8 and +0xc, behind the pointer of the virtual functions
    void GetCylinderBaseAndTop(const CThing& thing, C3DVector& base, C3DVector& top) const;
    virtual C3DVector GetClosestPointToPos2D(const CThing& owner, const C3DVector& pos, C3DVector& line_out) const;
}; }
static union { double Align; long Word[8]; } g_raw; typedef NHitLocations::CPhysicalPrimitiveCylinder Cylinder; static Cylinder& g_cyl = *(Cylinder*)&g_raw;
static C3DVector V(float x, float y, float z) { C3DVector v; v.X = x; v.Y = y; v.Z = z; return v; }
static bool Near(const C3DVector& a, float x, float y, float z, float eps) { return fabs(a.X - x) <= eps && fabs(a.Y - y) <= eps && fabs(a.Z - z) <= eps; }
static void Prepare(const C3DVector& at, const C3DVector& up, long name, float radius, float height)
{
    for (int i = 0; i < 80; ++i) g_physicsVtable[i] = (void*)Trap; g_physicsVtable[0x120 / 4] = (void*)GetRHSet;
    memset(&g_thing, 0, sizeof(g_thing)); *(void**)(g_thing.Data + 0x60) = &g_physics; *(void**)(g_thing.Data + 0x64) = &g_graphic; *(void**)(g_thing.Data + 0x70) = &g_def;
    g_physics.Vtable = g_physicsVtable; g_physics.Position = at; g_physics.Radius = 1.0f; g_set.Up = up; g_set.Forward = V(77, 77, 77); g_dummyPos = V(1, 2, 3);
    g_def.Vtable = g_defVtable; g_def.RefCount = 1; g_def.MeshHeightOffset = 0; g_def.MeshHeight = 2; g_released = 0;
    g_cyl.BaseName.TablePos = name; g_cyl.Radius = radius; g_cyl.Height = height; g_log[0] = 0;
}
static C3DVector g_line;
static C3DVector Ask(const C3DVector& pos) { g_log[0] = 0; g_line = V(9, 9, 9); return g_cyl.Cylinder::GetClosestPointToPos2D(g_thing, pos, g_line); }
static double Flat(double x, double y) { return sqrt(x * x + y * y); }
int main()
{
    C3DVector p; int i, k, none = 0;
    // upright: a circle of the radius; the result has the height of the base; the normalising is asked for once
    Prepare(V(0, 0, 0), V(0, 0, 1), -1, 1.0f, 0); p = Ask(V(3, 0, 5)); CHECK(Near(p, 1, 0, 0, 0.007f) && Near(g_line, 1, 0, 0, 0.007f) && strcmp(g_log, "S N ") == 0 && g_def.RefCount == 1);
    p = Ask(V(0, 0, 7)); CHECK(Near(p, 0, 1, 0, 0.007f) && Near(g_line, 0, 1, 0, 0.007f) && strcmp(g_log, "S N ") == 0);      // in the middle every point is as near: the one at half a turn
    // lying along X, 4 long: half axes 2 and 1
    Prepare(V(0, 0, 0), V(2, 0, 0), -1, 1.0f, 0); p = Ask(V(2, 5, 0)); CHECK(Near(p, 2, 1, 0, 0.014f) && Near(g_line, 0, 1, 0, 0.014f)); p = Ask(V(9, 0, 0)); CHECK(Near(p, 4, 0, 0, 0.014f) && Near(g_line, 1, 0, 0, 0.014f));
    // the radius: the primitive's own, else the one of the physics, or for a creature (bit 3 at +0x6c) the combat radius
    static const float radius[4] = { 2.5f, 0.00009f, 0.0f, 0.0f }; static const float want[4] = { 2.5f, 3.0f, 3.0f, 1.0f };
    for (i = 0; i < 4; ++i) {
        Prepare(V(10, 20, 30), V(0, 0, 1), -1, radius[i], 0); g_physics.Radius = 3.0f; g_thing.Data[0x6c] = (unsigned char)(i == 3 ? 0x08 : 0xF7);
        p = Ask(V(10, 90, 0)); CHECK(Near(p, 10, 20 + want[i], 30, 0.02f) && Near(g_line, 0, 1, 0, 0.007f) && (strchr(g_log, 'C') != 0) == (i == 3));
    }
    // positions round lying, sloping and upright cylinders: on the ellipse, and no point of it is nearer
    for (i = 0; i < 600; ++i) {
        double turn = i * 0.61803398875 * 6.283185307, out = i * 0.137; float rad = 0.5f + (i % 7) * 0.4f;
        double fx = (i % 5 ? 1.0 : 0.0) * cos(out) * (1 + i % 3), fy = (i % 5 ? 1.0 : 0.0) * sin(out) * (1 + i % 3);  // the flat part of the axis, for a mesh height of 2 twice that
        Prepare(V((float)(i % 11), (float)(i % 13), (float)(i % 3)), V((float)fx, (float)fy, 0.7f), -1, rad, 0);
        double mag = 2 * Flat(fx, fy), cx = i % 11 + fx, cy = i % 13 + fy, ax = 1, ay = 0, major = rad; if (mag > rad) { ax = fx * 2 / mag; ay = fy * 2 / mag; major = mag / 2; }
        double longer = major > rad ? major : rad, far = longer * 3 + i % 4; C3DVector pos = V((float)(cx + far * cos(turn)), (float)(cy + far * sin(turn)), 50); p = Ask(pos);
        double best = 1e9, dx = p.X - cx, dy = p.Y - cy, u = dx * ax + dy * ay, v = dx * ay - dy * ax;
        for (k = 0; k < 20000; ++k) { double t = k * 6.283185307 / 20000, c = cos(t) * rad, s = sin(t) * major, d = Flat(cx + ax * s + ay * c - pos.X, cy + ay * s - ax * c - pos.Y); if (d < best) best = d; }
        double got = Flat(p.X - pos.X, p.Y - pos.Y), length = Flat(dx, dy);
        if (p.Z == 50) { ++none; CHECK(p.X == pos.X && p.Y == pos.Y && fabs(g_line.X - dx / length) < 0.00001 && fabs(g_line.Y - dy / length) < 0.00001); continue; }
        CHECK(fabs(u * u / (major * major) + v * v / (rad * rad) - 1) < 0.0001 && got > best - 0.0001 && got < best + 0.0005 * longer && p.Z == (float)(i % 3));
        CHECK(fabs(g_line.X - dx / length) < 0.00001 && fabs(g_line.Y - dy / length) < 0.00001 && g_line.Z == 0 && g_def.RefCount == 1);
    }
    CHECK(none == 2);                                      // twice the search does not give two roots; then the position itself comes back
    printf("00816410_TEST PASS\n");
    return 0;
}
