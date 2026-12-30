// Behaviour test for 0x00A5B260: CCachedFile::Open(filename, access, flags) -- opens the file and keeps a copy of it; without the file an exception with its path
// The start values of the cached file: no buffer (+0x25), the name (+0x18), place 0 (+4), open (+0x24), the copy (+0x1C). The exception holds the type 10; its text is made and read, but not kept.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <excpt.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPosition@CDiskFileWin32@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOpen@CDiskFileWin32@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MovePosition@CDiskFileWin32@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetLength@CDiskFileWin32@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CDiskFileWin32@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z=_Unused")
extern "C" void __fastcall Function(void* self, void*, const void* filename, long access, unsigned long flags);
#pragma comment(linker, "/alternatename:@Function@20=?Open@CCachedFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z")
static unsigned char g_cached[0x30]; static long g_name, g_copy; static void* g_path; static unsigned char* g_file; static bool g_there;
static int g_alive;
static void* Make(void* self, const char* text) { char* copy = (char*)malloc(strlen(text) + 1); strcpy(copy, text); *(char**)self = copy; ++g_alive; return self; }
extern "C" void* __fastcall CopyText(void* self, void*, char* const* other) { return Make(self, *other); }
extern "C" void __fastcall DestroyText(char** self) { free(*self); *self = (char*)"destroyed"; --g_alive; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DestroyText@4")
extern "C" void* __fastcall OpenFile(void* self, void*, const void* path, long access, unsigned long flags) { CHECK(path == &g_name && access == 3 && flags == 7); g_file = (unsigned char*)self; At<long>(self, 0) = 1; Log("open"); return self; }
extern "C" void __fastcall CloseFile(void* self) { CHECK(self == g_file); Log("close"); }
extern "C" void __fastcall DestroyBase(void* self) { CHECK(self == g_file); Log("base"); }
extern "C" void __fastcall DestroyWide(void* self) { if (g_file && self == g_file + 0x18) Log("~name"); else { CHECK(self == g_path); Log("~path"); } }
#pragma comment(linker, "/alternatename:??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z=@OpenFile@20")
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=@CloseFile@4")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@DestroyBase@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DestroyWide@4")
extern "C" void* __fastcall FullPath(void* result, const void* filename) { CHECK(filename == &g_name); g_path = result; Log("full"); return result; }
extern "C" bool __fastcall Exists(const void* path) { CHECK(path == g_path); Log("exists"); return g_there; }
extern "C" void* __fastcall AssignName(void* self, void*, const void* other) { CHECK(self == g_cached + 0x18 && other == &g_name && g_cached[0x25] == 0); Log("name"); return self; }
extern "C" void* __fastcall Clone(const void* self) { CHECK(self == g_file); Log("clone"); return &g_copy; }
extern "C" void __fastcall ResetFile(void* self, void*, void* file) { CHECK(self == g_cached + 0x1C && file == &g_copy); Log("keep"); }
extern "C" void* __fastcall Narrow(const void* self, void*, void* result) { CHECK(self == g_path); return Make(result, "C:/X.BIG"); }
extern "C" void* __fastcall FromText(void* self, void*, const char* text, long length) { CHECK(length == -1); return Make(self, text); }
extern "C" void* __fastcall AddString(void* result, char* const* left, char* const* right) { char text[200]; strcpy(text, *left); strcat(text, *right); return Make(result, text); }
extern "C" const char* __fastcall AsText(char* const* self) { Log(*self); return "kept text"; }
#pragma comment(linker, "/alternatename:?ConvertPathToFullPath@CAFile@@SI?AVCWideString@@ABV2@@Z=@FullPath@8")
#pragma comment(linker, "/alternatename:?PathExists@CAFile@@SI_NABVCWideString@@@Z=@Exists@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@AssignName@12")
#pragma comment(linker, "/alternatename:?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ=@Clone@4")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCAFile@@@@QAEXPAVCAFile@@@Z=@ResetFile@12")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=@Narrow@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@FromText@16")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@AddString@12")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@AsText@4")
static long g_thrown;
static int Filter(const void* info) { const unsigned long* record = *(const unsigned long* const*)info; if (record[0] != 0xE06D7363) return EXCEPTION_CONTINUE_SEARCH; g_thrown = *(const long*)record[6]; return EXCEPTION_EXECUTE_HANDLER; }      // the code of a C++ exception and its second parameter, the object
int main()
{
    char* const level = Here();
    int i; memset(g_cached, 0x5A, sizeof g_cached); g_there = true; (Dirty(), Function(g_cached, 0, &g_name, 3, 7)); CHECK(Here() == level); EXPECT("full exists open name clone keep close ~name base ~path "); CHECK(!g_alive);
    for (i = 0; i < 0x30; ++i) CHECK(g_cached[i] == (i == 0x25 || (i >= 4 && i < 8) ? 0 : i == 0x24 ? 1 : 0x5A));
    memset(g_cached, 0x5A, sizeof g_cached); g_there = false; g_file = 0; bool caught = false; __try { (Dirty(), Function(g_cached, 0, &g_name, 3, 7)); } __except (Filter(GetExceptionInformation())) { caught = true; }
    CHECK(caught && g_thrown == 10); EXPECT("full exists File does not exist: C:/X.BIG "); for (i = 0; i < 0x30; ++i) CHECK(g_cached[i] == 0x5A);
    CHECK(Here() == level);
    printf(g_fails ? "00a5b260_TEST FAIL\n" : "00a5b260_TEST PASS\n");
    return g_fails ? 1 : 0;
}
