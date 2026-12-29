// Behaviour test for 0x00BDD640 CEngineLandscapeMap: the scalar deleting destructor, linked with the object of the row.
// the destructor runs, the block is freed only when bit 0 of the flags is set, the object comes back.
// The row's function and its callees are bound by their decorated names; the callees stand here and write down their calls.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>

static int g_bad = 0; static char g_log[8192]; static int g_logLength = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void ClearLog() { g_logLength = 0; g_log[0] = 0; }
static void Log(const char* format, ...)
{
    va_list list; va_start(list, format);
    if (g_logLength < 7900) g_logLength += vsprintf(g_log + g_logLength, format, list);
    va_end(list);
}
static void CheckLog(const char* expected, int line)
{
    if (std::strcmp(g_log, expected) != 0) { ++g_bad; std::printf("line %d: calls\n  are  %s\n  want %s\n", line, g_log, expected); }
    ClearLog();
}
#define CHECKLOG(s) CheckLog(s, __LINE__)
template <class T> static T& At(void* block, int offset) { return *(T*)((char*)block + offset); }

#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCEngineLandscapeMap@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CEngineLandscapeMap@@UAE@XZ=@Destructor@4")
extern "C" void __cdecl Unused() { std::printf("a call that does not belong here\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?Verify@CMovableResource@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?CanRelocateData@CMovableResource@@UBE_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?CanRelocateData@CEngineLandscapeMap@@EBE_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?RelocateData@CEngineLandscapeMap@@EAEXJPAX0J@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CEngineTexturePalette@@QAE@PBVCGraphicDataBank@@_NK@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPEngineDef@NEngineInternal@@3PBVCEngineDef@@B=_Unused")
static bool g_logs = false;
extern "C" void* __fastcall DeletingDestructor(void* self, void*, unsigned int flags);
extern "C" void __fastcall Destructor(void* self) { Log("destructor%d ", self); }
void __cdecl operator delete(void* block) { if (g_logs) Log("free%d ", block); else std::free(block); }
int main()
{
    g_logs = true;
    CHECK(DeletingDestructor((void*)64, 0, 0) == (void*)64); CHECKLOG("destructor64 ");
    CHECK(DeletingDestructor((void*)64, 0, 1) == (void*)64); CHECKLOG("destructor64 free64 ");
    CHECK(DeletingDestructor((void*)64, 0, 2) == (void*)64); CHECKLOG("destructor64 "); CHECK(DeletingDestructor((void*)64, 0, 4) == (void*)64); CHECKLOG("destructor64 ");
    CHECK(DeletingDestructor((void*)64, 0, 0x7FFFFFFF) == (void*)64); CHECKLOG("destructor64 free64 ");
    g_logs = false;
    if (g_bad) { std::printf("00bdd640 FAIL\n"); return 1; }
    std::printf("PASS_00bdd640\n");
    return 0;
}
