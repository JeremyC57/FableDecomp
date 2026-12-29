// Links the row's object: NCreatureMode::CModeDragonLanded::FrameUpdate. The dragon looks at its target (+0x74) if it turns its head (+0x7C), but not at one that stands near by in the direction (0, -1, 0);
// else it looks ahead, 50 times its facing vector.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_log[8192];                                             // what the row called, in order
static void Log(const char* format, ...) { va_list v; va_start(v, format); std::vsprintf(g_log + std::strlen(g_log), format, v); va_end(v); std::strcat(g_log, " "); }
#define EXPECT(text) do { if (std::strcmp(g_log, text)) { if (++g_bad < 20) std::printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, text); } g_log[0] = 0; } while (0)
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?FrameUpdate@CModeDragonLanded@NCreatureMode@@UAEXXZ")
#include <cmath>
static char g_self[0x140], g_thing[0x110], g_other[0x110]; static long g_map[5][2]; static void* g_table[160];
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
static void Component(char* thing, long type, const void* component)  // the thing has this component and those beside it in the list, or not (0): then the bits of all others are set
{
    int i; for (i = 0; i < 9; ++i) At<unsigned long>(thing, 0x20 + 4 * i) = component ? 0 : 0xFFFFFFFF; At<unsigned long>(thing, 0x20 + type / 32 * 4) ^= 1ul << type % 32;
    for (i = 0; i < 5; ++i) { g_map[i][0] = type - 2 + i; g_map[i][1] = (long)(g_table + i); } g_map[2][1] = (long)component; At<void*>(thing, 0x44) = g_map; At<void*>(thing, 0x48) = g_map + 4; At<void*>(thing, 0x4C) = g_map + 5;
}
static void Clear() { int i; std::memset(g_self, 0, sizeof g_self); std::memset(g_thing, 0, sizeof g_thing); std::memset(g_other, 0, sizeof g_other); for (i = 0; i < 160; ++i) g_table[i] = (void*)Wrong; At<void*>(g_self, 0) = g_table; }
extern "C" void __fastcall Frame(void* self) { CHECK(self == g_self); Log("frame"); }
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeBase@CTCCreatureModeManager@@UAEXXZ=@Frame@4")
extern "C" void* __fastcall Item(const void* self) { return At<void*>(self, 4); }       // the object that an intelligent pointer holds
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
extern "C" const float* __fastcall Pos(const void* self) { return &At<float>(self, 0xE0); }       // the places of the things of this test stand at +0xE0
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Pos@4")
static void Place(char* thing, float x, float y, float z) { At<float>(thing, 0xE0) = x; At<float>(thing, 0xE4) = y; At<float>(thing, 0xE8) = z; }
static bool Near(const float* p, float x, float y, float z) { double a = p[0] - x, b = p[1] - y, c = p[2] - z; bool near_by = a * a + b * b + c * c < 1e-6; if (!near_by) std::printf("(%g %g %g)\n", p[0], p[1], p[2]); return near_by; }
static char g_physics[8]; static float g_facing[3] = { 0.5f, -1.0f, 2.0f }, g_moved[3];
static float* __fastcall Facing(const void* self, int, float* result) { CHECK(self == g_physics); std::memcpy(result, g_facing, 12); return result; }
static void __fastcall SetPosition(void* self, int, const float* pos) { CHECK(self == g_physics); std::memcpy(g_moved, pos, 12); Log("position"); }
static void Physics(char* thing) { At<void*>(thing, 0x60) = g_physics; At<void*>(g_physics, 0) = g_table; g_table[0x118 / 4] = (void*)Facing; g_table[0x78 / 4] = (void*)SetPosition; }
static char g_look[4]; static float g_lookAt[3];
extern "C" void __fastcall LookAt(void* self, int, const float* pos, long how) { CHECK(self == g_look && how == 10); std::memcpy(g_lookAt, pos, 12); Log("look"); }
#pragma comment(linker, "/alternatename:?LookAtPos@CTCLook@@QAEXABVC3DVector@@J@Z=@LookAt@16")
extern "C" { unsigned long RootTable[128]; }
#pragma comment(linker, "/alternatename:?GFastOneOverSqrtTable@@3PAKA=_RootTable")
static void MakeRoots()                                              // the first guess of 1 / sqrt(x) by the lowest bit of the exponent and six bits of x
{
    int i; for (i = 0; i < 128; ++i) { union { float f; unsigned long u; } x, y; x.u = (i & 64 ? 127ul : 128ul) << 23 | (unsigned long)(i & 63) << 17 | 1ul << 16; y.f = (float)(1 / std::sqrt(x.f)); RootTable[i] = (y.u & 0x7FFFFF) >> 15; }
}
static void Set() { Clear(); Physics(g_thing); Component(g_thing, 0x43, g_look); At<void*>(g_self, 4) = g_thing; At<void*>(g_self, 0x78) = g_other; At<char>(g_self, 0x7C) = 1; At<char>(g_other, 0x91) = ~1; Place(g_thing, 10, 20, 30); Place(g_other, 20, 20, 30); }
#define LOOKS(x, y, z) Row(g_self); EXPECT("frame look "); CHECK(Near(g_lookAt, x, y, z))
int main()
{
    MakeRoots(); Set(); LOOKS(20, 20, 30);
    At<char>(g_self, 0x7C) = 0; LOOKS(35, -30, 130);
    Set(); Place(g_other, 10, 8, 30); LOOKS(35, -30, 130);           // 12 behind it
    Place(g_other, 10, 7.4f, 30); LOOKS(10, 7.4f, 30);               // 12.6
    Place(g_other, 13, 10, 30); LOOKS(13, 10, 30); Place(g_other, 12.8f, 10, 30); LOOKS(35, -30, 130);       // 0.958 and 0.963 of the direction
    Place(g_other, 10, 10, 33); LOOKS(10, 10, 33); Place(g_other, 10, 10, 27.2f); LOOKS(35, -30, 130); Place(g_other, 10, 30, 30); LOOKS(10, 30, 30);
    Set(); At<char>(g_other, 0x91) = 1; Row(g_self); EXPECT("frame "); Set(); At<void*>(g_self, 0x78) = 0; Row(g_self); EXPECT("frame ");
    Set(); Component(g_thing, 0x43, 0); Row(g_self); EXPECT("frame ");
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("008db240_TEST PASS\n");
    return 0;
}
