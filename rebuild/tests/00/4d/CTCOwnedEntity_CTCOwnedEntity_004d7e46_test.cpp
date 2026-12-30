// Behaviour test for 0x004D7E46 the constructor of CTCOwnedEntity: the component base with the thing, the class table, the flag at +0x0c cleared, the owner pointer at +0x0d, +0x18 and +0x1c zero, linked with the row's object.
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
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_UnusedSlot")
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
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5b, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x40]; static char g_thing[4];
static bool Untouched(int from, int to) { for (int at = from; at < to; ++at) if (g_object[at] != 0x5b) return false; return true; }
extern "C" void* __fastcall MakePointer(void* self) { Word("pointer +"); Number((char*)self - g_object); Word("; "); Put(self, 0, (void*)0x11111111); return self; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" void* __fastcall MakeBase(void* self, int, void* thing) { Word(self == g_object && thing == (void*)g_thing ? "base; " : "base?; "); Put(self, 0, (void*)0x22222222); return self; }
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=@MakeBase@12")
extern "C" const void* g_class[];
#pragma comment(linker, "/alternatename:_g_class=??_7CTCOwnedEntity@@6B@")
extern "C" const void* g_pointer[];
#pragma comment(linker, "/alternatename:_g_pointer=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" void* __fastcall Make(void* self, int, void* thing);
#pragma comment(linker, "/alternatename:@Make@12=??0CTCOwnedEntity@@QAE@AAVCThing@@@Z")

int main()
{
    memset(g_object, 0x5b, sizeof g_object); Dirty();
    CHECK(Make(g_object, 0, g_thing) == (void*)g_object);
    CHECK(strcmp(g_words, "base; pointer +13; ") == 0);
    CHECK(AT(const void*, g_object, 0) == (const void*)g_class && AT(const void*, g_object, 0xd) == (const void*)g_pointer);
    CHECK(g_object[0xc] == 0 && AT(long, g_object, 0x18) == 0 && AT(long, g_object, 0x1c) == 0);
    CHECK(Untouched(4, 0xc) && Untouched(0x11, 0x18) && Untouched(0x20, 0x40));
    puts("004d7e46_TEST PASS");
    return 0;
}
