// Behaviour test for 0x00C4CEB0: the deleting destructor of PKRACMasterObject
// It links the row's own object. Expected from the code of Fable.exe: the destructor runs once; the memory is given back only when bit 0 of the flags is set; the object is returned.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, "\n"); }             // what happened, one line each
static void Want(const char* what) { strcat(g_want, what); strcat(g_want, "\n"); }
static void Expect(int line) { if (strcmp(g_log, g_want)) { if (++g_fails < 4) printf("line %d: ran\n%s   expected\n%s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// the master object: +0 sent, +4 come back, +8 failures, +C callback, +10 section (18h bytes), +28 finalised, +2C context
static char g_master[0x30]; static bool g_locked;
static void Set(unsigned sent, unsigned back, unsigned failures, bool finalised) { memset(g_master, 0xAB, sizeof g_master); At<unsigned>(g_master, 0) = sent; At<unsigned>(g_master, 4) = back; At<unsigned>(g_master, 8) = failures; At<bool>(g_master, 0x28) = finalised; }
static bool Is(unsigned sent, unsigned back, unsigned failures, bool finalised) { for (int i = 0x10; i < 0x30; ++i) if (i != 0x28 && g_master[i] != (char)0xAB) return false; return At<unsigned>(g_master, 0) == sent && At<unsigned>(g_master, 4) == back && At<unsigned>(g_master, 8) == failures && At<bool>(g_master, 0x28) == finalised; }
extern "C" void* __fastcall Function(void* object, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GPKRACMasterObject@@QAEPAXI@Z")
extern "C" void __fastcall Destroy(void* p) { CHECK(p == g_master); Log("destroy"); }
void __cdecl operator delete(void* p) { CHECK(p == g_master); Log("delete"); }
#pragma comment(linker, "/alternatename:??1PKRACMasterObject@@QAE@XZ=@Destroy@4")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CDebugBreak@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0PKCProtectionInstance@@QAE@PAVPKCCriticalSection@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1PKCProtectionInstance@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@J@Z=_Unused")
#pragma comment(linker, "/alternatename:??6CString@@QAIAAV0@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?Complete@PKRACMasterObject@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_Unused")
#pragma comment(linker, "/alternatename:?g_pfnAssertHook@@3P6IXPBD@ZA=_Unused")
int main()
{
    for (unsigned int flags = 0; flags < 6; ++flags) { CHECK(Function(g_master, 0, flags) == g_master); Want("destroy"); if (flags & 1) Want("delete"); Expect(__LINE__); }
    printf(g_fails ? "00c4ceb0_TEST FAIL\n" : "CLandscapeBackgroundPatch_00c4ceb0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
