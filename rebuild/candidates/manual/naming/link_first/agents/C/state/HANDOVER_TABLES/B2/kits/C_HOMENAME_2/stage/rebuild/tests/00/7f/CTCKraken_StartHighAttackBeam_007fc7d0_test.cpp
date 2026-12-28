// Behaviour test for 0x007FC7D0: CTCKraken::StartHighAttackBeam() -- the delay of the definition in frames, then mode 5
// Several delays and frame rates against (long)(delay * rate); the other delay of the definition is another number, and every other byte of the component stays.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?CreateTentacles@CTCKraken@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DeregisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?EndHeadEffects@CTCKraken@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAttacker@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?KillBeamEffect@CTCKraken@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?KillTentacles@CTCKraken@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RaiseSunkenTentacles@CTCKraken@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetNextBossPhase@CTCBoss@@QAEXJ_N@Z=_Unused")
extern "C" void __fastcall Function(void* kraken);
#pragma comment(linker, "/alternatename:@Function@4=?StartHighAttackBeam@CTCKraken@@QAEXXZ")
static char g_kraken[0x100], g_want[sizeof g_kraken], g_definition[0x80]; extern "C" { long g_fps; }
extern "C" void __fastcall StartBeamEffect(void* kraken) { Log("startbeam"); CHECK(kraken == g_kraken && !memcmp(g_kraken, g_want, sizeof g_want)); }       // both members are set before it
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:?StartBeamEffect@CTCKraken@@AAEXXZ=@StartBeamEffect@4")
int main()
{
    static const float delays[] = { 0.0f, 0.04f, 1.0f, 2.99f, 12.5f, -1.7f };
    for (int d = 0; d < 6; ++d) for (g_fps = 1; g_fps < 70; g_fps += 7) {
        memset(g_definition, 0, sizeof g_definition); At<float>(g_definition, 0x4C) = At<float>(g_definition, 0x50) = 777.0f; At<float>(g_definition, 0x50) = delays[d];
        memset(g_kraken, 0x5A, sizeof g_kraken); At<void*>(g_kraken, 0xC) = g_definition; memcpy(g_want, g_kraken, sizeof g_want); At<long>(g_want, 0x3C) = (long)((double)delays[d] * g_fps); At<long>(g_want, 0x64) = 5;
        Function(g_kraken); EXPECT("startbeam ");
    }
    printf(g_fails ? "007fc7d0_TEST FAIL\n" : "007fc7d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
