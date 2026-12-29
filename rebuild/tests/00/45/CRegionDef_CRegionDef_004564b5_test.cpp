// Behaviour test for 0x004564B5: CRegionDef::CRegionDef()
// The base first; then two empty maps, their flags off, and no wandering-population script; every other byte stays as it was.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCRegionDef@@UAEPAXI@Z=_Unused")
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
extern "C" void* __fastcall MakeBase(void* p) { CHECK(p == g_self); Log("base"); return p; }
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=@MakeBase@4")
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0CRegionDef@@QAE@XZ")
int main()
{
    static unsigned char want[0x100]; memset(g_self, 0xAB, 0x100); memset(want, 0xAB, 0x100); CHECK(Function(g_self) == g_self); EXPECT("base "); CHECK(At<long>(g_self, 0) != (long)0xABABABAB && At<long>(g_self, 0) != 0); memcpy(want, g_self, 4);
    memset(want + 0x50, 0, 12); want[0x5D] = 0; memset(want + 0x60, 0, 12); want[0x6D] = 0; memset(want + 0x74, 0xFF, 4);
    CHECK(!memcmp(g_self, want, 0x100));
    printf(g_fails ? "004564b5_TEST FAIL\n" : "004564b5_TEST PASS\n");
    return g_fails ? 1 : 0;
}
