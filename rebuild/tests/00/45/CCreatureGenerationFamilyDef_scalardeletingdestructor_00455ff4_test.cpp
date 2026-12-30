// Behaviour test for 0x00455FF4 the deleting destructor of CCreatureGenerationFamilyDef, linked with the row's object: the second vector (+0x50), the first (+0x3c) and the base go; the memory goes only when bit 0 of the flags is set;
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
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CCreatureGenerationFamilyDef@@UAEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Copy@CCreatureGenerationFamilyDef@@UAEXPBVCDefClassBase@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Transfer@CCreatureGenerationFamilyDef@@UAEXAAVCPersistContext@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsParentDef@CParentDefClassBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UAEPAVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddSubDef@CParentDefClassBase@@UAEXABVCCharString@@JJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x180];
extern "C" void __cdecl free(void* p) { Word(p == g_object + 0x100 ? "first vector; " : p == g_object + 0x140 ? "second vector; " : p ? "free?; " : ""); }   // records only
class CParentDefClassBase { public: virtual ~CParentDefClassBase(); };
CParentDefClassBase::~CParentDefClassBase() { Word((char*)this == g_object ? "base; " : "base?; "); }
extern "C" void __fastcall NoConstructor(void*) { Word("constructor?; "); }
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=@NoConstructor@4")
void __cdecl operator delete(void* p) { Word(p == g_object ? "delete; " : "delete?; "); }
extern "C" void* __fastcall Delete(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Delete@12=??_GCCreatureGenerationFamilyDef@@UAEPAXI@Z")

int main()
{
    static const unsigned int flags[4] = { 1, 0, 2, 3 };
    for (int i = 0; i < 4; ++i) {
        memset(g_object, 0x5a, sizeof g_object); g_words[0] = 0;
        for (int at = 0; at < 12; at += 4) { Put(g_object, 0x3c + at, g_object + 0x100); Put(g_object, 0x50 + at, g_object + 0x140); }
        Dirty(); CHECK(Delete(g_object, 0, flags[i]) == (void*)g_object);
        CHECK(strcmp(g_words, flags[i] & 1 ? "second vector; first vector; base; delete; " : "second vector; first vector; base; ") == 0);
    }
    puts("CLandscapeBackgroundPatch_00455ff4_TEST PASS");
    return 0;
}
