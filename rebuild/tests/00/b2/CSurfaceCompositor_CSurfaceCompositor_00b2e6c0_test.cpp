// Behaviour test for 0x00B2E6C0 CSurfaceCompositor::~CSurfaceCompositor(), linked with the object of the row.
// the counted render target is let go: the last user calls the delete function that the info names and frees the info. The target and
// its info are cleared, an open capture block of the states is closed, then the base class ends.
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

#pragma comment(linker, "/alternatename:@EndCompositor@4=??1CSurfaceCompositor@@UAE@XZ")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@RestoreCaptureBlock@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndBase@4")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_states")
extern "C" void __fastcall EndCompositor(void* self);
extern "C" { void* g_states = (void*)64; }
static char g_self[0x30], g_want[0x30], g_target[4];
struct CInfo { long Users; void (__fastcall* Delete)(void*); void* Data; };
extern "C" void __fastcall RestoreCaptureBlock(void* self) { CHECK(!At<bool>(g_self, 8)); CHECK(At<void*>(g_self, 0x10) == 0 && At<void*>(g_self, 0x14) == 0); Log("restore%d ", self); }
extern "C" void __fastcall EndBase(void* self) { CHECK(self == g_self); Log("base"); }
static void __fastcall DeleteTarget(void* target) { CHECK(target == g_target); CHECK(At<bool>(g_self, 8) == At<bool>(g_want, 8)); Log("delete "); }
static void Run(bool withTarget, long users, bool capture, const char* expected)
{
    CInfo* info = 0; std::memset(g_self, 0x5A, sizeof g_self);
    if (withTarget) { info = (CInfo*)std::malloc(sizeof(CInfo)); info->Users = users; info->Delete = DeleteTarget; info->Data = g_target; }
    At<bool>(g_self, 8) = capture; At<void*>(g_self, 0x10) = g_target; At<CInfo*>(g_self, 0x14) = info; std::memcpy(g_want, g_self, sizeof g_self);
    EndCompositor(g_self); CHECKLOG(expected);
    if (withTarget && users > 1) { CHECK(info->Users == users - 1 && info->Delete == DeleteTarget && info->Data == g_target); std::free(info); }
    At<bool>(g_want, 8) = false; At<void*>(g_want, 0x10) = 0; At<void*>(g_want, 0x14) = 0; CHECK(std::memcmp(g_self, g_want, sizeof g_self) == 0);
}
int main()
{
    Run(false, 0, false, "base"); Run(false, 0, true, "restore64 base"); Run(true, 1, false, "delete base"); Run(true, 1, true, "delete restore64 base");
    Run(true, 2, true, "restore64 base"); Run(true, 7, false, "base");
    if (g_bad) { std::printf("00b2e6c0 FAIL\n"); return 1; }
    std::printf("00b2e6c0_TEST PASS\n");
    return 0;
}
