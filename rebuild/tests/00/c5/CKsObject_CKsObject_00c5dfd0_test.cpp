// Behaviour test for 0x00C5DFD0: CSalFile::CSalFile()
// It links the row's own object. Expected from the code of Fable.exe: the class table goes to +0, the closed handle -1 to +4, nothing else is touched, the object comes back. The table's
// only entry is the deleting destructor of CSalFile.
#include <stdio.h>
#include <string.h>
typedef void* HANDLE; typedef unsigned long DWORD;
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=??0CSalFile@@QAE@XZ")
extern "C" int Deleting(); extern "C" void* Table[1];
#pragma comment(linker, "/alternatename:_Deleting=??_GCSalFile@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_Table=??_7CSalFile@@6B@")
extern "C" void __cdecl Unused() { CHECK(!"another function of the file"); }
#pragma comment(linker, "/alternatename:_CodaFree=_Unused")
#pragma comment(linker, "/alternatename:??1CSalKsPin@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?CreateReverbBuffer@CSalOutput@@UAE_NI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CSalOutput@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUnlock@CSalOutputKS@@UAEXPAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameLock@CSalOutputKS@@UAEPAXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameIsReady@CSalOutputKS@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?ReleaseBuffer@CSalOutputKS@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?CreateBuffer@CSalOutputKS@@UAE_NII@Z=_Unused")
#pragma comment(linker, "/alternatename:?Release@CSalOutputKS@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Create@CSalOutputKS@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CSalOutputKS@@UAE@XZ=_Unused")
void __cdecl operator delete(void*) { }                                          // only the destructors of the object use it, and the library's end
#pragma comment(lib, "kernel32.lib")
int main()
{
    for (int fill = 0; fill < 256; fill += 85)
    {
        void* object[4]; memset(object, fill, sizeof object); void* edge; memset(&edge, fill, 4);
        CHECK(Function(object + 1) == object + 1); CHECK(object[1] == (void*)Table && object[2] == (void*)-1 && object[0] == edge && object[3] == edge);
        CHECK(*(void**)object[1] == (void*)Deleting);
    }
    printf(g_fails ? "00c5dfd0_TEST FAIL\n" : "00c5dfd0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
