// Behaviour test for 0x00B24500 CEngine::SmartRestoreComponentVideoMemory(), linked with the object of the row.
// the components let go of their resources and get them again, then the shadow renderer and the three effect renderers take their quality; when one refuses, one quality goes down and all begins again.
// The rounds of every case are written out by hand: shadow quality and effects quality.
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

#pragma comment(linker, "/alternatename:@SmartRestore@4=?SmartRestoreComponentVideoMemory@CEngine@@AAE?AW4ESmartRestoreComponentVideoMemoryResult@1@XZ")
#pragma comment(linker, "/alternatename:?ChangeVideoOptionShadowQuality@CEngineShadowRenderer@@QAE_NJM@Z=@ChangeShadow@16")
#pragma comment(linker, "/alternatename:?GPShadowRenderer@NEngineInternal@@3PAVCEngineShadowRenderer@@A=_g_shadow")
#pragma comment(linker, "/alternatename:?GPScreenEffectDisplacementRenderer@NEngineInternal@@3PAVCEngineScreenEffectDisplacementRenderer@@A=_g_displacement")
#pragma comment(linker, "/alternatename:?GPScreenEffectGlowRenderer@NEngineInternal@@3PAVCEngineScreenEffectGlowRenderer@@A=_g_glow")
#pragma comment(linker, "/alternatename:?GPScreenEffectRadialBlurRenderer@NEngineInternal@@3PAVCEngineScreenEffectRadialBlurRenderer@@A=_g_blur")
extern "C" int __fastcall SmartRestore(void* self);
extern "C" { void *g_shadow, *g_displacement, *g_glow, *g_blur; }
struct Object { void** Table; int Number; };
static char g_engine[0x200], g_definitions[4][0x80]; static Object g_components[3], g_renderers[4]; static Object* g_list[3];
static int g_limit[4], g_refusals[4], g_failing, g_restores;      // the highest quality that a renderer takes; how often it refuses in any case; which call of Restore fails
static int Quality(const void* definition) { for (int i = 0; i < 4; ++i) if (definition == g_definitions[i]) return i; return 9; }
static bool Take(int number, int quality) { if (g_refusals[number]) { --g_refusals[number]; return false; } return quality <= g_limit[number]; }
static void __fastcall Release(Object* self) { Log("release%d ", self->Number); }
static int __fastcall Restore(Object* self) { Log("restore%d ", self->Number); return g_restores++ == g_failing ? 0x7700 : 0x7701; }   // bool: only the low byte counts
static int __fastcall SetEffect(Object* self, void*, const void* definition) { Log("effect%d:%d ", self->Number, Quality(definition)); return Take(self->Number, Quality(definition)) ? 0x7701 : 0x7700; }
static void __fastcall Wrong(Object*) { Log("wrong "); std::printf("wrong slot\n"); std::exit(1); }
extern "C" int __fastcall ChangeShadow(void* self, void*, long size, float scale)
{
    CHECK(self == g_shadow); const int quality = (int)size - 100; CHECK(scale == 0.5f + quality); Log("shadow:%d ", quality); return Take(0, quality) ? 0x7701 : 0x7700;
}
// rounds: pairs of digits, shadow quality and effects quality. present: bit n = renderer n is there.
static void Run(int components, int failing, int present, int limits, const char* rounds, int expectedResult)
{
    static void* componentTable[20]; static void* rendererTable[20]; int i; char expected[4000]; expected[0] = 0;
    for (i = 0; i < 20; ++i) componentTable[i] = rendererTable[i] = (void*)Wrong; componentTable[11] = (void*)Release; componentTable[12] = (void*)Restore; rendererTable[13] = (void*)SetEffect;
    std::memset(g_engine, 0xCC, sizeof g_engine); std::memset(g_definitions, 0xCC, sizeof g_definitions);
    for (i = 0; i < 4; ++i) { At<long>(g_definitions[i], 0x64) = 100 + i; At<float>(g_definitions[i], 0x68) = 0.5f + i; At<void*>(g_engine, 0x120 + 4 * i) = g_definitions[i]; g_renderers[i].Table = rendererTable; g_renderers[i].Number = i; }
    for (i = 0; i < 3; ++i) { g_components[i].Table = componentTable; g_components[i].Number = i; g_list[i] = &g_components[i]; }
    At<Object**>(g_engine, 0x168) = g_list; At<Object**>(g_engine, 0x16C) = g_list + components; At<Object**>(g_engine, 0x170) = g_list + 3;
    At<long>(g_engine, 0xE8) = rounds[0] - '0'; At<long>(g_engine, 0xEC) = rounds[1] - '0';
    void* const all[4] = { &g_renderers[0], &g_renderers[1], &g_renderers[2], &g_renderers[3] };
    g_shadow = present & 1 ? all[0] : 0; g_displacement = present & 2 ? all[1] : 0; g_glow = present & 4 ? all[2] : 0; g_blur = present & 8 ? all[3] : 0; g_failing = failing; g_restores = 0;
    for (i = 0; i < 4; ++i) g_limit[i] = limits >> (4 * i) & 15, g_limit[i] = g_limit[i] == 15 ? -1 : g_limit[i];
    int restores = 0; bool failed = false;
    for (const char* round = rounds; *round && !failed; round += 2) {
        char part[40]; for (i = 0; i < components; ++i) { sprintf(part, "release%d ", i); std::strcat(expected, part); }
        for (i = 0; i < components; ++i) { sprintf(part, "restore%d ", i); std::strcat(expected, part); if (restores++ == failing) { failed = true; break; } }
        if (failed) break;
        if (present & 1) { sprintf(part, "shadow:%c ", round[0]); std::strcat(expected, part); }
        for (i = 1; i < 4; ++i) if (present >> i & 1) { sprintf(part, "effect%d:%c ", i, round[1]); std::strcat(expected, part); }
    }
    static char before[sizeof g_engine]; std::memcpy(before, g_engine, sizeof before);
    CHECK(SmartRestore(g_engine) == expectedResult); CHECKLOG(expected); CHECK(std::memcmp(before, g_engine, sizeof before) == 0);
}
int main()
{
    int i, k; static const char* const same[4][4] = { { "00", "01", "02", "03" }, { "10", "11", "12", "13" }, { "20", "21", "22", "23" }, { "30", "31", "32", "33" } };
    for (i = 0; i < 4; ++i) for (k = 0; k < 4; ++k) Run(3, -1, 15, 0x3333, same[i][k], 0);                                   // all take it
    for (i = 0; i < 16; ++i) Run(2, -1, i, 0x3333, "23", 0); Run(0, -1, 15, 0x3333, "32", 0); Run(1, -1, 0, 0xFFFF, "33", 0);     // renderers and components that are not there
    for (i = 0; i < 3; ++i) Run(3, i, 15, 0x3333, "33", 2);                                                                 // a component gets nothing back
    g_refusals[0] = 1; Run(3, 4, 15, 0x3333, "3323", 2);                                                                    // the same in the second round
    Run(2, -1, 15, 0x3331, "332313", 1); Run(2, -1, 15, 0x1113, "3323131211", 1); Run(2, -1, 15, 0x3330, "3121111000", 1);  // down to what they take
    Run(1, -1, 15, 0xFFFF, "33231312111000", 2); Run(1, -1, 15, 0xFFFF, "03020100", 2); Run(1, -1, 15, 0xFFFF, "00", 2);     // nothing is left to lower
    for (i = 0; i < 4; ++i) { Run(1, -1, 15, 0x3333 | 15 << 4 * i, "2212111000", 2); g_refusals[i] = 1; Run(1, -1, 15, 0x3333, "3323", 1); g_refusals[i] = 3; Run(1, -1, 15, 0x3333, "33231312", 1); }
    if (g_bad) { std::printf("00b24500 FAIL\n"); return 1; }
    std::printf("00b24500_TEST PASS\n");
    return 0;
}
