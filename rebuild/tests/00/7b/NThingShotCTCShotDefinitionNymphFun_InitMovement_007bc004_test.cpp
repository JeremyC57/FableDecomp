// Behaviour test for 0x007BC004: NThingShot::CTCShotDefinitionNymphFun::InitMovement()
// linked with the row's own object: aim, scatter, orientation, acceleration and gravity of the shot, against the same sums written out here.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
struct V3 { float X, Y, Z; };
struct SPhysics { void** VTable; char Pad[8]; V3 Position; }; struct SThing { char Head[0x60]; SPhysics* Physics; }; struct SDef { char Head[0x3C]; float Speed; };
struct SShot { void* VTable; SThing* Parent; char Pad1[0x18]; char Target[0x18]; SDef* Def; char Pad2[4]; float Accuracy; };                     // target +0x20, def +0x38, accuracy +0x40
static SShot g_shot; static SThing g_parent; static SPhysics g_physics; static SDef g_def; static void* g_table[50]; static bool g_alive; static char g_thing, g_map, g_world; static unsigned long g_seed; static V3 g_pos, g_scatter, g_up, g_line; static float g_height; static long g_accuracy; static int g_normalised;
extern "C" { long g_fps; }
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
static bool Near(float a, float b) { return fabs(a - b) <= 1e-5 * (1 + fabs(b)); }
static bool Is(const V3& v, float x, float y, float z) { return Near(v.X, x) && Near(v.Y, y) && Near(v.Z, z); }
static void Unit(V3& v) { float l = (float)sqrt(v.X * v.X + v.Y * v.Y + v.Z * v.Z); v.X /= l; v.Y /= l; v.Z /= l; }
extern "C" void* __fastcall GetItem(void* self) { CHECK(self == g_shot.Target); return &g_thing; }
class CThing; template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);
template <> bool __fastcall IS_THING_ALIVE<const CThing*>(const CThing* const& thing) { CHECK((const void*)thing == &g_thing); Log("alive?"); return g_alive; }
extern "C" const V3* __fastcall GetPos(void* self) { CHECK(self == &g_thing); return &g_pos; }
extern "C" void* __fastcall GetMap(void* self) { CHECK(self == &g_shot); return &g_map; }
extern "C" float __fastcall HeightBelow(void* self, int, const V3* p) { CHECK(self == &g_map && Is(*p, g_pos.X, g_pos.Y, g_pos.Z + 0.5f)); Log("height"); return g_height; }
extern "C" void* __fastcall GetWorld(void* self) { CHECK(self == &g_shot); return &g_world; }
extern "C" unsigned long* __fastcall GetSeed(void* self) { CHECK(self == &g_world); return &g_seed; }
extern "C" V3* __fastcall Randomise(V3* result, const V3* direction, long accuracy, unsigned long* seed) { CHECK(Is(*direction, g_pos.X - g_physics.Position.X, g_pos.Y - g_physics.Position.Y, g_height - g_physics.Position.Z) && accuracy == g_accuracy && seed == &g_seed); Log("scatter"); *result = g_scatter; return result; }
extern "C" V3* __fastcall Normalise(V3* self)
{
    if (g_normalised++ == 0) { CHECK(Is(*self, g_scatter.X, g_scatter.Y, g_scatter.Z)); Unit(*self); g_line = *self; }                             // the line to the target first
    else { CHECK(Is(*self, -g_line.X * g_line.Z, -g_line.Y * g_line.Z, g_line.X * g_line.X + g_line.Y * g_line.Y)); Unit(*self); g_up = *self; }  // then up = (line x Z) x line
    return self;
}
extern "C" void __fastcall Accelerate(void* self, int, const V3* a) { float s = g_def.Speed / g_fps; CHECK(self == &g_physics && Is(*a, g_line.X * s, g_line.Y * s, g_line.Z * s)); Log("accelerate"); }
extern "C" void __fastcall Unexpected() { printf("unexpected virtual call\n"); exit(1); }
extern "C" void __fastcall ResetSet(void* self, int, const V3* set) { CHECK(self == &g_physics && Is(set[0], g_up.X, g_up.Y, g_up.Z) && Is(set[1], g_line.X, g_line.Y, g_line.Z)); Log("set"); }
extern "C" void __fastcall EnableGravity(void* self, int, unsigned long on) { CHECK(self == &g_physics && (unsigned char)on == 0); Log("gravity"); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?GetWorldMap@CTCBase@@IAEAAVCWorldMap@@XZ=@GetMap@4")
#pragma comment(linker, "/alternatename:?GetHeightZBelowPos@CWorldMap@@QBEMABVC3DVector@@@Z=@HeightBelow@12")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:?RandomiseShotDirection@NThingShot@@YI?AVC3DVector@@ABV2@JPAK@Z=@Randomise@16")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Normalise@4")
#pragma comment(linker, "/alternatename:?ApplyAcceleration@CTCPhysicsBase@@QAEXABVC3DVector@@@Z=@Accelerate@12")
extern "C" void __fastcall Function(SShot* self);
#pragma comment(linker, "/alternatename:@Function@4=?InitMovement@CTCShotDefinitionNymphFun@NThingShot@@UAEXXZ")
static void Run(const char* log) { g_normalised = 0; Function(&g_shot); EXPECT(log); CHECK(g_normalised == (g_alive ? 2 : 0)); }
int main()
{
    for (int i = 0; i < 50; ++i) g_table[i] = (void*)Unexpected; g_table[32] = (void*)ResetSet; g_table[38] = (void*)EnableGravity;
    g_shot.Parent = &g_parent; g_parent.Physics = &g_physics; g_physics.VTable = g_table; g_shot.Def = &g_def;
    static const float d[3][12] = { { 10, 20, 30, 27, 1, 2, 3, 3, 4, 12, 90, 80.75f }, { -5, 7, 100, 0, 6, -2, 50, -1, 2, -2, 12.5f, 100 }, { 0.25f, 0, -8, -9, 3, 3, 3, 5, 0, 0, 300, 0.99f } };
    for (int k = 0; k < 3; ++k) {
        const float* f = d[k]; g_pos.X = f[0]; g_pos.Y = f[1]; g_pos.Z = f[2]; g_height = f[3]; g_physics.Position.X = f[4]; g_physics.Position.Y = f[5]; g_physics.Position.Z = f[6];
        g_scatter.X = f[7]; g_scatter.Y = f[8]; g_scatter.Z = f[9]; g_def.Speed = f[10]; g_shot.Accuracy = f[11]; g_accuracy = (long)f[11]; g_fps = 30 - 7 * k;
        g_alive = true; Run("alive? height scatter set accelerate gravity "); g_alive = false; Run("alive? ");
    }
    printf(g_fails ? "007bc004_TEST FAIL\n" : "007bc004_TEST PASS\n");
    return g_fails ? 1 : 0;
}
