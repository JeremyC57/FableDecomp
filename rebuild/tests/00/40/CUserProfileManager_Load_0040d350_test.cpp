// Behaviour test for 0x0040D350: CUserProfileManager::Load() -- the state of the profile (+8) comes from its file, when there is a path, a file with a right signature and it can be opened
// Every step that can fail; what was made is destroyed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPosition@CDiskFileWin32@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MovePosition@CDiskFileWin32@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetLength@CDiskFileWin32@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CDiskFileWin32@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z=_Unused")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Load@CUserProfileManager@@QAEXXZ")
static unsigned char g_manager[0x20]; static void* g_path; static unsigned char* g_file; static int g_works;
extern "C" void* __fastcall Profile(void* self, void*, void* result, const void* name, bool flag) { CHECK(self == g_manager && name == g_manager + 8 && !flag); g_path = result; *(long*)result = 0x1234; Log("profile"); return result; }
extern "C" bool __fastcall Differs(const void* self, void*, const wchar_t* text) { CHECK(self == g_path && !*text); Log("path"); return g_works > 0; }
extern "C" bool __fastcall Exists(const void* path) { CHECK(path == g_path); Log("exists"); return g_works > 1; }
extern "C" bool __fastcall Verify(const void* path) { CHECK(path == g_path); Log("verify"); return g_works > 2; }
extern "C" void __fastcall LoadState(void* self, void*, void* file) { CHECK(self == g_manager && file == g_file); Log("load"); }
#pragma comment(linker, "/alternatename:?GetProfileDir@CUserProfileManager@@QAE?AVCWideString@@ABV2@_N@Z=@Profile@20")
#pragma comment(linker, "/alternatename:??9CWideString@@QBE_NPBG@Z=@Differs@12")
#pragma comment(linker, "/alternatename:?PathExists@CAFile@@SI_NABVCWideString@@@Z=@Exists@4")
#pragma comment(linker, "/alternatename:?VerifySignature@CUserProfileManager@@SI_NABVCWideString@@@Z=@Verify@4")
#pragma comment(linker, "/alternatename:?LoadGameState@CUserProfileManager@@IAEXAAVCAFile@@@Z=@LoadState@12")
extern "C" void* __fastcall OpenFile(void* self, void*, const void* path, long access, unsigned long flags) { CHECK(path == g_path && access == 1 && flags == 2); memset(self, 0, 0x1C); ((unsigned char*)self)[0x14] = (unsigned char)(g_works > 3); g_file = (unsigned char*)self; At<long>(self, 0) = 1; Log("open"); return self; }
extern "C" void __fastcall CloseFile(void* self) { CHECK(self == g_file); Log("close"); }
extern "C" void __fastcall DestroyBase(void* self) { CHECK(self == g_file); Log("base"); }
extern "C" void __fastcall DestroyWide(void* self) { if (g_file && self == g_file + 0x18) Log("~name"); else { CHECK(self == g_path); Log("~path"); } }
#pragma comment(linker, "/alternatename:??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z=@OpenFile@20")
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=@CloseFile@4")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@DestroyBase@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DestroyWide@4")
int main()
{
    char* const level = Here();
    static const char* want[] = { "profile path ~path ", "profile path exists ~path ", "profile path exists verify ~path ", "profile path exists verify open close ~name base ~path ", "profile path exists verify open load close close ~name base ~path " };
    for (g_works = 0; g_works < 5; ++g_works) { g_file = 0; Dirty(); Function(g_manager); EXPECT(want[g_works]); }
    CHECK(Here() == level);
    printf(g_fails ? "0040d350_TEST FAIL\n" : "0040d350_TEST PASS\n");
    return g_fails ? 1 : 0;
}
