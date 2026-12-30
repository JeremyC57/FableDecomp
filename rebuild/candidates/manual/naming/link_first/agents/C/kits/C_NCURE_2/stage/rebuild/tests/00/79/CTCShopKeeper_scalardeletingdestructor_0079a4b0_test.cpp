// Behaviour test for 0x0079A4B0 the deleting destructor of CTCShopKeeper with the class's destructor, linked with the row's object: the customer list (+0x1c, entries of 8 bytes), the pointers at +0x14 and +0x0c and the component base go;
// the memory goes only when bit 0 of the flags is set; the object comes back.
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
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_UnusedSlot")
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
#pragma comment(linker, "/alternatename:?EmptyCustomerList@CTCShopKeeper@@QAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x100]; static char g_first[0x40], g_second[0x40];
extern "C" void __cdecl free(void* p) { Word(p == g_first ? "list; " : p ? "free?; " : ""); }   // records only
extern "C" void __fastcall DropPointer(void* self) { Word("pointer +"); Number((char*)self - g_object); Word("; "); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPointer@4")
extern "C" void __fastcall DropBase(void* self) { Word(self == g_object ? "base; " : "base?; "); }
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@DropBase@4")
static void* __fastcall DropCustomer(char* customer, int, int flags) { Word(flags ? "customer with delete?; " : "customer "); Number(customer - g_first); Word("; "); return customer; }
static void* g_customer[1] = { (void*)DropCustomer };
void __cdecl operator delete(void* p) { Word(p == g_object ? "delete; " : "delete?; "); }
extern "C" void* __fastcall Delete(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Delete@12=??_GCTCShopKeeper@@UAEPAXI@Z")

int main()
{
    static const unsigned int flags[4] = { 1, 0, 2, 3 };
    for (int i = 0; i < 4; ++i) {
        memset(g_object, 0x5a, sizeof g_object); g_words[0] = 0;
        Put(g_object, 0x1c, g_first); Put(g_object, 0x20, g_first + 16); Put(g_first, 0, (void*)g_customer); Put(g_first, 8, (void*)g_customer);
        Dirty(); CHECK(Delete(g_object, 0, flags[i]) == (void*)g_object);
        CHECK(strcmp(g_words, flags[i] & 1 ? "customer 0; customer 8; list; pointer +20; pointer +12; base; delete; " : "customer 0; customer 8; list; pointer +20; pointer +12; base; ") == 0);
    }
    puts("CLandscapeBackgroundPatch_0079a4b0_TEST PASS");
    return 0;
}
