// Behaviour test for 0x00C5EDF0: the deleting destructor of CSalOutputKS
// It links the row's own object. Expected from the code of Fable.exe: the destructor runs once; the memory is given back only when bit 0 of the flags is set; the object is returned.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* object, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCSalOutputKS@@UAEPAXI@Z")
extern "C" void __fastcall Destroy(void* p) { Say("output", p); }
#pragma comment(linker, "/alternatename:??1CSalOutputKS@@UAE@XZ=@Destroy@4")
extern "C" void __cdecl CodaFree(void* p) { Say("delete", p); }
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
#pragma comment(linker, "/alternatename:?GetMinBufferSamples@CSalOutputKS@@UBEIXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUnlock@CSalOutputKS@@UAEXPAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameLock@CSalOutputKS@@UAEPAXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameIsReady@CSalOutputKS@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?ReleaseBuffer@CSalOutputKS@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?CreateBuffer@CSalOutputKS@@UAE_NII@Z=_Unused")
#pragma comment(linker, "/alternatename:?Release@CSalOutputKS@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Create@CSalOutputKS@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z=_Unused")
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    for (unsigned int flags = 0; flags < 6; ++flags) { CHECK(Function(g_object, 0, flags) == g_object); EXPECT((flags & 1) ? "output@0 delete@0 " : "output@0 "); }
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(!g_object[i]);
    g_on = false;
    printf(g_fails ? "00c5edf0_TEST FAIL\n" : "PASS_00c5edf0\n");
    return g_fails ? 1 : 0;
}
