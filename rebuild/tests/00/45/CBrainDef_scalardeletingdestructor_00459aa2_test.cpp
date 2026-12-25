// behaviour test for 0x00459AA2: the deleting destructor of CBrainDef runs its destructor once on the right address, frees the object only
// when bit 0 of the flags is set, and returns the object.
// The test links the object of the row. The row's unit also holds the constructor and the class table, so the other functions they refer to
// get one stub; the test counts its calls, and there must be none.
#include <cstdio>
static char g_object[0x400];
static const void* g_calls[8];
static int g_count = 0, g_freed = 0, g_other = 0;
static void* g_freedObject = 0;
static void Note(const void* object, int which) { if (g_count < 8) g_calls[g_count] = (const char*)object + which * 0x10000; ++g_count; }
extern "C" void __fastcall Destroy0(void* object) { Note(object, 0); }
#pragma comment(linker, "/alternatename:??1CBrainDef@@UAE@XZ=@Destroy0@4")
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CBrainDef@@UAEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CBrainDef@@UAEXPBVCDefClassBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Transfer@CBrainDef@@UAEXAAVCPersistContext@@@Z=_Unused")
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
void __cdecl operator delete(void* object) { ++g_freed; g_freedObject = object; }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCBrainDef@@UAEPAXI@Z")


static bool Calls(int first)
{
    if (g_calls[first] != g_object) return false;
    return g_count == first + 1;
}

int main()
{
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Calls(0) || g_freed != 0) { std::printf("00459aa2_TEST FAIL without the flag\n"); return 1; }
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Calls(1) || g_freed != 0) { std::printf("00459aa2_TEST FAIL with another flag\n"); return 1; }
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Calls(2) || g_freed != 1 || g_freedObject != g_object) { std::printf("00459aa2_TEST FAIL with the flag\n"); return 1; }
    if (g_other != 0) { std::printf("00459aa2_TEST FAIL other calls %d\n", g_other); return 1; }
    std::printf("PASS_459aa2_OK\n");
    return 0;
}
