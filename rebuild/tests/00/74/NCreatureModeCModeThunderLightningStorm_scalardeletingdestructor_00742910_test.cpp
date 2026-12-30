// Behaviour test for 0x00742910 the deleting destructor of NCreatureMode::CModeThunderLightningStorm, linked with the row's object: the destructor runs once on the object; the memory goes only when bit 0 of the flags is set;
// the object comes back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsHoldWeaponWithBothHands@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsAllowingPlayerSpecialMovementMoves@CModeStandBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsIdleMode@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetMovementSpeed@CModeStandBase@@UBEMABVC3DVector@@0W4EMovementType@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnActivate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeThunderLightningStorm@NCreatureMode@@UBEABVCAnimFilterBase@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeStandBase@@UAEXAAVCAnimateThing@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetType@CModeThunderLightningStorm@NCreatureMode@@UBEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CModeStandBase@@QAE@AAVCThing@@@Z=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x100];
extern "C" void __fastcall Destroy(void* self) { Word(self == g_object ? "destructor; " : "destructor?; "); }
#pragma comment(linker, "/alternatename:??1CModeThunderLightningStorm@NCreatureMode@@UAE@XZ=@Destroy@4")
void __cdecl operator delete(void* p) { Word(p == g_object ? "delete; " : "delete?; "); }
extern "C" void* __fastcall Delete(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Delete@12=??_GCModeThunderLightningStorm@NCreatureMode@@UAEPAXI@Z")

int main()
{
    static const unsigned int flags[4] = { 1, 0, 2, 3 };
    for (int i = 0; i < 4; ++i) {
        memset(g_object, 0x5a, sizeof g_object); g_words[0] = 0;
        Dirty(); CHECK(Delete(g_object, 0, flags[i]) == (void*)g_object);
        CHECK(strcmp(g_words, flags[i] & 1 ? "destructor; delete; " : "destructor; ") == 0);
    }
    puts("CLandscapeBackgroundPatch_00742910_TEST PASS");
    return 0;
}
