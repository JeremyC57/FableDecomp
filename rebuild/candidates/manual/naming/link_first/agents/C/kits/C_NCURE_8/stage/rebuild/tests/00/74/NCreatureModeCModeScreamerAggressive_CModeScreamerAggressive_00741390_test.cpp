// Links the row's object: the destructor of NCreatureMode::CModeScreamerAggressive. The two pointers (+0x7C, +0x74), the filter (+0x68) with its string, then the base
// CModeStandBase are destroyed; the functions called are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=??1CModeScreamerAggressive@NCreatureMode@@UAE@XZ")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerGone@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:??1CModeStandBase@@UAE@XZ=@BaseGone@8")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_GCAnimFilterBase@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Never")
#pragma comment(linker, "/alternatename:??_GCAnimFilterOfGroup@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=_Never")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsHoldWeaponWithBothHands@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsAllowingPlayerSpecialMovementMoves@CModeStandBase@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsIdleMode@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetMovementSpeed@CModeStandBase@@UBEMABVC3DVector@@0W4EMovementType@@@Z=_Never")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeScreamerAggressive@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnActivate@CModeScreamerAggressive@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeScreamerAggressive@NCreatureMode@@UBEABVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeScreamerAggressive@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeStandBase@@UAEXAAVCAnimateThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetType@CModeScreamerAggressive@NCreatureMode@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCModeScreamerAggressive@NCreatureMode@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:??0CModeStandBase@@QAE@AAVCThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:_FilterTable=??_7CAnimFilterBase@@6B@")
static char g_log[32]; static int g_logs = 0; static unsigned long g_self[64]; extern "C" void* FilterTable[];
static void Log(char c) { g_log[g_logs++] = c; g_log[g_logs] = 0; }
extern "C" void __fastcall PointerGone(void* self, int) { CHECK(self == (char*)g_self + 0x7C || self == (char*)g_self + 0x74); Log(self == (char*)g_self + 0x7C ? 'q' : 'p'); }
extern "C" void __fastcall StringGone(void* self, int) { CHECK(self == (char*)g_self + 0x6C); Log('S'); }
extern "C" void __fastcall BaseGone(void* self, int) { CHECK(self == g_self && At<void**>(self, 0x68) == FilterTable); Log('B'); }
int main()
{
    int i; for (i = 0; i < 64; ++i) g_self[i] = 0x5A5A5A5A;
    Row(g_self, 0); CHECK(std::strcmp(g_log, "qpSB") == 0); for (i = 0; i < 64; ++i) CHECK(i == 0x68 / 4 || g_self[i] == 0x5A5A5A5A);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00741390_TEST PASS\n");
    return 0;
}
