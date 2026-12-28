// Behaviour test for 0x007FC730: CTCKraken::SetMode(mode) -- stores the mode and starts it
// Every mode from 0 to 7, with an empty list of tentacles and with a full one.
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
#pragma comment(linker, "/alternatename:?DeregisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAttacker@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetNextBossPhase@CTCBoss@@QAEXJ_N@Z=_Unused")
extern "C" void __fastcall Function(void* kraken, void* edx, long mode);
#pragma comment(linker, "/alternatename:@Function@12=?SetMode@CTCKraken@@AAEXW4EKrakenMode@1@@Z")

static char g_kraken[0x100]; static void* g_node[2];
extern "C" void __fastcall CreateTentacles(void* kraken) { Log("create"); CHECK(kraken == g_kraken); }
extern "C" void __fastcall RaiseSunkenTentacles(void* kraken) { Log("raise"); CHECK(kraken == g_kraken); }
extern "C" void __fastcall EndHeadEffects(void* kraken) { Log("endhead"); CHECK(kraken == g_kraken); }
#pragma comment(linker, "/alternatename:?CreateTentacles@CTCKraken@@AAEXXZ=@CreateTentacles@4")
#pragma comment(linker, "/alternatename:?RaiseSunkenTentacles@CTCKraken@@QAEXXZ=@RaiseSunkenTentacles@4")
#pragma comment(linker, "/alternatename:?EndHeadEffects@CTCKraken@@QAEXXZ=@EndHeadEffects@4")

extern "C" void __fastcall KillBeamEffect(void* kraken) { Log("killbeam"); CHECK(kraken == g_kraken); }
extern "C" void __fastcall KillTentacles(void* kraken) { Log("killtentacles"); CHECK(kraken == g_kraken); }
extern "C" void __fastcall StartBeamEffect(void* kraken) { Log("startbeam"); CHECK(kraken == g_kraken); }
#pragma comment(linker, "/alternatename:?KillBeamEffect@CTCKraken@@AAEXXZ=@KillBeamEffect@4")
#pragma comment(linker, "/alternatename:?KillTentacles@CTCKraken@@AAEXXZ=@KillTentacles@4")
#pragma comment(linker, "/alternatename:?StartBeamEffect@CTCKraken@@AAEXXZ=@StartBeamEffect@4")
int main()
{
    void* other[2] = { g_node, g_node };
    for (long mode = 0; mode < 8; ++mode) for (int full = 0; full < 2; ++full) {
        memset(g_kraken, 0x5A, sizeof g_kraken); At<void*>(g_kraken, 0x44) = g_node; g_node[0] = full ? (void*)other : (void*)g_node; g_node[1] = g_node[0]; char want[sizeof g_kraken]; memcpy(want, g_kraken, sizeof want);
        Function(g_kraken, 0, mode); At<long>(want, 0x64) = mode; CHECK(!memcmp(want, g_kraken, sizeof want));
        EXPECT(mode == 1 || mode == 2 ? (full ? "raise endhead " : "create raise endhead ") : mode == 3 ? "killbeam killtentacles " : mode == 4 || mode == 5 ? "startbeam " : "");
    }
    printf(g_fails ? "007fc730_TEST FAIL\n" : "007fc730_TEST PASS\n");
    return g_fails ? 1 : 0;
}
