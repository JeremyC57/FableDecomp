// Behaviour test for 0x004773F1 CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef(const CEngineLocalDetailLayerDef&): links the row's object. The base class is copied first, then SpacingFromLayer (+0x3C, 0x00477428), then Objects (+0x48, 0x004774D6); the class has its own table.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV01@@Z=@Floats@12")
#pragma comment(linker, "/alternatename:??0?$vector@VCEngineLocalDetailObjectDef@@V?$allocator@VCEngineLocalDetailObjectDef@@@std@@@std@@QAE@ABV01@@Z=@Objects@12")
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@ABV0@@Z=@Base@12")
#pragma comment(linker, "/alternatename:??1CEngineLocalDetailLayerDef@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??_GCEngineLocalDetailLayerDef@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?AddSubDef@CParentDefClassBase@@UAEXABVCCharString@@JJ@Z=_Never")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_Never")
#pragma comment(linker, "/alternatename:?Copy@CEngineLocalDetailLayerDef@@UAEXPBVCDefClassBase@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UAEPAVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CEngineLocalDetailLayerDef@@UAEKXZ=_Never")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_Never")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsParentDef@CParentDefClassBase@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Transfer@CEngineLocalDetailLayerDef@@UAEXAAVCPersistContext@@@Z=_Never")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:@Row@12=??0CEngineLocalDetailLayerDef@@QAE@ABV0@@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static char g_self[0x60], g_other[0x60]; static int g_steps; static void* g_baseTable[2];
extern "C" void* __fastcall Base(char* self, int, const char* other) { WANT(self == g_self && other == g_other && g_steps++ == 0); At<void*>(self, 0) = g_baseTable; return self; }
extern "C" void* __fastcall Floats(char* self, int, const char* other) { WANT(self == g_self + 0x3C && other == g_other + 0x3C && g_steps++ == 1 && At<void*>(g_self, 0) != g_baseTable); At<long>(self, 0) = 5; return self; }
extern "C" void* __fastcall Objects(char* self, int, const char* other) { WANT(self == g_self + 0x48 && other == g_other + 0x48 && g_steps++ == 2); At<long>(self, 0) = 6; return self; }
extern "C" void* __fastcall Row(char* self, int, const char* other);
int main()
{
    int i; memset(g_self, 0xCD, sizeof g_self); memset(g_other, 0x11, sizeof g_other); WANT(Row(g_self, 0, g_other) == g_self && g_steps == 3); WANT(At<void*>(g_self, 0) != g_baseTable && At<long>(g_self, 0) != (long)0xCDCDCDCD && At<long>(g_self, 0x3C) == 5 && At<long>(g_self, 0x48) == 6);
    for (i = 4; i < 0x60; ++i) if (!(i >= 0x3C && i < 0x40) && !(i >= 0x48 && i < 0x4C)) WANT((unsigned char)g_self[i] == 0xCD); for (i = 0; i < 0x60; ++i) WANT(g_other[i] == 0x11);
    printf(g_bad ? "004773f1_TEST FAIL\n" : "004773f1_TEST PASS\n");
    return g_bad ? 1 : 0;
}
