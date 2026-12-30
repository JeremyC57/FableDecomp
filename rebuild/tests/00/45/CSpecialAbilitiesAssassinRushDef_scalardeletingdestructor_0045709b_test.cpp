// Behaviour test for 0x0045709B CSpecialAbilitiesAssassinRushDef's deleting destructor, linked with the row's object: the vector's buffer (+0x80) is freed when there is one, then the base destructor runs on the
// object, and only bit 0 of the flags gives the object back.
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
static void* g_freed[64]; static int g_frees = 0;
extern "C" void __cdecl free(void* p) { if (p && g_frees < 64) g_freed[g_frees++] = p; }      // records only: nothing is given back, nothing freed is read
static int FreedAt(void* p) { int at = 0, n = 0; for (int i = 0; i < g_frees; ++i) if (g_freed[i] == p) { at = i + 1; ++n; } return n == 1 ? at : n ? -1 : 0; }   // place in the order, 0 never, -1 twice
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CSpecialAbilitiesAssassinRushDef@@UAEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Copy@CSpecialAbilitiesAssassinRushDef@@UAEXPBVCDefClassBase@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Transfer@CSpecialAbilitiesAssassinRushDef@@UAEXAAVCPersistContext@@@Z=_UnusedSlot")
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
class CParentDefClassBase { public: CParentDefClassBase(const CParentDefClassBase&); virtual ~CParentDefClassBase(); };
static void* g_object[0x8c / 4]; static float* g_buffer;
CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase&) { }
CParentDefClassBase::~CParentDefClassBase() { Word((void*)this == g_object ? "base; " : "base? "); Word(FreedAt(g_buffer) == 1 ? "buffer gone; " : "buffer there; "); }
void __cdecl operator delete(void* p) { Word(p == g_object ? "delete; " : "delete? "); }
void* __cdecl operator new(size_t) { return 0; }
extern "C" void* __fastcall Destroy(void* self, int, unsigned flags);
#pragma comment(linker, "/alternatename:@Destroy@12=??_GCSpecialAbilitiesAssassinRushDef@@UAEPAXI@Z")
static void Fill(bool buffer)
{
    memset(g_object, 0x5a, sizeof g_object); g_words[0] = 0; g_frees = 0;
    g_buffer = buffer ? (float*)malloc(4 * sizeof(float)) : 0; Put(g_object, 0x80, g_buffer); Put(g_object, 0x84, g_buffer + 3); Put(g_object, 0x88, g_buffer + 4);
}

int main()
{
    Fill(true);  CHECK(Destroy(g_object, 0, 0) == g_object && strcmp(g_words, "base; buffer gone; ") == 0 && g_frees == 1);
    Fill(true);  CHECK(Destroy(g_object, 0, 1) == g_object && strcmp(g_words, "base; buffer gone; delete; ") == 0 && g_frees == 1);
    Fill(false); CHECK(Destroy(g_object, 0, 3) == g_object && strcmp(g_words, "base; buffer there; delete; ") == 0 && g_frees == 0);
    puts("CLandscapeBackgroundPatch_0045709b_TEST PASS");
    return 0;
}
