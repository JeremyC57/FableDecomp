// Links the row's object: NCreatureMode::CModeScorpionKingTailPlunge::FrameUpdate. The count (+0x68) runs down. At the decision time (+0x74) the place of the plunge (+0x89) is chosen: the target (+0xA1), at least
// 6 away, or 8 ahead; between it and the time of the spike (+0x70) the dust (+0xB1) moves there; then the spike, at the end the recovery.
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
#pragma comment(linker, "/alternatename:@Row@4=?FrameUpdate@CModeScorpionKingTailPlunge@NCreatureMode@@UAEXXZ")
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
static char g_complex[4], g_animate[0x60];
extern "C" void* __fastcall Animation(void* self) { CHECK(self == g_complex); return g_animate; }
#pragma comment(linker, "/alternatename:?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ=@Animation@4")
static void Finished(int how) { At<long>(g_animate, 4) = 11; At<long>(g_animate, 8) = how == 1 ? 11 : 12; At<char>(g_animate, 0x51) = how == 2 ? 2 : ~2; }  // 1: at its end, 2: its flag, 0: not
extern "C" { unsigned long RootTable[128]; }
#pragma comment(linker, "/alternatename:?GFastOneOverSqrtTable@@3PAKA=_RootTable")
static void MakeRoots()                                              // the first guess of 1 / sqrt(x) by the lowest bit of the exponent and six bits of x
{
    int i; for (i = 0; i < 128; ++i) { union { float f; unsigned long u; } x, y; x.u = (i & 64 ? 127ul : 128ul) << 23 | (unsigned long)(i & 63) << 17 | 1ul << 16; y.f = (float)(1 / std::sqrt(x.f)); RootTable[i] = (y.u & 0x7FFFFF) >> 15; }
}
extern "C" void __fastcall Recover(void* self) { CHECK(self == g_self); Log("recover"); }
#pragma comment(linker, "/alternatename:?Recover@CModeScorpionKingTailPlunge@NCreatureMode@@AAEXXZ=@Recover@4")
extern "C" void __fastcall Spike(void* self) { CHECK(self == g_self); Log("spike"); }
#pragma comment(linker, "/alternatename:?Spike@CModeScorpionKingTailPlunge@NCreatureMode@@AAEXXZ=@Spike@4")
static char g_dust[0x100];
extern "C" void __fastcall Kill(void* self, int, bool now) { CHECK(self == g_dust && now); Log("kill"); }
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@Kill@12")
static void Set(long count)                                           // the count, the spike at 4, the decision at 9
{
    Clear(); std::memset(g_dust, 0, sizeof g_dust); Physics(g_thing); Component(g_thing, 0x5A, g_complex); Finished(0); At<void*>(g_self, 4) = g_thing; At<void*>(g_self, 0xA1 + 4) = g_other; At<void*>(g_self, 0xB1 + 4) = g_dust;
    At<char>(g_other, 0x91) = At<char>(g_dust, 0x91) = ~1; Place(g_thing, 10, 20, 30); Place(g_other, 20, 20, 30); Place(g_dust, 1, 2, 3); At<void*>(g_dust, 0x60) = g_physics; At<long>(g_self, 0x68) = count; At<long>(g_self, 0x6C) = 7; At<long>(g_self, 0x70) = 4; At<long>(g_self, 0x74) = 9;
    At<float>(g_self, 0x89) = 60; At<float>(g_self, 0x8D) = 70; At<float>(g_self, 0x91) = 80; At<float>(g_self, 0x95) = 50; At<float>(g_self, 0x99) = 50; At<float>(g_self, 0x9D) = 50;
}
#define PLACE(x, y, z) CHECK(Near(&At<float>(g_self, 0x89), x, y, z))
int main()
{
    int how; MakeRoots();
    Set(12); Row(g_self); EXPECT("frame "); CHECK(At<long>(g_self, 0x68) == 11 && At<long>(g_self, 0x6C) == 7); PLACE(60, 70, 80);
    Set(10); Row(g_self); EXPECT("frame "); CHECK(At<long>(g_self, 0x68) == 9 && At<long>(g_self, 0x6C) == 0); PLACE(20, 20, 30);
    Set(10); Place(g_other, 13, 24, 30); Row(g_self); EXPECT("frame "); PLACE(13.6f, 24.8f, 30);                                 // 5 away
    Set(10); Place(g_other, 12, 19, 32); Row(g_self); EXPECT("frame "); PLACE(14, 18, 34);
    Set(10); Place(g_other, 14, 24.4f, 30); Row(g_self); EXPECT("frame "); CHECK(At<float>(g_self, 0x89) < 14.05f && At<float>(g_self, 0x89) > 14.01f);        // 5.95
    Set(10); Place(g_other, 14, 24.6f, 90); Row(g_self); EXPECT("frame "); PLACE(14, 24.6f, 90);                                 // 6.1, height left out
    Set(10); At<char>(g_other, 0x91) = 1; Row(g_self); EXPECT("frame "); PLACE(14, 12, 46); Set(10); At<void*>(g_self, 0xA5) = 0; Row(g_self); EXPECT("frame "); PLACE(14, 12, 46); CHECK(At<long>(g_self, 0x6C) == 0);
    for (how = 6; how < 10; ++how) { Set(how); Row(g_self); EXPECT("frame position "); CHECK(Near(g_moved, 3, 6, 9)); PLACE(60, 70, 80); CHECK(At<long>(g_self, 0x6C) == 7); }
    Set(8); At<char>(g_dust, 0x91) = 1; Row(g_self); EXPECT("frame "); Set(8); At<void*>(g_self, 0xB5) = 0; Row(g_self); EXPECT("frame ");
    Set(5); Row(g_self); EXPECT("frame spike kill "); Set(5); At<char>(g_dust, 0x91) = 1; Row(g_self); EXPECT("frame spike "); Set(5); At<void*>(g_self, 0xB5) = 0; Row(g_self); EXPECT("frame spike ");
    Set(4); Finished(1); Row(g_self); EXPECT("frame "); CHECK(At<long>(g_self, 0x68) == 3);
    Set(2); Finished(1); Row(g_self); EXPECT("frame ");
    for (how = 0; how < 3; ++how) { Set(1); Finished(how); Row(g_self); if (how) EXPECT("frame recover "); else EXPECT("frame "); CHECK(At<long>(g_self, 0x68) == 0); Row(g_self); if (how) EXPECT("frame recover "); else EXPECT("frame "); CHECK(At<long>(g_self, 0x68) == 0); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("008e0d20_TEST PASS\n");
    return 0;
}
