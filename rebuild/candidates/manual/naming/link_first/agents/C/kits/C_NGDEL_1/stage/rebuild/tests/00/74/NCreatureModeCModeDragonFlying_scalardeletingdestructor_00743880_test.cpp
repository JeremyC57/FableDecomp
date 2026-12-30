// Behaviour test for 0x00743880: the deleting destructor of NCreatureMode::CModeDragonFlying ends the object's parts in the order listed below, each at its place, frees the object only when bit 0 of the
// flags is set, and returns the object. The test links the object of the row; the row's unit also writes the constructor and the class table, so the other functions
// they refer to share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
extern "C" void __fastcall Destroy0(void* object) { Note("~NCreatureMode::CModeDragonFlying", object); }
#pragma comment(linker, "/alternatename:??1CModeDragonFlying@NCreatureMode@@UAE@XZ=@Destroy0@4")
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsHoldWeaponWithBothHands@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAllowingPlayerSpecialMovementMoves@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsIdleMode@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMovementSpeed@CModeBase@CTCCreatureModeManager@@UBEMABVC3DVector@@0W4EMovementType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeBase@CTCCreatureModeManager@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnActivate@CModeBase@CTCCreatureModeManager@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeBase@CTCCreatureModeManager@@UBEABVCAnimFilterBase@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeBase@CTCCreatureModeManager@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeBase@CTCCreatureModeManager@@UAEXAAVCAnimateThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unused")
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeDragonFlyingBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeDragonFlying@NCreatureMode@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnActivate@CModeDragonFlying@NCreatureMode@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeDragonFlying@NCreatureMode@@UBEABVCAnimFilterBase@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeDragonFlying@NCreatureMode@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetType@CModeDragonFlying@NCreatureMode@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCModeDragonFlying@NCreatureMode@@UAEPAXI@Z")

static const Event kExpected[] = {
    { "~NCreatureMode::CModeDragonFlying", g_object },
};

static void Prepare()
{
    std::memset(g_object, 0, sizeof g_object);
    g_count = 0;
}

static bool Same(const Event* expected, int count, bool deleted)
{
    if (g_count != count + (deleted ? 1 : 0) || g_other != 0) return false;
    for (int i = 0; i < count; ++i)
        if (std::strcmp(g_events[i].What, expected[i].What) != 0 || (expected[i].Where != 0 && g_events[i].Where != expected[i].Where)) return false;
    return !deleted || (std::strcmp(g_events[count].What, "operator delete") == 0 && g_events[count].Where == g_object);
}

int main()
{
    const int count = sizeof kExpected / sizeof kExpected[0];
    Prepare();
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Same(kExpected, count, false)) { std::printf("00743880_TEST FAIL without the flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Same(kExpected, count, false)) { std::printf("00743880_TEST FAIL with another flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kExpected, count, true)) { std::printf("00743880_TEST FAIL with the flag\n"); return 1; }
    std::printf("CModeDragonFlying_00743880_TEST PASS\n");
    return 0;
}
