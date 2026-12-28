// Behaviour test for 0x008648A0: NCreatureAI::IsWillingToAttackTarget(creature, target)
// All cases of 17 facts about the creature and the target against the rule written out in the test; other components stand around the ones asked for.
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

extern "C" bool __fastcall Function(const void* creature, const void* target);
#pragma comment(linker, "/alternatename:@Function@8=?IsWillingToAttackTarget@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@@Z")
static char g_creature[0xC0], g_target[0xC0], g_script[0x20], g_opinion[4], g_source[4], g_member[4], g_village[0x100], g_summoned[0x20], g_other[4]; static unsigned long g_property; static bool g_idle, g_willing, g_witness, g_enemy, g_noVillage;
extern "C" unsigned long __fastcall GetProperty(const void* c) { CHECK(c == g_creature); return g_property; }
extern "C" bool __fastcall IsIdle(const void* s) { CHECK(s == g_script); return g_idle; }
extern "C" bool __fastcall IsWilling(const void* o) { CHECK(o == g_opinion); return g_willing; }
extern "C" bool __fastcall Witness(const void* s, void*, const void* creature) { CHECK(s == g_source && creature == g_creature); return g_witness; }
#pragma comment(linker, "/alternatename:?GetProperty@CThingCreatureBase@@QBEKXZ=@GetProperty@4")
#pragma comment(linker, "/alternatename:?IsActionListEmpty@CTCScriptedControl@@QBE_NXZ=@IsIdle@4")

extern "C" bool __fastcall IsEnemy(const void* o) { CHECK(o == g_opinion); return g_enemy; }
extern "C" void* __fastcall GetVillage(const void* m) { CHECK(m == g_member); return g_noVillage ? 0 : g_village; }
#pragma comment(linker, "/alternatename:?IsHeroOpinionEnemy@CTCCreatureOpinionOfHero@@QBE_NXZ=@IsEnemy@4")
#pragma comment(linker, "/alternatename:?IsWillingToAttackHeroOnOpinion@CTCCreatureOpinionOfHero@@QBE_NXZ=@IsWilling@4")
#pragma comment(linker, "/alternatename:?PeekWitnessWillNotAttack@CTCOpinionSource@@QBE_NPBVCThingAICreature@@@Z=@Witness@12")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@GetVillage@4")
int main()
{
    for (int k = 0; k < 1 << 19; ++k) {
        #define F(n) ((k >> (n)) & 1) != 0
        bool has = F(0), four = F(1), member = F(2), creatureTarget = F(3), crime = F(5), opinion = F(8), script = F(9), locked = F(10), summon = F(12), summoned = F(13), source = F(14), deeds = F(16); g_noVillage = F(4); g_property = F(6) ? 3 : 2; g_enemy = F(7); g_idle = F(11); g_witness = F(15); g_willing = F(17); int count = k >> 18;
        if (!member && (k >> 3 & 0x3FFF)) continue;          // what is not looked at once is enough
        SetLookup(has, count); At<unsigned long>(g_def[0], 0xAC) = four ? 4 : k & 4 ? 5 : 0; At<void*>(g_creature, 0x70) = g_base[0]; g_target[0x10] = creatureTarget ? 2 : 3; memset(g_village, !crime, sizeof g_village); g_village[0x7C] = crime; g_script[0x18] = locked; g_script[0x17] = g_script[0x19] = !locked; g_summoned[0x10] = summoned; g_summoned[0xF] = g_summoned[0x11] = !summoned;
        Part p[8], q[4]; int n = 0; p[n].Type = 0x1E; p[n++].Object = g_other; if (script) { p[n].Type = 0x1F; p[n++].Object = g_script; } if (member) { p[n].Type = 0x23; p[n++].Object = g_member; } p[n].Type = 0x24; p[n++].Object = g_other; p[n].Type = 0x4B; p[n++].Object = g_other; if (opinion) { p[n].Type = 0x4F; p[n++].Object = g_opinion; } if (summon) { p[n].Type = 0xA0; p[n++].Object = g_summoned; } p[n].Type = 0xA1; p[n++].Object = g_other; SetParts(g_creature, p, n);
        n = 0; if (source) { q[n].Type = 0x50; q[n++].Object = g_source; } if (deeds) { q[n].Type = 0x51; q[n++].Object = g_other; } q[n].Type = 0x52; q[n++].Object = g_other; SetParts(g_target, q, n);
        bool want = true, guard = g_property == 3;
        if (!(has && four) && member) {
            bool decided = false;
            if (creatureTarget && !g_noVillage && crime) { if (guard) decided = true; else if (!opinion || !g_enemy) { want = false; decided = true; } }
            if (!decided && !(script && (locked || !g_idle)) && !(summon && summoned) && opinion && !guard && ((source && g_witness) || (deeds && !g_willing))) want = false;
        }
        if (Function(g_creature, g_target) != want) { ++g_fails; printf("case %x\n", k); if (g_fails > 5) break; } EXPECT(has && !count ? "def-gone " : ""); LOOKED(1, count);
    }
    printf(g_fails ? "008648a0_TEST FAIL\n" : "008648a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
