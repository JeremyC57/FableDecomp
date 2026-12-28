// Behaviour test for 0x007FC800: CTCKraken::EndAttackBeam() -- mode 3: the beam effect and the tentacles go
// Both calls in their order after the mode is set; no other byte of the component changes.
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
#pragma comment(linker, "/alternatename:?CreateTentacles@CTCKraken@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DeregisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?EndHeadEffects@CTCKraken@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAttacker@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RaiseSunkenTentacles@CTCKraken@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetNextBossPhase@CTCBoss@@QAEXJ_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?StartBeamEffect@CTCKraken@@AAEXXZ=_Unused")
extern "C" void __fastcall Function(void* kraken);
#pragma comment(linker, "/alternatename:@Function@4=?EndAttackBeam@CTCKraken@@QAEXXZ")
static char g_kraken[0x100], g_want[sizeof g_kraken];
extern "C" void __fastcall KillBeamEffect(void* kraken) { Log("killbeam"); CHECK(kraken == g_kraken && !memcmp(g_want, g_kraken, sizeof g_want)); }
extern "C" void __fastcall KillTentacles(void* kraken) { Log("killtentacles"); CHECK(kraken == g_kraken); }
#pragma comment(linker, "/alternatename:?KillBeamEffect@CTCKraken@@AAEXXZ=@KillBeamEffect@4")
#pragma comment(linker, "/alternatename:?KillTentacles@CTCKraken@@AAEXXZ=@KillTentacles@4")
int main()
{
    for (int fill = 0; fill < 256; fill += 85) { memset(g_kraken, fill, sizeof g_kraken); memset(g_want, fill, sizeof g_want); At<long>(g_want, 0x64) = 3; Function(g_kraken); EXPECT("killbeam killtentacles "); CHECK(!memcmp(g_want, g_kraken, sizeof g_want)); }
    printf(g_fails ? "007fc800_TEST FAIL\n" : "OK_007fc800\n");
    return g_fails ? 1 : 0;
}
