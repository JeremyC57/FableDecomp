// Behaviour test for 0x006AEEA0: CTCRegionFollower::IsCreatureFollowingHeroAcrossRegions(creature) -- children by their definition; a wife who may not, never; the summoned and the ghostly sword always; the others by the follower list
// All cases, with other components around the ones asked for; the name of the sword counts in upper and lower case.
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

extern "C" bool __fastcall Function(const void* self, void* edx, const void* creature);
#pragma comment(linker, "/alternatename:@Function@12=?IsCreatureFollowingHeroAcrossRegions@CTCRegionFollower@@QBE_NABVCThingAICreature@@@Z")
static char g_self[0x10], g_parent[0x80], g_creature[0x80], g_wife[0x20], g_summoned[0x20], g_followed[4], g_other[0x20]; static bool g_child, g_married, g_valid; static const char* g_defName; extern "C" { char g_table[4]; char g_null[4]; }
extern "C" bool __fastcall IsChild(const void* c) { CHECK(c == g_creature); return g_child; }
extern "C" bool __fastcall IsMarried(const void* c) { CHECK(c == g_wife); return g_married; }
extern "C" bool __fastcall IsValid(const void* c, void*, const void* creature, bool* why) { CHECK(c == g_followed && creature == g_creature && why == 0); Log("follower?"); return g_valid; }
extern "C" long* __fastcall GetDefName(const void* c, void*, long* result) { CHECK(c == g_creature); *result = 55; Log("name"); return result; }
extern "C" const char* __fastcall GetChars(void* table, void*, long index) { CHECK(table == g_table && index == 55); return g_defName; }
#pragma comment(linker, "/alternatename:?IsChild@CThingCreatureBase@@QBE_NXZ=@IsChild@4")
#pragma comment(linker, "/alternatename:?IsMarriedToThePlayer@CTCWife@@QBE_NXZ=@IsMarried@4")
#pragma comment(linker, "/alternatename:?IsCreatureValidFollower@CTCFollowed@@QBE_NABVCThingAICreature@@PA_N@Z=@IsValid@16")
#pragma comment(linker, "/alternatename:?GetDefName@CThing@@QBE?AVCDefString@@XZ=@GetDefName@12")
#pragma comment(linker, "/alternatename:?GetStringAsCharArray@CDefStringTable@@QBEPBDJ@Z=@GetChars@12")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_table")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_null")
int main()
{
    static const char* const names[] = { "GHOSTLY_SWORD", "ghostly_Sword", "GHOSTLY_SWORDS", "GHOSTLY_SWOR", "", "HOBBE" }; At<void*>(g_self, 4) = g_parent;
    for (int k = 0; k < 4096; ++k) for (int m = 0; m < 6; ++m) {
        g_child = k & 1; bool has = (k & 2) != 0, can = (k & 4) != 0, wife = (k & 8) != 0, permitted = (k & 32) != 0, summon = (k & 64) != 0, summoned = (k & 128) != 0, neighbours = (k & 256) != 0; g_married = (k & 16) != 0; g_valid = (k & 512) != 0; int count = k >> 10 & 1; if (k >> 11) { if (!g_child) continue; count = 5; }
        SetLookup(has, count); memset(g_def[0] + 8, !can, 0x118); g_def[0][0xCB] = can; g_defName = names[m]; At<void*>(g_creature, 0x70) = g_base[0]; g_wife[0x1C] = permitted; g_wife[0x1B] = g_wife[0x1D] = !permitted; g_summoned[0x10] = summoned; g_summoned[0xF] = g_summoned[0x11] = !summoned;
        Part p[5], q[3]; int n = 0; if (neighbours) { p[n].Type = 0x9F; p[n++].Object = g_other; } if (summon) { p[n].Type = 0xA0; p[n++].Object = g_summoned; } if (neighbours) { p[n].Type = 0xA1; p[n++].Object = g_other; } if (wife) { p[n].Type = 0xD7; p[n++].Object = g_wife; } if (neighbours) { p[n].Type = 0xD8; p[n++].Object = g_other; } SetParts(g_creature, p, n);
        n = 0; if (neighbours) { q[n].Type = 0xBB; q[n++].Object = g_other; } q[n].Type = 0xBC; q[n++].Object = g_followed; if (neighbours) { q[n].Type = 0xBD; q[n++].Object = g_other; } SetParts(g_parent, q, n);
        bool want; char log[100]; log[0] = 0;
        if (g_child) { want = has && can; strcpy(log, has && !count ? "def-gone " : ""); }
        else if (wife && g_married && !permitted) want = false; else if (summon && summoned) want = true; else { strcpy(log, "name "); if (m < 2) want = true; else { strcat(log, "follower? "); want = g_valid; } }
        CHECK(Function(g_self, 0, g_creature) == want); EXPECT(log); LOOKED(g_child ? 1 : 0, count);
    }
    printf(g_fails ? "006aeea0_TEST FAIL\n" : "006aeea0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
