// Behaviour test for 0x006EDC50: CCombatManager::RegisterCombatant(attacker, attacked, flag) -- the text for the trace is built and thrown away, then the three registrations
// The names, the pieces of the text and the order of the calls; every string that was made is destroyed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, void* attacker, void* attacked, bool flag);
#pragma comment(linker, "/alternatename:@Function@20=?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z")
static unsigned char g_manager[0x40], g_attacker[0x40], g_attacked[0x40], g_node[4][0x40]; static bool g_flag; extern "C" { long g_table[4]; }
static int g_alive;
static void* Make(void* self, const char* text) { char* copy = (char*)malloc(strlen(text) + 1); strcpy(copy, text); *(char**)self = copy; ++g_alive; return self; }
extern "C" void* __fastcall CopyText(void* self, void*, char* const* other) { return Make(self, *other); }
extern "C" void __fastcall DestroyText(char** self) { free(*self); *self = (char*)"destroyed"; --g_alive; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DestroyText@4")
extern "C" void* __fastcall DefName(const void* self, void*, long* result) { *result = self == g_attacker ? 111 : 222; Log(self == g_attacker ? "name1" : "name2"); return result; }
extern "C" void* __fastcall String(const void* self, void*, void* result, long id) { CHECK(self == g_table); return Make(result, id == 111 ? "BANDIT" : id == 222 ? "HERO" : "?"); }
extern "C" void* __fastcall Frame(void* result) { Log("frame"); return Make(result, "42"); }
extern "C" void* __fastcall AddText(void* result, char* const* left, const char* right) { char text[200]; strcpy(text, *left); strcat(text, right); Log(text); return Make(result, text); }
extern "C" void* __fastcall AddString(void* result, char* const* left, char* const* right) { return AddText(result, left, *right); }
extern "C" void __fastcall Attacked(void* self, void*, void* attacker, void* attacked) { CHECK(self == g_manager && attacker == g_attacker && attacked == g_attacked); Log("attacked"); }
extern "C" void __fastcall Attacking(void* self, void*, void* attacker, void* attacked, bool flag) { CHECK(self == g_manager && attacker == g_attacker && attacked == g_attacked && flag == g_flag); Log("attacking"); }
extern "C" void __fastcall Update(void* self, void*, void* info, bool force) { CHECK(self == g_manager && info == g_node[2] + 0x18 && force); Log("update"); }
#pragma comment(linker, "/alternatename:?GetDefName@CThing@@QBE?AVCDefString@@XZ=@DefName@12")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@String@16")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_table")
#pragma comment(linker, "/alternatename:?GetFrameAsString@CWorld@@SI?AVCCharString@@XZ=@Frame@4")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=@AddText@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@AddString@12")
#pragma comment(linker, "/alternatename:?RegisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@0@Z=@Attacked@16")
#pragma comment(linker, "/alternatename:?RegisterAttackingCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@0_N@Z=@Attacking@20")
#pragma comment(linker, "/alternatename:?UpdateAttackingCombatantsList@CCombatManager@@AAEXAAUCCombatantInfo@@_N@Z=@Update@16")
int main()
{
    char* const level = Here();
    At<void*>(g_manager, 0x10) = g_node[0]; At<void*>(g_node[0], 4) = g_node[1]; At<void*>(g_node[1], 8) = g_node[2]; At<void*>(g_node[2], 12) = g_node[3];                 // the tree of the combatants: head, root, the attacked one, a neighbour
    At<unsigned __int64>(g_node[1], 0x10) = 0x5566778911223344; At<unsigned __int64>(g_node[2], 0x10) = 0x5566778811223344; At<unsigned __int64>(g_node[3], 0x10) = 0x5566778811223345;
    At<long>(g_attacked, 0x18) = 0x11223344; At<long>(g_attacked, 0x1C) = 0x55667788; for (int k = 0; k < 2; ++k) { g_flag = k != 0; Dirty(); Function(g_manager, 0, g_attacker, g_attacked, g_flag); CHECK(!g_alive);
        EXPECT("name1 name2 frame BANDIT attacking  BANDIT attacking HERO BANDIT attacking HERO on frame  BANDIT attacking HERO on frame 42 attacked attacking update "); }
    CHECK(Here() == level);
    printf(g_fails ? "006edc50_TEST FAIL\n" : "006edc50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
