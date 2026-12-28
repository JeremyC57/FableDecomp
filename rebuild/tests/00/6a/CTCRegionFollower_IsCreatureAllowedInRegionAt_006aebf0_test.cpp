// Behaviour test for 0x006AEBF0: CTCRegionFollower::IsCreatureAllowedInRegionAt(creature, position) -- false only for a creature that protected towns do not admit, in a protected town
// All cases: no definition, no creature definition, admitted or not, the region with and without a definition, protected or not.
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

extern "C" bool __fastcall Function(const void* self, void* edx, const void* creature, const void* position);
#pragma comment(linker, "/alternatename:@Function@16=?IsCreatureAllowedInRegionAt@CTCRegionFollower@@QBE_NABVCThingAICreature@@ABVC3DVector@@@Z")
static char g_self[0x10], g_creature[0x80], g_position[12], g_region[0x40], g_regionDef[0x80]; static void* g_map[2];
extern "C" void* __fastcall PeekMap(const void* self) { CHECK(self == g_self); return g_map; }
static long __fastcall GetMapAt(void* map, void*, const void* position) { CHECK(map == g_map && position == g_position); Log("map"); return 12; }
extern "C" long __fastcall GetRegionNumber(void* map, void*, long number) { CHECK(map == g_map && number == 12); Log("number"); return 34; }
extern "C" void* __fastcall GetRegion(void* map, void*, long number) { CHECK(map == g_map && number == 34); Log("region"); return g_region; }
#pragma comment(linker, "/alternatename:?PeekWorldMap@CTCBase@@IBEABVCWorldMap@@XZ=@PeekMap@4")
#pragma comment(linker, "/alternatename:?GetRegionNumberMapIsIn@CWorldMap@@QBEJJ@Z=@GetRegionNumber@12")
#pragma comment(linker, "/alternatename:?GetRegion@CWorldMap@@QBEABVCRegion@@J@Z=@GetRegion@12")
int main()
{
    void* table[20]; for (int i = 0; i < 20; ++i) table[i] = (void*)Wrong; table[16] = (void*)GetMapAt; g_map[0] = table;
    for (int k = 0; k < 64; ++k) {
        bool base = k & 1, has = (k & 2) != 0, admitted = (k & 4) != 0, region = (k & 8) != 0, town = (k & 16) != 0; int count = k >> 5; SetLookup(has, count); memset(g_def[0] + 8, !admitted, 0x118); g_def[0][0xCC] = admitted; At<void*>(g_creature, 0x70) = base ? g_base[0] : 0;
        memset(g_regionDef, !town, sizeof g_regionDef); At<void*>(g_regionDef, 0) = g_defTable; At<long>(g_regionDef, 4) = 2; g_regionDef[0x70] = town; At<void*>(g_region, 0x24) = region ? g_regionDef : 0;
        bool asks = base && has && !admitted; char want[100]; sprintf(want, "%s%s", asks ? "map number region " : "", base && has && !count ? "def-gone " : "");
        CHECK(Function(g_self, 0, g_creature, g_position) == !(asks && region && town)); EXPECT(want); LOOKED(base ? 1 : 0, count); CHECK(At<long>(g_regionDef, 4) == 2 && At<void*>(g_regionDef, 0) == g_defTable);
    }
    printf(g_fails ? "006aebf0_TEST FAIL\n" : "006aebf0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
