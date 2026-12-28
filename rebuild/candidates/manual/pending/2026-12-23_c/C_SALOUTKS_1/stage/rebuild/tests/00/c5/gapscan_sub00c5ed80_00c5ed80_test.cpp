// Behaviour test for 0x00C5ED80: CSalOutputKS::GetMinBufferSamples() const
// It links the row's own object. Expected from the code of Fable.exe: 0x200 for every object, and nothing written.
#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" unsigned int __fastcall Function(const void* object);
#pragma comment(linker, "/alternatename:@Function@4=?GetMinBufferSamples@CSalOutputKS@@UBEIXZ")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCCodaObjectBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCSalFile@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCSalEvent@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCSalThread@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCSalMutex@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCSalKsPin@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CSalKsPin@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?CreateReverbBuffer@CSalOutput@@UAE_NI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCSalOutput@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CSalOutput@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUnlock@CSalOutputKS@@UAEXPAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameLock@CSalOutputKS@@UAEPAXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameIsReady@CSalOutputKS@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?ReleaseBuffer@CSalOutputKS@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?CreateBuffer@CSalOutputKS@@UAE_NII@Z=_Unused")
#pragma comment(linker, "/alternatename:?Release@CSalOutputKS@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Create@CSalOutputKS@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CSalOutputKS@@UAE@XZ=_Unused")
extern "C" void __cdecl CodaFree(void*) { CHECK(false); }
int main()
{
    char object[0x60], copy[0x60]; for (int fill = 0; fill < 256; fill += 15) { memset(object, fill, sizeof object); memcpy(copy, object, sizeof copy); CHECK(Function(object) == 0x200); CHECK(!memcmp(object, copy, sizeof copy)); }
    printf(g_fails ? "00c5ed80_TEST FAIL\n" : "PASS_00c5ed80\n");
    return g_fails ? 1 : 0;
}
