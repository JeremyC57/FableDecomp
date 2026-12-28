// Behaviour test for 0x00665E90: CThingCreatureBase::IsPickPocketable() -- the definition allows it, a living hero stands within 2 units, and the creature does not perceive the hero
// All cases of the definition, the hero, the component and what it perceives; every definition is given back.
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

extern "C" bool __fastcall Function(const void* creature);
#pragma comment(linker, "/alternatename:@Function@4=?IsPickPocketable@CThingCreatureBase@@QBE_NXZ")
static char g_creature[0xC0], g_hero[0xC0], g_other[0xC0], g_players[4], g_player[4], g_perceive[4], g_pos[2][12]; static void* g_seen; static bool g_perceived, g_near, g_noHero;
extern "C" void* __fastcall PeekPlayers(const void* creature) { CHECK(creature == g_creature); return g_players; }
extern "C" void* __fastcall GetPlayer(void* players) { CHECK(players == g_players); return g_player; }
extern "C" void* __fastcall GetControlled(void* player) { CHECK(player == g_player); Log("hero"); return g_noHero ? 0 : g_hero; }
extern "C" void* __fastcall GetPerceived(void* c) { CHECK(c == g_perceive); return g_seen; }
extern "C" bool __fastcall IsPerceived(void* c) { CHECK(c == g_perceive); return g_perceived; }
extern "C" void* __fastcall GetPos(void* thing) { CHECK(thing == g_creature || thing == g_hero); return g_pos[thing == g_hero]; }
extern "C" bool __fastcall Near(const void* a, const void* b, float distance) { CHECK(((a == g_pos[0] && b == g_pos[1]) || (a == g_pos[1] && b == g_pos[0])) && distance == 2.0f); Log("near"); return g_near; }
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CThing@@IBEABVCPlayerManager@@XZ=@PeekPlayers@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@GetPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetControlled@4")
#pragma comment(linker, "/alternatename:?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ=@GetPerceived@4")
#pragma comment(linker, "/alternatename:?IsThingPerceived@CTCPerceiveThing@@QBE_NXZ=@IsPerceived@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?GFWorld3DDistanceSmallerThan@@YI_NABVC3DVector@@0M@Z=@Near@12")
int main()
{
    for (int k = 0; k < 1024; ++k) {
        bool has = k & 1, allowed = (k & 2) != 0, dead = (k & 8) != 0, part = (k & 16) != 0, sees = (k & 32) != 0; g_noHero = (k & 4) != 0; g_perceived = (k & 64) != 0; g_near = (k & 128) != 0; int count = k >> 8 & 1; bool neighbour = (k & 512) != 0;
        SetLookup(has, count); memset(g_def[0] + 8, !allowed, 0x118); g_def[0][0xCA] = allowed; At<void*>(g_creature, 0x70) = g_base[0]; g_hero[0x91] = (char)(dead ? 0x7F : 0x7E); g_seen = sees ? g_hero : g_other;
        Part p[3]; int n = 0; if (neighbour) { p[n].Type = 0x33; p[n++].Object = g_other; } if (part) { p[n].Type = 0x34; p[n++].Object = g_perceive; } if (neighbour) { p[n].Type = 0x35; p[n++].Object = g_other; } SetParts(g_creature, p, n);
        bool asks = has && allowed, close = asks && !g_noHero && !dead && part && !(sees && g_perceived); char want[100]; sprintf(want, "%s%s%s", asks ? "hero " : "", close ? "near " : "", has && !count ? "def-gone " : "");
        CHECK(Function(g_creature) == (close && g_near)); EXPECT(want); LOOKED(1, count);
    }
    printf(g_fails ? "00665e90_TEST FAIL\n" : "00665e90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
