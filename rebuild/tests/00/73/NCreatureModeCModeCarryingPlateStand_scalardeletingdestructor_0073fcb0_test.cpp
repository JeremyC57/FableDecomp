// Links the row's object: the scalar deleting destructor of NCreatureMode::CModeCarryingPlateStand. The animation filter (+0x68) with its string, then the base CModeStandBase
// (bound here) are destroyed, bit 0 of the flags frees the mode.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=??_GCModeCarryingPlateStand@NCreatureMode@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:??1CModeStandBase@@UAE@XZ=@BaseGone@8")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_GCAnimFilterBase@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsHoldWeaponWithBothHands@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsAllowingPlayerSpecialMovementMoves@CModeCarryingStandBase@NCreatureMode@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsIdleMode@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetMovementSpeed@CModeStandBase@@UBEMABVC3DVector@@0W4EMovementType@@@Z=_Never")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeCarryingStandBase@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnActivate@CModeStandBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeBase@CTCCreatureModeManager@@UBEABVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeCarryingStandBase@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeStandBase@@UAEXAAVCAnimateThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCModeCarryingStandBase@NCreatureMode@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??0CModeStandBase@@QAE@AAVCThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Never")
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCAnimFilterOfGroup@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z=_Never")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetHoldingAnimIndex@CModeCarryingPlateStand@NCreatureMode@@MBEJXZ=_Never")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeCarryingPlateStand@NCreatureMode@@UBEABVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetType@CModeCarryingPlateStand@NCreatureMode@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:_FilterTable=??_7CAnimFilterBase@@6B@")
static char g_log[32]; static int g_logs = 0, g_deletes = 0; static const void *g_self, *g_deleted = 0;
static void Log(char c) { g_log[g_logs++] = c; g_log[g_logs] = 0; }
void operator delete(void* p) { ++g_deletes; g_deleted = p; Log('D'); }
extern "C" void* FilterTable[];
extern "C" void __fastcall StringGone(void* self, int) { CHECK(self == (char*)g_self + 0x6C); Log('S'); }
extern "C" void __fastcall BaseGone(void* self, int) { CHECK(self == g_self && At<void**>(self, 0x68) == FilterTable); Log('B'); }
int main()
{
    unsigned int flags; static unsigned long self[64]; g_self = self;
    for (flags = 0; flags < 8; ++flags) {
        int i; for (i = 0; i < 64; ++i) self[i] = 0x5A5A5A5A; g_logs = g_deletes = 0; g_deleted = 0;
        CHECK(Row(self, 0, flags) == self); CHECK(std::strcmp(g_log, flags & 1 ? "SBD" : "SB") == 0); CHECK(g_deletes == (int)(flags & 1) && g_deleted == (flags & 1 ? self : 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("AUTO_TINY_0073fcb0_TEST PASS\n");
    return 0;
}
