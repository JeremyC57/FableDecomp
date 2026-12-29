// Links the row's object: the scalar deleting destructor of NCreatureMode::CModeCrouch. The strings of the animation filter (+0x20), the string at +0x1C, then the base CModeBase are destroyed, bit 0 of the flags frees the mode.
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
#pragma comment(linker, "/alternatename:@Row@12=??_GCModeCrouch@NCreatureMode@@UAEPAXI@Z")
static const void* g_self;
extern "C" void __fastcall BaseGone(void* self, int) { CHECK(self == g_self); Log("base"); }
#pragma comment(linker, "/alternatename:??1CModeBase@CTCCreatureModeManager@@UAE@XZ=@BaseGone@8")
extern "C" void __fastcall StringGone(void* self, int) { Log("string%X", (char*)self - (char*)g_self); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
void operator delete(void* p) { CHECK(p == g_self); Log("delete"); }
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterOf2Groups@@UBEPAVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:??RCAnimFilterOf2Groups@@UBE_NABVCAnimationEntry@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetCurrentGroupNames@CAnimFilterOf2Groups@@QAEXABVCCharString@@0@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?IsRemoveOnDeactivate@CModeCrouch@NCreatureMode@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsHoldWeaponWithBothHands@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsAllowingPlayerSpecialMovementMoves@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsIdleMode@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetMovementSpeed@CModeBase@CTCCreatureModeManager@@UBEMABVC3DVector@@0W4EMovementType@@@Z=_Never")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeCrouch@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnActivate@CModeCrouch@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeCrouch@NCreatureMode@@UBEABVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeBase@CTCCreatureModeManager@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeCrouch@NCreatureMode@@UAEXAAVCAnimateThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetType@CModeCrouch@NCreatureMode@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z=_Never")
int main()
{
    static unsigned int flags; static unsigned long self[64]; g_self = self;
    for (flags = 0; flags < 8; ++flags) {
        CHECK(Row(self, 0, flags) == self);
        if (flags & 1) EXPECT("string28 string24 string1C base delete "); else EXPECT("string28 string24 string1C base ");
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("AUTO_TINY_0073fe70_TEST PASS\n");
    return 0;
}
