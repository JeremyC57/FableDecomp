// Behaviour test for 0x00659164: CTCVillage::OnCreate() -- the village definition, the first stance to the hero, the time of the next guard from the renown of the hero, day or night, and the crier
// A hero who is there, dead or without the component, a definition with and without village people; other holders or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnCreate@CTCVillage@@UAEXXZ")
static char g_self[0xE0]; static void* g_manager[2]; static void* g_table[32]; static char g_base[0x80], g_def[2][0x120]; static long g_number; static bool g_known = true;
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall Delete(void* d) { Log(d == g_base ? "base-gone" : d == g_def[0] ? "def-gone" : "def2-gone"); }
static bool g_people; static int g_strings; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name)                         // which part of the definition the lookup asks for, by its class name
{
    CHECK(base == g_base); if (!strcmp((*name)->Chars, "CVillageDef")) { Log("village"); return g_info[0]; }
    CHECK(!strcmp((*name)->Chars, "CVillagePeopleDef")); Log("people"); return g_people ? g_info[1] : 0;
}
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")
static void SetDefinitions(long base, long def, long def2)            // what others hold of the three definitions; 0 = the row's own handle is the last
{
    for (int i = 0; i < 32; ++i) g_table[i] = (void*)Wrong; g_table[1] = (void*)Delete; g_table[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def);
    At<void*>(g_base, 0) = At<void*>(g_def[0], 0) = At<void*>(g_def[1], 0) = g_table; At<long>(g_base, 4) = base; At<void*>(g_base, 0x1C) = g_manager; At<long>(g_def[0], 4) = def; At<long>(g_def[1], 4) = def2;
}
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_known ? g_base : 0; if (g_known) ++At<long>(g_base, 4); return result; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n) { memset(thing + 0x20, 0, 36); for (int i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n; }
extern "C" bool __fastcall TestBit(const unsigned long* bits, void*, unsigned int bit) { return (bits[bit >> 5] >> (bit & 31)) & 1; }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@TestBit@12")
static char g_thing[0xC0], g_hero[0xC0], g_game[0x30], g_world[0x30], g_place[0x30], g_time[4], g_player[4], g_stats[4], g_other[4]; static bool g_alive, g_day; static float g_renown; extern "C" { void* g_gamePointer; }
extern "C" void* __fastcall PeekPlayer(const void* world) { CHECK(world == g_world); return g_player; }
extern "C" void* __fastcall GetHero(const void* player) { CHECK(player == g_player); return g_alive ? g_hero : 0; }
extern "C" float __fastcall GetRenown(void* stats) { CHECK(stats == g_stats); Log("renown"); return g_renown; }
extern "C" void* __fastcall PeekWorld(const void* self) { CHECK(self == g_self); return g_place; }
extern "C" bool __fastcall IsDay(const void* time) { CHECK(time == g_time); return g_day; }
extern "C" void __fastcall ResetCrier(void* self) { CHECK(self == g_self && At<long>(g_self, 0xD0) == -1); Log("crier"); }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_gamePointer")
#pragma comment(linker, "/alternatename:?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ=@PeekPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetHero@4")
#pragma comment(linker, "/alternatename:?GetStatsPersonalityValueRenown@CTCInventoryStats@@QAEMXZ=@GetRenown@4")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?IsDay@CGameTimeManager@@QBE_NXZ=@IsDay@4")
#pragma comment(linker, "/alternatename:?ResetCrier@CTCVillage@@QAEXXZ=@ResetCrier@4")
int main()
{
    g_gamePointer = g_game; At<void*>(g_game, 0x24) = g_world; At<void*>(g_place, 0x1C) = g_time;
    for (int k = 0; k < 512; ++k) for (g_renown = 0.0f; g_renown < 1.0f; g_renown += 0.3f) {
        #define F(n) (((k >> (n)) & 1) != 0)
        g_alive = F(0); bool dead = F(1), there = F(2), near_ = F(3); g_people = F(4); int base = k >> 5 & 1, people = k >> 6 & 1; g_day = F(7); bool past = F(8); g_number = 0x7000 + k; SetDefinitions(base, 5, people); At<long>(g_def[0], 0x38) = 100 + k; At<long>(g_def[1], 0xC0) = 1000 + k; memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 4) = g_thing; At<void*>(g_self, 0x94) = 0; At<unsigned short>(g_thing, 0x8C) = (unsigned short)g_number; g_hero[0x91] = (char)(dead ? 1 : 0x7E);
        Part p[4]; int n = 0; if (near_) { p[n].Type = 0x13; p[n++].Object = g_other; } if (there && !past) { p[n].Type = 0x14; p[n++].Object = g_stats; } if (near_) { p[n].Type = 0x15; p[n++].Object = g_other; } p[n].Type = 0; p[n].Object = past ? g_stats : g_other; SetParts(g_hero, p, n); if (there) At<unsigned long>(g_hero, 0x20) |= 0x100000;                // past: the bit is set, the map lacks the component: the entry behind the last one is read
        bool pays = g_people && g_alive && !dead && there; char after[sizeof g_self]; memcpy(after, g_self, sizeof after); At<void*>(after, 0x94) = g_def[0]; At<long>(after, 0x98) = 100 + k; At<long>(after, 0xA4) = pays ? (long)(g_renown * (1000 + k)) : 0; after[0x84] = 0; after[0xCC] = !g_day; At<long>(after, 0xD0) = -1;
        char want[80]; sprintf(want, "village people %scrier %s%s", pays ? "renown " : "", g_people && !people ? "def2-gone " : "", base ? "" : "base-gone "); Function(g_self); EXPECT(want); CHECK(g_strings == 0 && !memcmp(after, g_self, sizeof after) && At<long>(g_base, 4) == base && At<long>(g_def[0], 4) == 6 && At<long>(g_def[1], 4) == people);
    }
    printf(g_fails ? "00659164_TEST FAIL\n" : "00659164_TEST PASS\n");
    return g_fails ? 1 : 0;
}
