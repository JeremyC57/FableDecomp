// Behaviour test for 0x008AF850: CombatDialogueManager::PlayBattleCry(creature) -- plays the battle cry of the creature definition when speech is allowed, and keeps the frame
// Speech allowed or not, no sound of that name, no sound player, a sound that does not start; every parameter of the sound is compared.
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

extern "C" bool __fastcall Function(void* self, void* edx, void* creature);
#pragma comment(linker, "/alternatename:@Function@12=?PlayBattleCry@CombatDialogueManager@@QAE_NAAVCThingCreatureBase@@@Z")
static char g_self[0x40], g_creature[0xC0], g_player[4], g_bank[4], g_other[4], g_game[0x20]; extern "C" { void* g_gamePointer; char g_table[4]; } static bool g_allowed; static long g_sound; static unsigned long g_started;
extern "C" bool __fastcall IsAllowed(const void* self, void*, const void* creature) { CHECK(self == g_self && creature == g_creature); return g_allowed; }
extern "C" void* __fastcall GetString(void* table, void*, Text** result, long index) { CHECK(table == g_table && index == 4242); Text* t = new Text; t->Chars = "CRY"; t->Length = 3; *result = t; ++g_strings; return result; }
extern "C" long __fastcall GetSound(const void* bank, void*, Text** name) { CHECK(bank == g_bank && !strcmp((*name)->Chars, "CRY")); Log("sound"); return g_sound; }
extern "C" unsigned long __fastcall Play(void* player, void*, const long* pair, const long* init, bool a, bool b, bool c)
{
    CHECK(player == g_player && pair[0] == g_sound && pair[1] == g_sound && a && !b && !c); CHECK(((const float*)init)[0] == 1.0f && ((const float*)init)[1] == 1.0f && init[2] == 0 && init[3] == 1 && init[4] == 1 && init[5] == 0 && init[6] == 0 && init[7] == -1); Log("play"); return g_started;
}
extern "C" long __fastcall GetFrame() { return 8888; }
#pragma comment(linker, "/alternatename:?IsSpeechAllowed@CombatDialogueManager@@QBE_NABVCThingCreatureBase@@@Z=@IsAllowed@12")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@GetString@16")
#pragma comment(linker, "/alternatename:?GetSoundIndexFromSymbol@CASoundBank@@QBEJABVCCharString@@@Z=@GetSound@12")
#pragma comment(linker, "/alternatename:?PlayAttachedSample@CTCSoundPlayer@@QAEKABVCSoundPair@@ABVCSoundInit@@_N22@Z=@Play@28")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_gamePointer")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_table")
int main()
{
    g_gamePointer = g_game; At<void*>(g_game, 0x10) = g_bank;
    for (int k = 0; k < 64; ++k) {
        g_allowed = k & 1; g_sound = k & 2 ? 33 : 0; bool part = (k & 4) != 0, neighbours = (k & 16) != 0; g_started = k & 8 ? 1 : 0; int count = k >> 5; SetLookup(true, count); At<long>(g_def[0], 0xB0) = 4242; At<void*>(g_creature, 0x70) = g_base[0]; memset(g_self, 0x5A, sizeof g_self);
        Part p[3]; int n = 0; if (neighbours) { p[n].Type = 0xF; p[n++].Object = g_other; } if (part) { p[n].Type = 0x10; p[n++].Object = g_player; } if (neighbours) { p[n].Type = 0x11; p[n++].Object = g_other; } SetParts(g_creature, p, n);
        bool plays = g_allowed && g_sound && part, right = plays && g_started; char want[100]; sprintf(want, "%s%s%s", g_allowed ? "sound " : "", plays ? "play " : "", g_allowed && !count ? "def-gone " : ""); CHECK(Function(g_self, 0, g_creature) == right); EXPECT(want); LOOKED(g_allowed ? 1 : 0, count); CHECK(At<long>(g_self, 0x20) == (right ? 8888 : 0x5A5A5A5A) && At<long>(g_self, 0x24) == 0x5A5A5A5A);
    }
    printf(g_fails ? "008af850_TEST FAIL\n" : "008af850_TEST PASS\n");
    return g_fails ? 1 : 0;
}
