// Behaviour test for 0x004D7E90 the deleting destructor of CTCOwnedEntity, linked with the row's object: the owner pointer (+0x0d), then the component base are destroyed; the memory goes only when bit 0 of the flags is set;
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
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCOwnedEntity@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCOwnedEntity@@UBE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCOwnedEntity@@UBE?AW4ETCInterfaceType@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCOwnedEntity@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCOwnedEntity@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCOwnedEntity@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCOwnedEntity@@MAEXAAVCPersistContext@@_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x40];
extern "C" void __fastcall DropPointer(void* self) { Word("pointer +"); Number((char*)self - g_object); Word("; "); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPointer@4")
extern "C" void __fastcall DropBase(void* self) { Word(self == g_object ? "base; " : "base?; "); }
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@DropBase@4")
void __cdecl operator delete(void* p) { Word(p == g_object ? "delete; " : "delete?; "); }
extern "C" void* __fastcall Delete(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Delete@12=??_GCTCOwnedEntity@@UAEPAXI@Z")

int main()
{
    static const unsigned int flags[4] = { 1, 0, 2, 3 };
    for (int i = 0; i < 4; ++i) {
        memset(g_object, 0x5a, sizeof g_object); g_words[0] = 0;
        Dirty(); CHECK(Delete(g_object, 0, flags[i]) == (void*)g_object);
        CHECK(strcmp(g_words, flags[i] & 1 ? "pointer +13; base; delete; " : "pointer +13; base; ") == 0);
    }
    puts("AUTO_TINY_004d7e90_TEST PASS");
    return 0;
}
