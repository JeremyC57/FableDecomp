// Behaviour test for 0x00729410: CTCCreatureExpression::SetExpression(type, weight) -- expression 0 first ends the one in front, then one animation of the creature definition is forced
// The list empty, with the neutral animation in front and with another one; the definition has an animation or none.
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

extern "C" void __fastcall Function(void* self, void* edx, long type, float weight);
#pragma comment(linker, "/alternatename:@Function@16=?SetExpression@CTCCreatureExpression@@QAEXJM@Z")
static char g_world[4];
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

int main()
{
    for (int kind = 0; kind < 3; ++kind) for (long type = 0; type < 3; ++type) for (g_anim = 0; g_anim < 60; g_anim += 29) for (int count = 0; count < 2; ++count) {
        SetLookup(true, count); SetFront(kind); Function(g_self, 0, type, 0.625f); char want[100]; sprintf(want, "random%ld %s%s", type, g_anim ? "force0.6250000 " : "", count ? "" : "def-gone "); EXPECT(want); LOOKED(1, count);
        CHECK(At<float>(g_node, 0xC) == (type == 0 && kind == 1 ? 1.0f : 0.25f) && At<char>(g_node, 0x18) == !(type == 0 && kind == 2) && At<long>(g_node, 8) == (kind == 1 ? 0 : 7));
    }
    printf(g_fails ? "00729410_TEST FAIL\n" : "00729410_TEST PASS\n");
    return g_fails ? 1 : 0;
}
