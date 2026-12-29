// Behaviour test for 0x00B23EC0 CEngine::SetScreenColourFilter(const CEngineColourFilterSettings&), linked with the object of the row.
// the eight floats go into the filter's Settings (+0x10), unless ForceColourFilter (+0xC) is set.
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

#pragma comment(linker, "/alternatename:@SetScreenColourFilter@12=?SetScreenColourFilter@CEngine@@UAEXABVCEngineColourFilterSettings@@@Z")
#pragma comment(linker, "/alternatename:?GPScreenEffectColourFilter@NEngineInternal@@3PAVCEngineScreenEffectColourFilter@@A=_g_filterPointer")
extern "C" void __fastcall SetScreenColourFilter(void* self, void*, const float* settings);
static long g_filter[16]; extern "C" { void* g_filterPointer = g_filter; }
int main()
{
    float settings[8]; int i;
    for (i = 0; i < 8; ++i) settings[i] = 1.5f + i;
    std::memset(g_filter, 0x55, sizeof g_filter); At<bool>(g_filter, 0xC) = true;
    SetScreenColourFilter(0, 0, settings);
    for (i = 0; i < 16; ++i) if (i != 3) CHECK(g_filter[i] == 0x55555555);
    At<bool>(g_filter, 0xC) = false;
    SetScreenColourFilter(0, 0, settings);
    for (i = 0; i < 8; ++i) CHECK(At<float>(g_filter, 0x10 + 4 * i) == 1.5f + i);
    CHECK(g_filter[2] == 0x55555555 && g_filter[12] == 0x55555555 && !At<bool>(g_filter, 0xC));
    if (g_bad) { std::printf("00b23ec0 FAIL\n"); return 1; }
    std::printf("00b23ec0_TEST PASS\n");
    return 0;
}
