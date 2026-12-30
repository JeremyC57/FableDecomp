// Behaviour test for 0x00455CAB: the deleting destructor of CEngineLocalDetailGeneratorDef ends the object's parts in the order listed below, each at its place, frees the object only when bit 0 of the
// flags is set, and returns the object. The test links the object of the row; the row's unit also writes the constructor and the class table, so the other functions
// they refer to share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
static const void*& Word(int offset) { return *(const void**)(g_object + offset); }
extern "C" void __fastcall Destroy0(void* object) { Note("~CParentDefClassBase", object); }
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@Destroy0@4")
extern "C" void __cdecl free(void* block) { Note("free", block); }   // the C library's name: the container memory comes from malloc
static char g_elements[0x100];
class CEngineLocalDetailLayerDef;
namespace std {   // the library's helper that ends the elements of a range
struct __false_type;
template <class T> void __fastcall __destroy_aux(T first, T last, const __false_type&);
template <> void __fastcall __destroy_aux(CEngineLocalDetailLayerDef* first, CEngineLocalDetailLayerDef* last, const __false_type&) { Note("elements from", first); Note("elements to", last); }
}
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CEngineLocalDetailGeneratorDef@@UAEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CEngineLocalDetailGeneratorDef@@UAEXPBVCDefClassBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Transfer@CEngineLocalDetailGeneratorDef@@UAEXAAVCPersistContext@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsParentDef@CParentDefClassBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UAEPAVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddSubDef@CParentDefClassBase@@UAEXABVCCharString@@JJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCEngineLocalDetailGeneratorDef@@UAEPAXI@Z")

static const Event kExpected[] = {
    { "elements from", g_elements },
    { "elements to", g_elements + 0x40 },
    { "free", g_elements },
    { "~CParentDefClassBase", g_object },
};
static const Event kEmpty[] = {
    { "elements from", 0 },
    { "elements to", 0 },
    { "~CParentDefClassBase", g_object },
};

static void Prepare()
{
    std::memset(g_object, 0, sizeof g_object);
    g_count = 0;
    Word(0x3c) = g_elements; Word(0x40) = g_elements + 0x40; Word(0x44) = g_elements + 0x80;   // begin, end, end of the memory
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
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Same(kExpected, count, false)) { std::printf("00455cab_TEST FAIL without the flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Same(kExpected, count, false)) { std::printf("00455cab_TEST FAIL with another flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kExpected, count, true)) { std::printf("00455cab_TEST FAIL with the flag\n"); return 1; }
    // no memory: nothing is freed
    Prepare(); std::memset(g_object, 0, sizeof g_object);
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kEmpty, sizeof kEmpty / sizeof kEmpty[0], true)) { std::printf("00455cab_TEST FAIL empty\n"); return 1; }
    std::printf("CEngineLocalDetailGeneratorDef_00455cab_TEST PASS\n");
    return 0;
}
