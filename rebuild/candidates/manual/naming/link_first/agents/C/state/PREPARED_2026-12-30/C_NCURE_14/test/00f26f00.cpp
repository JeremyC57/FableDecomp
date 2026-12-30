// Links the row's object: std::_Construct(CHeroSoulsWaveDef* at, const CHeroSoulsWaveDef& value). The definition base is copied first, then this class's vtable, the number at +0x28 and the vector at +0x2C. The two copy constructors are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
static unsigned long g_to[24], g_from[24]; static int g_bases = 0, g_vectors = 0;
extern "C" void* __fastcall BaseCopy(void* self, int, const void* from) { ++g_bases; CHECK(self == &g_to[4] && from == &g_from[4] && g_vectors == 0); std::memset(self, 0x33, 0x28); return self; }
extern "C" void* __fastcall VectorCopy(void* self, int, const void* from) { ++g_vectors; CHECK(self == &g_to[4 + 11] && from == &g_from[4 + 11] && g_bases == 1); std::memset(self, 0x44, 12); return self; }
extern "C" void __fastcall Row(void* at, const void* value);
#pragma comment(linker, "/alternatename:@Row@8=??$_Construct@VCHeroSoulsWaveDef@@V1@@std@@YIXPAVCHeroSoulsWaveDef@@ABV1@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CHeroSoulsWaveDef@@6B@")
#pragma comment(linker, "/alternatename:??0CDefClassBase@@QAE@ABV0@@Z=@BaseCopy@12")
#pragma comment(linker, "/alternatename:??0?$vector@VCHeroSoulsCreatureDef@@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@QAE@ABV01@@Z=@VectorCopy@12")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_Never")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?UnloadResource@CResource@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Never")
#pragma comment(linker, "/alternatename:??1CResource@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_Never")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CDefClassBase@@UAEXAAVCDataInputStream@@@Z=_Never")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CHeroSoulsWaveDef@@UAEKXZ=_Never")
#pragma comment(linker, "/alternatename:?Copy@CHeroSoulsWaveDef@@UAEXPBVCDefClassBase@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Transfer@CHeroSoulsWaveDef@@UAEXAAVCPersistContext@@@Z=_Never")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IsParentDef@CDefClassBase@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UAEPAVCSubDefInfo@1@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UBEPBVCSubDefInfo@1@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CDefClassBase@@UAEXABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?AddSubDef@CDefClassBase@@UAEXABVCCharString@@JJ@Z=_Never")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CDefClassBase@@UAEXVCDefString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CDefClassBase@@UBE?AVCDefString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_Never")
int main()
{
    int i; for (i = 0; i < 24; ++i) { g_to[i] = 0x5A5A5A5A; g_from[i] = 0x700 + i; }
    Row(&g_to[4], &g_from[4]); CHECK(g_bases == 1 && g_vectors == 1);
    for (i = 0; i < 24; ++i) { CHECK(g_from[i] == 0x700u + i); CHECK(g_to[i] == (i < 4 || i > 17 ? 0x5A5A5A5A : i == 4 ? (unsigned long)OwnTable : i < 14 ? 0x33333333 : i == 14 ? 0x70E : 0x44444444)); }
    Row(0, &g_from[4]); CHECK(g_bases == 1 && g_vectors == 1);                        // no place: nothing is made
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f26f00_TEST PASS\n");
    return 0;
}
