// Behaviour test for 0x004A9260 the deleting destructor of CGameNavigatorManagerExternalInterface, linked with the row's object: the class table of the base interface is set; the memory goes only when bit 0 of the
// flags is set; the object comes back and nothing else in it changes.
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
#pragma comment(linker, "/alternatename:?Clone@CGameNavigatorManagerExternalInterface@@UBEPAVCNavigatorManagerExternalInterface@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetNavigationInformation@CGameNavigatorManagerExternalInterface@@UBEXABVC2DBoxF@@AAVCNavigationAreaUpdate@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CSkeletalMorphResourceManager@@QAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingleton@VCSkeletalMorphResourceManager@@@@0V?$CCountedPointer@VCSkeletalMorphResourceManager@@@@A=_UnusedSlot")
#pragma comment(linker, "/alternatename:?PreloadBoneConfigs@CSkeletalMorphResourceManager@@QAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Initialise@NSpeechGainManager@@YIXABVCWorld@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetInput@CManager@NUISystem@@QAEXW4EInputType@12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GFGetSystemManager@@YIPAVCSystemManager@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetMeshBank@CManager@NUISystem@@QAEXV?$CCountedPointer@VCMeshDataBank@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?StatRegisterClass@CCreatureActionBase@@SIXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?LoadAnimationEvents@NAnimationEvents@@YIX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InitialiseManagers@NAnimationEvents@@YIXABVCMeshDataBank@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetGraphicBank@NParticleEngine@@YIXABVCGraphicDataBank@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetMeshBank@NParticleEngine@@YIXABVCMeshDataBank@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InitMeshBank@CWorld@@IAE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CGameCameraBase@@QAE@AAVCWorld@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CScriptConversationManager@@QAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0COpinionReactionManager@@QAE@ABVCWorld@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CBulletTimeManager@@QAE@AAVCWorld@@AAVCPlayerManager@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CGameCameraManager@@QAE@ABVCWorld@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CThingSearchTools@@QAE@AAVCThingManager@@AAVCWorldMap@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CMessageEventManager@@QAE@ABVCWorld@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InitThingManager@CWorld@@IAE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Init@CCombatManager@@QAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CCombatManager@@QAE@AAVCWorld@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Initialise@NGlobalConsole@@YIXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CFactionManager@@QAE@ABVCWorld@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?NAVIGATOR_TYPE_FLYER@@3KB=_UnusedSlot")
#pragma comment(linker, "/alternatename:?NAVIGATOR_TYPE_A_STAR@@3KB=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CNavigatorManager@@QAE@KPAKABVCNavigatorManagerExternalInterface@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CEnvironment@@QAE@ABVCGameDefinitionManager@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CGameTimeManager@@QAE@AAVCMainGameComponent@@AAVCWorld@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CWorldMap@@QAE@ABVCMainGameComponent@@AAVCWorld@@ABVC2DBoxI@@K@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?StartProfile@NProfileTimer@@YIXABVCCharString@@J@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x20];
void __cdecl operator delete(void* p) { Word(p == g_object ? "delete; " : "delete?; "); }
extern "C" void* __fastcall Delete(void* self, int, unsigned int flags); extern "C" { extern void* g_table[]; }
#pragma comment(linker, "/alternatename:@Delete@12=??_GCGameNavigatorManagerExternalInterface@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_g_table=??_7CNavigatorManagerExternalInterface@@6B@")

int main()
{
    static const unsigned int flags[4] = { 1, 0, 2, 3 };
    for (int i = 0; i < 4; ++i) {
        memset(g_object, 0x5a, sizeof g_object); g_words[0] = 0;
        Dirty(); CHECK(Delete(g_object, 0, flags[i]) == (void*)g_object);
        CHECK(strcmp(g_words, flags[i] & 1 ? "delete; " : "") == 0);
        CHECK(AT(void*, g_object, 0) == (void*)g_table);
        for (int at = 4; at < (int)sizeof g_object; ++at) CHECK(g_object[at] == 0x5a);
    }
    puts("004a9260_TEST PASS");
    return 0;
}
