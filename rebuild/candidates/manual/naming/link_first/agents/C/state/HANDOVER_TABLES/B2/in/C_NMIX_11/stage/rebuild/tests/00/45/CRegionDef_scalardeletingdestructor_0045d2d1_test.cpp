// Behaviour test for 0x0045D2D1: CRegionDef: the deleting destructor
// The storages of the two maps at +0x60 and +0x50 are given back, then the base ends; the memory goes back only when bit 0 of the argument is set.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AddSubDef@CParentDefClassBase@@UAEXABVCCharString@@JJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CRegionDef@@UAEXPBVCDefClassBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UAEPAVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CRegionDef@@UAEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsParentDef@CParentDefClassBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Transfer@CRegionDef@@UAEXAAVCPersistContext@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_Unused")
static char g_self[0x100]; static char* const self = g_self;
static void* g_gone; void __cdecl operator delete(void* p) { g_gone = p; Log("delete"); }
extern "C" void __fastcall EndBase(void* p) { CHECK(p == g_self); Log("base"); }
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@EndBase@4")
static char g_block[3]; extern "C" void __cdecl free(void* p) { if (p == g_block + 1) Log("sounds"); else if (p == g_block + 2) Log("criteria"); }
extern "C" void* __fastcall Function(void* self, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCRegionDef@@UAEPAXI@Z")
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) {
        g_gone = 0; At<void*>(g_self, 0x50) = g_block + 1; At<void*>(g_self, 0x60) = g_block + 2; CHECK(Function(g_self, 0, flags) == g_self); EXPECT(flags & 1 ? "criteria sounds base delete " : "criteria sounds base "); CHECK(g_gone == (flags & 1 ? g_self : 0));
    }
    printf(g_fails ? "0045d2d1_TEST FAIL\n" : "AUTO_TINY_0045d2d1_TEST PASS\n");
    return g_fails ? 1 : 0;
}
