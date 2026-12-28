// Behaviour test for 0x007FC820: CTCKraken::SetPhase(phase) -- stores the phase, tells the boss component, leaves the combat or enters it and raises the tentacles
// Each phase from 0 to 5, in the combat already or not, without a target, with a living one and with a dead one, with tentacles and without.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unused")
#pragma comment(linker, "/alternatename:?KillBeamEffect@CTCKraken@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?KillTentacles@CTCKraken@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?StartBeamEffect@CTCKraken@@AAEXXZ=_Unused")
extern "C" void __fastcall Function(void* kraken, void* edx, long phase);
#pragma comment(linker, "/alternatename:@Function@12=?SetPhase@CTCKraken@@AAEXW4EKrakenBossPhase@1@@Z")

static char g_kraken[0x100]; static void* g_node[2];
extern "C" void __fastcall CreateTentacles(void* kraken) { Log("create"); CHECK(kraken == g_kraken); }
extern "C" void __fastcall RaiseSunkenTentacles(void* kraken) { Log("raise"); CHECK(kraken == g_kraken); }
extern "C" void __fastcall EndHeadEffects(void* kraken) { Log("endhead"); CHECK(kraken == g_kraken); }
#pragma comment(linker, "/alternatename:?CreateTentacles@CTCKraken@@AAEXXZ=@CreateTentacles@4")
#pragma comment(linker, "/alternatename:?RaiseSunkenTentacles@CTCKraken@@QAEXXZ=@RaiseSunkenTentacles@4")
#pragma comment(linker, "/alternatename:?EndHeadEffects@CTCKraken@@QAEXXZ=@EndHeadEffects@4")

static char g_creature[8], g_boss[8], g_world[0x80], g_combat[8], g_target[0x100]; static bool g_attacker, g_hasTarget; static long g_phase;
extern "C" void* __fastcall GetWorld(void* kraken) { Log("world"); CHECK(kraken == g_kraken); return g_world; }
extern "C" void __fastcall SetNextBossPhase(void* boss, void*, long phase, bool now) { Log("next"); CHECK(boss == g_boss && phase == g_phase && !now && At<long>(g_kraken, 0x60) == phase); }
extern "C" bool __fastcall IsAttacker(void* combat, void*, void* creature) { Log("attacker?"); CHECK(combat == g_combat && creature == g_creature); return g_attacker; }
extern "C" void __fastcall DeregisterCombatant(void* combat, void*, void* creature) { Log("deregister"); CHECK(combat == g_combat && creature == g_creature); }
extern "C" void __fastcall RegisterCombatant(void* combat, void*, void* creature, void* target, bool flag) { Log("register"); CHECK(combat == g_combat && creature == g_creature && target == g_target && !flag); }
extern "C" void* __fastcall GetPItem(void* pointer) { CHECK(pointer == g_kraken + 0x20); return g_hasTarget ? g_target : 0; }
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?SetNextBossPhase@CTCBoss@@QAEXJ_N@Z=@SetNextBossPhase@16")
#pragma comment(linker, "/alternatename:?IsAttacker@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z=@IsAttacker@12")
#pragma comment(linker, "/alternatename:?DeregisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z=@DeregisterCombatant@12")
#pragma comment(linker, "/alternatename:?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z=@RegisterCombatant@20")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
int main()
{
    void* other[2] = { g_node, g_node }; At<void*>(g_world, 0x4C) = g_combat;
    for (g_phase = 0; g_phase < 6; ++g_phase) for (int k = 0; k < 16; ++k) {
        bool full = (k & 1) != 0, dead = (k & 8) != 0; g_attacker = (k & 2) != 0; g_hasTarget = (k & 4) != 0; g_target[0x91] = (char)(dead ? 0xFF : 0xFE);
        memset(g_kraken, 0x5A, sizeof g_kraken); At<void*>(g_kraken, 4) = g_creature; At<void*>(g_kraken, 0x40) = g_boss; At<void*>(g_kraken, 0x44) = g_node; g_node[0] = full ? (void*)other : (void*)g_node; g_node[1] = g_node[0];
        char want[sizeof g_kraken], expected[200] = "world next "; memcpy(want, g_kraken, sizeof want); At<long>(want, 0x60) = g_phase;
        Function(g_kraken, 0, g_phase);
        if (g_phase == 0 || g_phase == 3) strcat(expected, g_attacker ? "attacker? deregister " : "attacker? ");
        if (g_phase == 1 || g_phase == 2) { strcat(expected, !g_attacker && g_hasTarget && !dead ? "attacker? register " : "attacker? "); strcat(expected, full ? "raise endhead " : "create raise endhead "); At<long>(want, 0x64) = 1; }
        EXPECT(expected); CHECK(!memcmp(want, g_kraken, sizeof want));
    }
    printf(g_fails ? "007fc820_TEST FAIL\n" : "007fc820_TEST PASS\n");
    return g_fails ? 1 : 0;
}
