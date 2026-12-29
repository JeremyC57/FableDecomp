// Behaviour test for 0x00B806C0 CEngineSimulationBase::GetMaximumIterations() const, linked with the object of the row.
// the number stands in the simulation manager (+0x20).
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

#pragma comment(linker, "/alternatename:@GetMaximumIterations@4=?GetMaximumIterations@CEngineSimulationBase@@UBEJXZ")
#pragma comment(linker, "/alternatename:?GPSimulationManager@NEngineInternal@@3PAVCEngineSimulationManager@@A=_g_manager")
extern "C" long __fastcall GetMaximumIterations(const void* self);
extern "C" { void* g_manager; }
int main()
{
    long manager[16];
    for (int i = 0; i < 16; ++i) manager[i] = 100 + i;
    g_manager = manager;
    CHECK(GetMaximumIterations(0) == 108);
    if (g_bad) { std::printf("00b806c0 FAIL\n"); return 1; }
    std::printf("00b806c0_TEST PASS\n");
    return 0;
}
