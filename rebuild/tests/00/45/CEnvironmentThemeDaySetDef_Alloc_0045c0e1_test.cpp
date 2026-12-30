// Behaviour test for 0x0045C0E1 CEnvironmentThemeDaySetDef::Alloc(), linked with the row's object: 0x6C bytes are asked for once and the default constructor runs on them (base constructor, class table, empty vector at +0x3c);
// the new object comes back. Without memory nothing is constructed and null comes back.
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
#pragma comment(linker, "/alternatename:?GetSizeofClass@CEnvironmentThemeDaySetDef@@UAEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Copy@CEnvironmentThemeDaySetDef@@UAEXPBVCDefClassBase@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Transfer@CEnvironmentThemeDaySetDef@@UAEXAAVCPersistContext@@@Z=_UnusedSlot")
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
class CParentDefClassBase { public: CParentDefClassBase(); virtual ~CParentDefClassBase(); };
static char g_def[0x80];
static void* g_memory;
void* __cdecl operator new(size_t size) { Word("new "); Number((long)size); Word("; "); return g_memory; }
CParentDefClassBase::CParentDefClassBase() { Word((char*)this == g_def ? "base; " : "base?; "); }
CParentDefClassBase::~CParentDefClassBase() { Word("destructor?; "); }
void __cdecl operator delete(void*) { Word("delete?; "); }
namespace std { struct __false_type; template <class P> void __fastcall __destroy_aux(P, P, const __false_type&); }
class CEnvironmentThemeDef;
template <> void __fastcall std::__destroy_aux<CEnvironmentThemeDef*>(CEnvironmentThemeDef*, CEnvironmentThemeDef*, const std::__false_type&) { Word("elements?; "); }
extern "C" void* __fastcall Alloc(); extern "C" { extern void* g_table[]; }
#pragma comment(linker, "/alternatename:@Alloc@0=?Alloc@CEnvironmentThemeDaySetDef@@SIPAVCDefClassBase@@XZ")
#pragma comment(linker, "/alternatename:_g_table=??_7CEnvironmentThemeDaySetDef@@6B@")

int main()
{
    memset(g_def, 0x5a, sizeof g_def); g_memory = g_def;
    Dirty(); CHECK(Alloc() == (void*)g_def);
    CHECK(strcmp(g_words, "new 108; base; ") == 0);
    CHECK(AT(void*, g_def, 0) == (void*)g_table);
    CHECK(AT(long, g_def, 0x3c) == 0 && AT(long, g_def, 0x40) == 0 && AT(long, g_def, 0x44) == 0);
    for (int at = 4; at < (int)sizeof g_def; ++at) if (at < 0x3c || at >= 0x48) CHECK(g_def[at] == 0x5a);
    g_words[0] = 0; g_memory = 0;
    Dirty(); CHECK(Alloc() == 0);
    CHECK(strcmp(g_words, "new 108; ") == 0);
    puts("0045c0e1_TEST PASS");
    return 0;
}
