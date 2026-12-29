// Links the row's object: the scalar deleting destructor of NCreatureMode::CModeExplosiveForcePushed. The pointer to the explosion (+0x28), the string of the animation filter (+0x20), then the base CModeBase
// are destroyed, bit 0 of the flags frees the mode.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_log[8192];                                             // what the row called, in order
static void Log(const char* format, ...) { va_list v; va_start(v, format); std::vsprintf(g_log + std::strlen(g_log), format, v); va_end(v); std::strcat(g_log, " "); }
#define EXPECT(text) do { if (std::strcmp(g_log, text)) { if (++g_bad < 20) std::printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, text); } g_log[0] = 0; } while (0)
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCModeExplosiveForcePushed@NCreatureMode@@UAEPAXI@Z")
static const void* g_self;
extern "C" void __fastcall BaseGone(void* self, int) { CHECK(self == g_self); Log("base"); }
#pragma comment(linker, "/alternatename:??1CModeBase@CTCCreatureModeManager@@UAE@XZ=@BaseGone@8")
extern "C" void __fastcall StringGone(void* self, int) { Log("string%X", (char*)self - (char*)g_self); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
extern "C" void __fastcall PointerGone(void* self, int) { Log("pointer%X", (char*)self - (char*)g_self); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerGone@8")
void operator delete(void* p) { CHECK(p == g_self); Log("delete"); }
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Never")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=_Never")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_Never")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Never")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=_Never")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Never")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=_Never")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z=_Never")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsHoldWeaponWithBothHands@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsAllowingPlayerSpecialMovementMoves@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsIdleMode@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetMovementSpeed@CModeBase@CTCCreatureModeManager@@UBEMABVC3DVector@@0W4EMovementType@@@Z=_Never")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeExplosiveForcePushed@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnActivate@CModeExplosiveForcePushed@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeExplosiveForcePushed@NCreatureMode@@UBEABVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeExplosiveForcePushed@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeExplosiveForcePushed@NCreatureMode@@UAEXAAVCAnimateThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetType@CModeExplosiveForcePushed@NCreatureMode@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?RegisteredComponentDefaults@CAnimationEntry@@2V?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@A=_Never")
#pragma comment(linker, "/alternatename:?RemoveMode@CTCCreatureModeManager@@QAEXK@Z=_Never")
#pragma comment(linker, "/alternatename:?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ=_Never")
#pragma comment(linker, "/alternatename:?Initialise@CCombatActionBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:?GFGetSignedAngleDifference@@YIMMM@Z=_Never")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPlayer@CThing@@QAEAAVCPlayer@@XZ=_Never")
#pragma comment(linker, "/alternatename:?ResetProjectileWeaponMode@CTCHeroRangedAttacks@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GCheatModeEnableRemoveProjectileModeWhenHit@NGlobalConsole@@3_NA=_Never")
#pragma comment(linker, "/alternatename:?CancelAimingWeapon@CTCHeroRangedAttacks@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?SetBodyReorienterActive@CThingCreatureBase@@QAEX_N@Z=_Never")
int main()
{
    static unsigned int flags; static unsigned long self[64]; g_self = self;
    for (flags = 0; flags < 8; ++flags) {
        CHECK(Row(self, 0, flags) == self);
        if (flags & 1) EXPECT("pointer28 string20 base delete "); else EXPECT("pointer28 string20 base ");
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("PASS_00868100\n");
    return 0;
}
