// Behaviour test for 0x007294A0: CTCCreatureExpression::FrameUpdate() -- every 16th frame: 7 when seen from the front, else 8 or 9 by the morality of a hero, else 1
// Frames and ids around the 16, the angle and the morality around their limits, a thing without a place and one without hero stats.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n)
{
    static Part copies[64][24]; static int calls; static unsigned long turn; int i, k = 0, left; turn = turn * 1103515245u + 12345u; left = !n || (turn >> 24) % 2 ? -1 : (int)((turn >> 16 & 0xFF) % n); ++calls; memset(thing + 0x20, 0, 36);
    if (left >= 0) {                                    // one component has its bit, but no entry in the map: Fable.exe reads the entry behind the last one then
        Part* copy = copies[calls % 64]; for (i = 0; i < n; ++i) if (i != left) copy[k++] = parts[i]; copy[k].Type = 0x7FFFFFFF; copy[k].Object = parts[left].Object; for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); parts = copy; n = k;
    }
    for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n;
}

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?FrameUpdate@CTCCreatureExpression@@UAEXXZ")
static char g_world[0x20];
static char g_self[0x20], g_thing[0x80], g_expressions[4]; static void* g_node[8]; static void* g_list[8]; static unsigned long g_seed = 5; static long g_anim;
extern "C" void* __fastcall GetWorld(const void* self) { CHECK(self == g_self); return g_world; }
extern "C" unsigned long* __fastcall GetSeed(const void* world) { CHECK(world == g_world); return &g_seed; }
extern "C" long __fastcall GetRandom(const void* set, void*, long type, unsigned long* seed) { CHECK(set == g_expressions && seed == &g_seed); char b[20]; sprintf(b, "random%ld", type); Log(b); return g_anim; }
extern "C" void __fastcall Force(void* self, void*, long anim, float weight) { CHECK(self == g_self && anim == g_anim); char b[30]; sprintf(b, "force%.7f", weight); Log(b); }
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:?GetRandomExpression@CExpressionSet@@QBEJW4EExpressionType@@AAK@Z=@GetRandom@16")
#pragma comment(linker, "/alternatename:?ForcePrimaryExpression@CTCCreatureExpression@@QAEXJM@Z=@Force@16")
static void SetFront(int kind) { memset(g_node, 0, sizeof g_node); g_node[0] = g_list; g_node[1] = g_list; At<long>(g_node, 8) = kind == 1 ? 0 : 7; At<float>(g_node, 0xC) = 0.25f; At<char>(g_node, 0x18) = 1; g_list[0] = kind ? (void*)g_node : (void*)g_list; At<void*>(g_self, 0xC) = g_list; At<void*>(g_self, 4) = g_thing; At<void*>(g_thing, 0x70) = g_base[0]; At<void*>(g_def[0], 0x38) = g_expressions; }

static long g_frame; static float g_view[3] = { 0.48f, 0.6f, 0.64f }, g_facing[3], g_morality; static void* g_camera[1]; static void* g_place[1]; static char g_stats[4], g_other[4];
extern "C" long __fastcall GetFrame() { return g_frame; }
static float* __fastcall GetDirection(void* camera) { CHECK(camera == g_camera); return g_view; }
static float* __fastcall GetFacing(void* place, void*, float* result) { CHECK(place == g_place); memcpy(result, g_facing, sizeof g_facing); return result; }
extern "C" float __fastcall GetMorality(void* stats) { CHECK(stats == g_stats); return g_morality; }
extern "C" void __fastcall SetExpression(void* self, void*, long type, float weight) { CHECK(self == g_self); char b[40]; sprintf(b, "set%ld/%.7f", type, weight); Log(b); }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?GetMoralityPercentage@CTCHeroStats@@QBEMXZ=@GetMorality@4")
#pragma comment(linker, "/alternatename:?SetExpression@CTCCreatureExpression@@QAEXJM@Z=@SetExpression@16")
int main()
{
    static const float dots[] = { 0.0f, 0.75f, 0.79f, 0.81f, 1.0f, -1.0f }, moralities[] = { 0.0f, 0.2f, 0.44f, 0.46f, 0.5f, 0.54f, 0.56f, 0.9f, 1.0f }; static const __int64 ids[] = { 0, 1, 15, 16, 0x7FFFFFFF0I64, -1 };
    void* cameraTable[6]; void* placeTable[72]; int i; for (i = 0; i < 6; ++i) cameraTable[i] = (void*)Wrong; for (i = 0; i < 72; ++i) placeTable[i] = (void*)Wrong; cameraTable[4] = (void*)GetDirection; placeTable[70] = (void*)GetFacing; g_camera[0] = cameraTable; g_place[0] = placeTable; At<void*>(g_world, 0x18) = g_camera; g_anim = 58;
    for (int a = 0; a < 6; ++a) for (g_frame = 0; g_frame < 18; ++g_frame) for (int d = -1; d < 6; ++d) for (int m = -1; m < 9; ++m) for (int count = 0; count < 2; ++count) {
        SetLookup(true, count); SetFront(2); At<__int64>(g_thing, 0x18) = ids[a]; At<void*>(g_thing, 0x60) = d < 0 ? 0 : g_place; if (d >= 0) for (i = 0; i < 3; ++i) g_facing[i] = g_view[i] * dots[d]; if (d >= 0 && a & 1) { g_facing[0] += 0.6f; g_facing[1] -= 0.48f; }     // still the same angle to the view
        if (m >= 0) g_morality = moralities[m];
        Part p[3]; i = 0; p[i].Type = 3; p[i++].Object = g_other; if (m >= 0) { p[i].Type = 4; p[i++].Object = g_stats; } p[i].Type = 5; p[i++].Object = g_other; SetParts(g_thing, p, i);
        char want[100]; want[0] = 0; bool looks = false;
        if (((ids[a] + g_frame) & 15) == 0) {
            if (d >= 0 && dots[d] > 0.8f) strcpy(want, "set7/1.0000000 "); else if (m >= 0) { if (g_morality < 0.45f) sprintf(want, "set8/%.7f ", (float)(1.0f - g_morality * 2.2222223f)); else if (g_morality > 0.55f) sprintf(want, "set9/%.7f ", (float)((g_morality - 0.55f) * 2.2222223f)); else strcpy(want, "set1/1.0000000 "); }
            else { looks = true; strcpy(want, count ? "random1 force1.0000000 " : "random1 force1.0000000 def-gone "); }
        }
        Function(g_self); EXPECT(want); LOOKED(looks ? 1 : 0, count);
    }
    g_anim = 0; SetLookup(true, 1); g_frame = 0; At<__int64>(g_thing, 0x18) = 0; At<void*>(g_thing, 0x60) = 0; SetFront(0); Part none[1]; SetParts(g_thing, none, 0); Function(g_self); EXPECT("random1 "); LOOKED(1, 1);
    printf(g_fails ? "007294a0_TEST FAIL\n" : "007294a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
