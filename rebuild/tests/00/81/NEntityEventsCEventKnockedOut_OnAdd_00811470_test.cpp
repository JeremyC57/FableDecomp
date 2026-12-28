// Behaviour test for 0x00811470: NEntityEvents::CEventKnockedOut::OnAdd(events) -- tells the stats of the hero who did it about a knocked out creature
// Everybody with and without the two components; the summoned and the ghost sword do not count; other holders of the two definitions or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?ModifyHeroStats@CKnockedThingUnconscious@NHeroStatModifierEvent@@UBEXAAVCTCHeroStats@@@Z=_Unused")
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
static void SetParts(char* thing, Part* parts, int n) { memset(thing + 0x20, 0, 36); for (int i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n; }

extern "C" void __fastcall Function(void* self, void* edx, const void* events);
#pragma comment(linker, "/alternatename:@Function@12=?OnAdd@CEventKnockedOut@NEntityEvents@@UAEXABVCTCEntityEvents@@@Z")
static long g_number; static const bool g_noBase = false; static char g_self[0x20], g_events[0x10], g_thing[0xC0], g_hero[0xC0], g_stats[4], g_summoned[0x20], g_other[0x20], g_creatureStats[4]; static bool g_ghost;
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_noBase ? 0 : g_base[0]; if (!g_noBase) ++At<long>(g_base[0], 4); return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")

extern "C" void* __fastcall GetManager() { return g_manager; }
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetManager@0")

extern "C" void* __fastcall GetItem(const void* pointer) { CHECK(pointer == g_self + 8); return At<void*>((void*)pointer, 4); }
extern "C" bool __fastcall IsGhostSword(const void* thing) { CHECK(thing == g_thing); Log("ghost?"); return g_ghost; }
extern "C" void __fastcall Inform(void* stats, void*, void* const* event) { CHECK(stats == g_stats && event[0] != 0 && event[1] == g_creatureStats); Log("inform"); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?IsThingGhostSword@CTCGhostSword@@SI_NPBVCThing@@@Z=@IsGhostSword@4")
#pragma comment(linker, "/alternatename:?InformOfEvent@CTCHeroStats@@QAEXABVCBase@NHeroStatModifierEvent@@@Z=@Inform@12")
int main()
{
    At<void*>(g_events, 4) = g_thing;
    for (int k = 0; k < 1024; ++k) {
        #define F(n) ((k >> (n)) & 1) != 0
        bool hero = F(0), stats = F(1), summon = F(2), summoned = F(3), neighbours = F(5), has = F(6), lastBase = F(8), past = F(9); g_ghost = F(4); int count = k >> 7 & 1; if (!has && !summoned && !g_ghost) continue;            // Fable.exe reads the creature definition then without asking for it
        if (!has && !summon && !g_ghost) continue;
        SetLookup(has, count); if (lastBase) At<long>(g_base[0], 4) = 0; g_number = 0x8000 + k; At<unsigned short>(g_thing, 0x8C) = (unsigned short)g_number; At<void*>(g_def[0], 0x40) = g_creatureStats; At<void*>(g_self, 0xC) = hero ? g_hero : 0; g_summoned[0x10] = summoned; g_summoned[0xF] = g_summoned[0x11] = !summoned;
        // past: the bit says the component is there, but the map lacks it: Fable.exe reads the entry behind the last one then
        Part p[4], q[4]; int n = 0; if (neighbours) { p[n].Type = 0x9F; p[n++].Object = g_other; } if (summon && !past) { p[n].Type = 0xA0; p[n++].Object = g_summoned; } if (neighbours) { p[n].Type = 0xA1; p[n++].Object = g_other; } p[n].Type = 0; p[n].Object = past ? g_summoned : g_other; SetParts(g_thing, p, n); if (summon) At<unsigned long>(g_thing, 0x20 + 5 * 4) |= 1;
        n = 0; if (neighbours) { q[n].Type = 3; q[n++].Object = g_other; } if (stats && !past) { q[n].Type = 4; q[n++].Object = g_stats; } if (neighbours) { q[n].Type = 5; q[n++].Object = g_other; } q[n].Type = 0; q[n].Object = past ? g_stats : g_other; SetParts(g_hero, q, n); if (stats) At<unsigned long>(g_hero, 0x20) |= 0x10;
        bool runs = hero && stats, tells = runs && !(summon && summoned) && !g_ghost; char want[100]; sprintf(want, "%s%s%s%s", runs ? "ghost? " : "", tells ? "inform " : "", runs && has && !count ? "def-gone " : "", runs && lastBase ? "base-gone " : ""); Function(g_self, 0, g_events); EXPECT(want); if (lastBase) At<long>(g_base[0], 4) += 3; LOOKED(runs ? 1 : 0, count);
    }
    printf(g_fails ? "00811470_TEST FAIL\n" : "00811470_TEST PASS\n");
    return g_fails ? 1 : 0;
}
