// Behaviour test for 0x006637D0: CreateWeaponHitTargetEffect -- the lateral-slash effect of a weapon at the point of a hit, turned to the blow
// The function stands in an unnamed namespace; the test calls it through the function of the same file that keeps it alive. Checked: which of the four effects, the emitter, its place, and the axes: up is that of the weapon, forward the direction without its part along up.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(const void* weapon, const float* position, const float* direction, bool flourish, bool knockdown, bool counter);
#pragma comment(linker, "/alternatename:@Function@24=?CreateWeaponHitTargetEffect_Use@@YIXPBVCThing@@ABVC3DVector@@1_N22@Z")
struct Def { void** Table; long References; }; static Def g_effects; static unsigned char g_weapon[0x100], g_thing[0x100], g_emitter; static void* g_baseTable[15]; static long g_base[8]; static void* g_physicsTable[73]; static void** g_physics = g_physicsTable;
static const char* g_want; static bool g_hasDef, g_found, g_made; static long g_info[2] = { 77, 5 }; static int g_texts; static float g_place[3] = { 4, 8, 16 }, g_set[6], g_result[6], g_at[3]; static int g_normalised, g_dropped;
static void __fastcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall Drop(Def* d) { CHECK(d == &g_effects && !d->References); ++g_dropped; }
extern "C" void* __fastcall MakeText(const char** self, void*, const char* text, long length) { CHECK(length == -1); *self = text; ++g_texts; return self; }
extern "C" void __fastcall DropText(const char** self) { CHECK(*self != 0); --g_texts; }
static long* __fastcall FindInfo(void* self, void*, const char** name) { CHECK(self == g_base && !strcmp(*name, "CSpecialEffectsDef")); Log("info"); return g_hasDef ? g_info : 0; }
extern "C" Def** __fastcall Look(void* manager, void*, Def** out, long index) { CHECK(manager == (void*)0x1234 && index == 77); ++g_effects.References; *out = &g_effects; return out; }
extern "C" bool __fastcall Effect(const Def* self, void*, const char** name, long* effect) { CHECK(self == &g_effects && !strcmp(*name, g_want) && *effect == -1); Log("effect"); if (g_found) *effect = 9; return g_found; }
extern "C" const float* __fastcall GetPos(const void* self) { CHECK(self == g_weapon); return g_place; }
extern "C" void* __fastcall Create(long effect, const float* position, bool stopped) { CHECK(effect == 9 && position == g_place && !stopped); Log("create"); return g_made ? g_thing : 0; }
extern "C" void __fastcall SetPlace(void* self, void*, const float* position) { CHECK(self == (g_thing[0x29] & 8 ? &g_emitter : 0)); memcpy(g_at, position, 12); Log("place"); }
extern "C" void __fastcall SetAxes(void* self, void*, const float* axes) { CHECK(self == (g_thing[0x29] & 8 ? &g_emitter : 0)); memcpy(g_result, axes, 24); Log("axes"); }
extern "C" float* __fastcall Normalise(float* v) { double n = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); for (int i = 0; i < 3; ++i) v[i] = (float)(v[i] / n); ++g_normalised; return v; }
static const float* __fastcall GetSet(const void* self) { CHECK(self == &g_physics); return g_set; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@Look@16")
#pragma comment(linker, "/alternatename:?GetEffectFromString@CSpecialEffectsDef@@QBE_NABVCCharString@@AAJ@Z=@Effect@16")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z=@Create@12")
#pragma comment(linker, "/alternatename:?SetEmitterPosition@CTCDParticleEmitter@@QAEXABVC3DVector@@@Z=@SetPlace@12")
#pragma comment(linker, "/alternatename:?SetEmitterOrientation@CTCDParticleEmitter@@QAEXABVCRightHandedSet@@@Z=@SetAxes@12")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Normalise@4")
static bool Near(double a, double b) { return fabs(a - b) < 1e-5; }
int main()
{
    static void* defTable[2] = { (void*)Wrong, (void*)Drop }; int i; g_effects.Table = defTable; for (i = 0; i < 14; ++i) g_baseTable[i] = (void*)Wrong; g_baseTable[14] = (void*)FindInfo; g_base[0] = (long)g_baseTable; g_base[7] = 0x1234;
    for (i = 0; i < 72; ++i) g_physicsTable[i] = (void*)Wrong; g_physicsTable[72] = (void*)GetSet; At<void*>(g_weapon, 0x60) = &g_physics; At<void*>(g_weapon, 0x70) = g_base; At<void*>(g_thing, 0x5C) = &g_emitter; g_thing[0x29] = 8;
    static const float ups[3][3] = { { 0, 0, 1 }, { 0, 3, 4 }, { 1, 2, -2 } }, ways[3][3] = { { 1, 0, 1 }, { -2, 5, 0.5f }, { 0.25f, 0.5f, 7 } }, at[3] = { 2, 2, 3 }; for (i = 0; i < 3; ++i) g_set[3 + i] = 99;
    static const char* names[8] = { "LATERAL_SLASH_NORMAL", "LATERAL_SLASH_COUNTER_BLOCK", "LATERAL_SLASH_KNOCKOUT", "LATERAL_SLASH_KNOCKOUT", "LATERAL_SLASH_FLOURISH", "LATERAL_SLASH_FLOURISH", "LATERAL_SLASH_FLOURISH", "LATERAL_SLASH_FLOURISH" };
    g_hasDef = g_found = g_made = true;
    for (int held = 0; held < 2; ++held) for (int mode = 0; mode < 8; ++mode) for (int u = 0; u < 3; ++u) for (int w = 0; w < 3; ++w) {
        g_effects.References = held; g_dropped = 0; g_normalised = 0; g_want = names[mode]; memcpy(g_set, ups[u], 12); Function(g_weapon, at, ways[w], (mode & 4) != 0, (mode & 2) != 0, (mode & 1) != 0); EXPECT("info effect create place axes ");
        double up[3], f[3], n = sqrt(ups[u][0] * ups[u][0] + ups[u][1] * ups[u][1] + ups[u][2] * ups[u][2]), dot = 0; for (i = 0; i < 3; ++i) { up[i] = ups[u][i] / n; dot += up[i] * ways[w][i]; } for (n = 0, i = 0; i < 3; ++i) { f[i] = ways[w][i] - up[i] * dot; n += f[i] * f[i]; } n = sqrt(n);
        for (i = 0; i < 3; ++i) CHECK(Near(g_result[i], up[i]) && Near(g_result[3 + i], f[i] / n) && g_at[i] == at[i] && g_set[i] == ups[u][i]); CHECK(g_normalised == 2 && !g_texts && g_effects.References == held && g_dropped == !held);
    }
    g_effects.References = 1; g_want = names[0]; g_dropped = 0;
    g_thing[0x29] = (unsigned char)~8; Function(g_weapon, at, ways[0], false, false, false); EXPECT("info effect create place axes "); g_thing[0x29] = 8;                    // without the emitter flag the pointer stays null
    g_made = false; Function(g_weapon, at, ways[0], false, false, false); EXPECT("info effect create "); g_found = false; Function(g_weapon, at, ways[0], false, false, false); EXPECT("info effect "); g_hasDef = false; Function(g_weapon, at, ways[0], false, false, false); EXPECT("info ");
    CHECK(!g_texts && g_effects.References == 1 && !g_dropped); g_weapon[0x91] = 1; Function(g_weapon, at, ways[0], false, false, false); EXPECT(""); g_weapon[0x91] = 0xFE; Function(g_weapon, at, ways[0], false, false, false); EXPECT("info "); Function(0, at, ways[0], false, false, false); EXPECT(""); CHECK(!g_texts);
    printf(g_fails ? "006637d0_TEST FAIL\n" : "006637d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
