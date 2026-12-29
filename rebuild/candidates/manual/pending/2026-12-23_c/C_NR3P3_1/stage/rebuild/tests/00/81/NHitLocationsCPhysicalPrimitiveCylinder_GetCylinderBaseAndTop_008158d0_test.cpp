// Behaviour test for 0x008158D0 NHitLocations::CPhysicalPrimitiveCylinder::GetCylinderBaseAndTop(const CThing&, C3DVector&, C3DVector&) const, linked with the
// object that holds the row (the file of 0x00816410). Without a dummy object the axis goes up from the position by the two numbers of the thing's definition; with
// one it starts at the dummy object, and its length is the primitive's height, or the definition's where that is below 0.0001. The definition's count is kept.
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
int main()
{
    C3DVector base, top;
    Prepare(V(10, 20, 30), V(0.5f, 1, -2), -1, 0.3f, 7.0f); g_def.MeshHeightOffset = 0.5f; g_cyl.GetCylinderBaseAndTop(g_thing, base, top);
    CHECK(Near(base, 10.25f, 20.5f, 29, 0) && Near(top, 11.25f, 22.5f, 25, 0) && strcmp(g_log, "S ") == 0 && g_def.RefCount == 1 && g_released == 0);
    Prepare(V(10, 20, 30), V(0.5f, 1, -2), 42, 0.3f, 4.0f); g_def.MeshHeightOffset = 0.5f; g_cyl.GetCylinderBaseAndTop(g_thing, base, top);
    CHECK(Near(base, 1, 2, 3, 0) && Near(top, 3, 6, -5, 0) && strcmp(strstr(g_log, "D"), "D42 ~42 ") == 0 && !strchr(g_log, '!') && g_def.RefCount == 1 && g_released == 0);
    static const float heights[4] = { 0.0f, 0.00009f, 0.00011f, -3.0f };
    for (int i = 0; i < 4; ++i) {                         // a height below 0.0001 is none
        Prepare(V(10, 20, 30), V(0, 0, 1), 42, 0.3f, heights[i]); g_cyl.GetCylinderBaseAndTop(g_thing, base, top); float h = i == 2 ? heights[i] : 2.0f;
        CHECK(Near(base, 1, 2, 3, 0) && Near(top, 1, 2, 3 + h, 0.000001f) && g_def.RefCount == 1 && g_released == 0);
    }
    Prepare(V(10, 20, 30), V(0, 0, 1), -1, 0.3f, 0); g_def.RefCount = 0; g_cyl.GetCylinderBaseAndTop(g_thing, base, top); CHECK(g_released == 1);        // the last reference goes by the virtual function
    printf("008158d0_TEST PASS\n");
    return 0;
}
