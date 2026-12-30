// Behaviour test for 0x00798E70 the constructor of CTCShopKeeper: the component base with the thing, the two pointers (+0x0c, +0x14), a customer list of three empty pointers, the rest zero, then the list is emptied, linked with the row's object.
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
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCShopKeeper@@UBE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCShopKeeper@@UBE?AW4ETCInterfaceType@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnDie@CTCShopKeeper@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCShopKeeper@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCShopKeeper@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCShopKeeper@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x60]; static char g_thing[4];
static bool Untouched(int from, int to) { for (int at = from; at < to; ++at) if (g_object[at] != 0x5a) return false; return true; }
static char g_list[0x18]; static void* g_made;
extern "C" void* __fastcall MakePointer(void* self)
{
    char* at = (char*)self; if (at >= g_list && at < g_list + sizeof g_list) { Word("customer "); Number(at - g_list); }
    else if (at >= g_object && at < g_object + sizeof g_object) { Word("pointer +"); Number(at - g_object); } else { Word("model"); g_made = self; }
    Word("; "); Put(self, 0, (void*)0x11111111); return self;
}
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" void* __fastcall MakeBase(void* self, int, void* thing) { Word(self == g_object && thing == (void*)g_thing ? "base; " : "base?; "); Put(self, 0, (void*)0x22222222); return self; }
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=@MakeBase@12")
static bool g_testing = false; static char g_pool[65536]; static unsigned int g_poolAt = 0;                                // the runtime library asks for memory too, before the test begins
static void* FromPool(unsigned int n) { void* p = g_pool + g_poolAt; g_poolAt += (n + 15) & ~15; if (g_poolAt > sizeof g_pool) exit(4); return p; }
extern "C" void* __cdecl malloc(unsigned int n) { if (!g_testing) return FromPool(n); Word("memory "); Number(n); Word("; "); return g_list; }
extern "C" const void* g_class[];
#pragma comment(linker, "/alternatename:_g_class=??_7CTCShopKeeper@@6B@")
extern "C" const void* g_pointer[];
#pragma comment(linker, "/alternatename:_g_pointer=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" const void* g_creature[];
#pragma comment(linker, "/alternatename:_g_creature=??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@")
extern "C" void* __fastcall ItemOf(const void* self) { Word(self == g_made && AT(const void*, self, 0) == (const void*)g_creature ? "item of model; " : "item of?; "); return g_thing + 1; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@ItemOf@4")
extern "C" void __fastcall SetItem(void* self, int, void* item) { Word(item == g_thing + 1 ? "set " : "set? "); Number((char*)self - g_list); Word("; "); }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
extern "C" void __fastcall DropPointer(void* self) { Word(self == g_made ? "drop model; " : "drop?; "); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPointer@4")
extern "C" void __fastcall EmptyList(void* self) { Word(self == g_object && AT(long, self, 0x28) == 0 && g_object[0x42] == 0 ? "empty list; " : "empty list?; "); }
#pragma comment(linker, "/alternatename:?EmptyCustomerList@CTCShopKeeper@@QAEXXZ=@EmptyList@4")
extern "C" void* __fastcall Make(void* self, int, void* thing);
#pragma comment(linker, "/alternatename:@Make@12=??0CTCShopKeeper@@QAE@AAVCThing@@@Z")

int main()
{
    memset(g_object, 0x5a, sizeof g_object); Dirty();
    memset(g_list, 0x5a, sizeof g_list); g_testing = true;
    CHECK(Make(g_object, 0, g_thing) == (void*)g_object); g_testing = false;
    CHECK(strcmp(g_words, "base; pointer +12; pointer +20; memory 24; model; customer 0; item of model; set 0; customer 8; item of model; set 8; customer 16; item of model; set 16; drop model; empty list; ") == 0);
    CHECK(AT(const void*, g_object, 0) == (const void*)g_class && AT(const void*, g_object, 0xc) == (const void*)g_creature && AT(const void*, g_object, 0x14) == (const void*)g_pointer);
    for (int i = 0; i < 3; ++i) CHECK(AT(const void*, g_list, 8 * i) == (const void*)g_creature && AT(long, g_list, 8 * i + 4) == 0x5a5a5a5a);
    CHECK(AT(char*, g_object, 0x1c) == g_list && AT(char*, g_object, 0x20) == g_list + 24 && AT(char*, g_object, 0x24) == g_list + 24);
    CHECK(AT(long, g_object, 0x28) == 0 && g_object[0x2c] == 0 && AT(long, g_object, 0x30) == 0 && AT(long, g_object, 0x34) == 0 && AT(long, g_object, 0x38) == 0 && AT(long, g_object, 0x3c) == 0);
    CHECK(g_object[0x40] == 0 && g_object[0x41] == 0 && g_object[0x42] == 0);
    CHECK(Untouched(4, 0xc) && Untouched(0x10, 0x14) && Untouched(0x18, 0x1c) && Untouched(0x2d, 0x30) && Untouched(0x43, 0x60));
    puts("00798e70_TEST PASS");
    return 0;
}
