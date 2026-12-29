// Behaviour test for 0x00B50C60 CEngineWeatherRenderer::SetEffectQuality(const CEngineVideoOptionsDef&), linked with the object of the row.
// the renderer is switched on or off (+8) and gets the greatest share of weather particles (+0x12F8).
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

#pragma comment(linker, "/alternatename:@SetEffectQuality@12=?SetEffectQuality@CEngineWeatherRenderer@@QAEXABVCEngineVideoOptionsDef@@@Z")
extern "C" void __fastcall SetEffectQuality(void* self, void*, const void* definition);
int main()
{
    static unsigned char self[0x1300], definition[0x80];
    std::memset(self, 0x33, sizeof self); std::memset(definition, 0x44, sizeof definition); definition[0x71] = 1; At<float>(definition, 0x74) = 0.75f;
    SetEffectQuality(self, 0, definition);
    CHECK(self[8] == 1 && At<float>(self, 0x12F8) == 0.75f && self[7] == 0x33 && self[9] == 0x33 && self[0x12F7] == 0x33 && self[0x12FC] == 0x33);
    definition[0x71] = 0; At<float>(definition, 0x74) = 0.0f;
    SetEffectQuality(self, 0, definition);
    CHECK(self[8] == 0 && At<float>(self, 0x12F8) == 0.0f);
    if (g_bad) { std::printf("00b50c60 FAIL\n"); return 1; }
    std::printf("OK_00b50c60\n");
    return 0;
}
