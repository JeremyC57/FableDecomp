// Behaviour test for 0x00B24690 CEngine::SetVideoOptions(const CEngineVideoOptions&), linked with the object of the row.
// the options are copied and published, the display mode is set (again without antialiasing, then not above
// 1024x768), every part gets the definition of its quality, and the flag for the reset of the device is off meanwhile.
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

#pragma comment(linker, "/alternatename:@SetVideoOptions@12=?SetVideoOptions@CEngine@@UAE_NABVCEngineVideoOptions@@@Z")
#pragma comment(linker, "/alternatename:?SmartRestoreComponentVideoMemory@CEngine@@AAE?AW4ESmartRestoreComponentVideoMemoryResult@1@XZ=@SmartRestore@4")
#pragma comment(linker, "/alternatename:?StartNewScene@CEnginePrimitiveOcclusionManager@@QAEXXZ=@StartNewScene@4")
#pragma comment(linker, "/alternatename:?UpdateLoadingDistanceVideoOptions@CEngineLocalDetailGenerator@@QAEXABVCEngineVideoOptionsDef@@@Z=@UpdateLoadingDistance@12")
#pragma comment(linker, "/alternatename:?SetDrawDistanceQuality@CEnginePrimitiveRenderer@@QAEXW4EEngineVideoOptionQuality@@ABVCEngineVideoOptionsDef@@@Z=@SetDrawDistanceQuality@16")
#pragma comment(linker, "/alternatename:?ResizeHiresTextureMemory@CEngineResourceManager@@QAE_NJ@Z=@ResizeHiresTextureMemory@12")
#pragma comment(linker, "/alternatename:?SetEffectQuality@CEngineScreenEffectColourFilter@@QAEXABVCEngineVideoOptionsDef@@@Z=@FilterEffectQuality@12")
#pragma comment(linker, "/alternatename:?SetEffectQuality@CEngineWeatherRenderer@@QAEXABVCEngineVideoOptionsDef@@@Z=@WeatherEffectQuality@12")
#pragma comment(linker, "/alternatename:?ChangePresentationInterval@CDisplayManager@@QAEX_NJ0@Z=@ChangePresentationInterval@20")
#pragma comment(linker, "/alternatename:?SetDisplayMode@CDisplayManager@@QAE?AW4ECreateDeviceSuccess@1@ABVC2DExtentsI@@KW4ESurfaceMultisampleType@@K@Z=@SetDisplayMode@24")
#pragma comment(linker, "/alternatename:?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A=_g_occlusion")
#pragma comment(linker, "/alternatename:?GPLocalDetailGenerator@NEngineInternal@@3PAVCEngineLocalDetailGenerator@@A=_g_localDetail")
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_g_primitives")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_g_resources")
#pragma comment(linker, "/alternatename:?GPEngine@NEngineInternal@@3PAVCEngine@@A=_g_engine")
#pragma comment(linker, "/alternatename:?GPWaterRenderer@NEngineInternal@@3PAVCEngineWaterRenderer@@A=_g_water")
#pragma comment(linker, "/alternatename:?GPScreenEffectColourFilter@NEngineInternal@@3PAVCEngineScreenEffectColourFilter@@A=_g_filter")
#pragma comment(linker, "/alternatename:?GPWeatherRenderer@NEngineInternal@@3PAVCEngineWeatherRenderer@@A=_g_weather")
#pragma comment(linker, "/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_g_display")
#pragma comment(linker, "/alternatename:?GPVideoOptions@NEngineInternal@@3PBVCEngineVideoOptions@@B=_g_videoOptions")
extern "C" unsigned char __fastcall SetVideoOptions(void* self, void*, const void* options);
extern "C" { void *g_occlusion = (void*)1, *g_localDetail = (void*)2, *g_primitives = (void*)3, *g_resources = (void*)4, *g_filter = (void*)6, *g_weather = (void*)7, *g_display = (void*)8; void *g_engine, *g_water; const void* g_videoOptions; }
static char g_self[0x160], g_other[0x160], g_definitions[8][0x80]; static void* g_waterTable[16]; static void* g_waterObject = g_waterTable;
static int g_results[3], g_modes, g_restore;                         // what SetDisplayMode and the restore answer
static int Definition(const void* d) { int n = ((const char*)d - g_definitions[0]) / 0x80; CHECK(d == g_definitions[n]); return n; }
extern "C" int __fastcall SmartRestore(void* self) { CHECK(self == g_self && !At<bool>(self, 0xBD)); Log("restore "); return g_restore; }
extern "C" void __fastcall StartNewScene(void* self) { Log("scene%d ", self); }
extern "C" void __fastcall UpdateLoadingDistance(void* self, void*, const void* d) { Log("local%d:%d ", self, Definition(d)); }
extern "C" void __fastcall SetDrawDistanceQuality(void* self, void*, int quality, const void* d) { Log("distance%d:%d:%d ", self, quality, Definition(d)); }
extern "C" bool __fastcall ResizeHiresTextureMemory(void* self, void*, long size) { Log("hires%d:%d ", self, size); return false; }
extern "C" void __fastcall FilterEffectQuality(void* self, void*, const void* d) { Log("filter%d:%d ", self, Definition(d)); }
extern "C" void __fastcall WeatherEffectQuality(void* self, void*, const void* d) { Log("weather%d:%d ", self, Definition(d)); }
static bool __fastcall WaterEffectQuality(void* self, void*, const void* d) { CHECK(self == &g_waterObject); Log("water:%d ", Definition(d)); return true; }
static void __fastcall WrongSlot(void*) { std::printf("wrong virtual function\n"); std::exit(1); }
extern "C" void __fastcall ChangePresentationInterval(void* self, void*, bool immediate, long count, bool missed) { Log("interval%d:%d:%d:%d ", self, immediate, count, missed); }
extern "C" int __fastcall SetDisplayMode(void* self, void*, const long* size, unsigned long bits, int antialiasing, unsigned long rate)
{
    CHECK(!At<bool>(g_self, 0xBD) && g_videoOptions == g_self + 0xC0);
    Log("mode%d:%dx%d:%d:%d:%d ", self, size[0], size[1], bits, antialiasing, rate); return g_results[g_modes++];
}
static bool Run(long x, long y, bool sync, int first, int second, int third)
{
    static char room[0x200]; long* options = (long*)(((unsigned long)room + 0xFF) & ~0xFFul); int i;       // the low byte of the address is 0
    for (i = 0; i < 13; ++i) options[i] = 1000 + i;
    options[0] = x; options[1] = y; options[4] = 32; options[5] = 60; options[6] = 0x7F00 | (sync ? 1 : 0); options[8] = 1; options[9] = 2; options[11] = 3; options[12] = 4;
    std::memset(g_self, 0, sizeof g_self); At<bool>(g_self, 0x84) = true; At<bool>(g_self, 0xBD) = true;
    for (i = 0; i < 4; ++i) { At<void*>(g_self, 0x120 + 4 * i) = g_definitions[i]; At<void*>(g_other, 0x120 + 4 * i) = g_definitions[4 + i]; }
    for (i = 0; i < 8; ++i) At<long>(g_definitions[i], 0x3C) = 100 * i;
    for (i = 0; i < 16; ++i) g_waterTable[i] = (void*)WrongSlot;
    g_waterTable[13] = (void*)WaterEffectQuality; g_water = &g_waterObject; g_engine = g_other; g_videoOptions = 0;
    g_results[0] = first; g_results[1] = second; g_results[2] = third; g_modes = 0; ClearLog();
    unsigned char result = SetVideoOptions(g_self, 0, options); CHECK(result < 2);
    CHECK(At<unsigned char>(g_self, 0xBD) == 1 && std::memcmp(g_self + 0xC0, options, 13 * sizeof options[0]) == 0 && At<long>(g_self, 0xF4) == 0);
    return result != 0;
}
#define PARTS "weather7:3 filter6:3 water:3 hires4:600 distance3:1:5 local2:5 scene1 restore "
int main()
{
    long untouched[13] = { 5, 6 };
    g_videoOptions = 0; At<bool>(g_self, 0x84) = false;
    CHECK(!SetVideoOptions(g_self, 0, untouched)); CHECKLOG(""); CHECK(g_videoOptions == 0 && At<long>(g_self, 0xC0) == 0 && !At<bool>(g_self, 0xBD));
    g_restore = 0;
    CHECK(Run(1600, 1200, true, 2, 0, 0)); CHECKLOG("mode8:1600x1200:32:4:60 interval8:0:1:1 " PARTS);
    CHECK(Run(1600, 1200, false, 2, 0, 0)); CHECKLOG("mode8:1600x1200:32:4:60 interval8:1:1:1 " PARTS);
    CHECK(!Run(1600, 1200, true, 1, 1, 0)); CHECKLOG("mode8:1600x1200:32:4:60 mode8:1600x1200:32:0:0 interval8:0:1:1 " PARTS);
    CHECK(!Run(1600, 1200, true, 0, 2, 0)); CHECKLOG("mode8:1600x1200:32:4:60 mode8:1600x1200:32:0:0 interval8:0:1:1 " PARTS);
    CHECK(!Run(1600, 1200, true, 0, 0, 1)); CHECKLOG("mode8:1600x1200:32:4:60 mode8:1600x1200:32:0:0 mode8:1024x768:32:0:0 interval8:0:1:1 " PARTS);
    CHECK(!Run(1024, 768, true, 0, 0, 2)); CHECKLOG("mode8:1024x768:32:4:60 mode8:1024x768:32:0:0 mode8:1024x768:32:0:0 interval8:0:1:1 " PARTS);
    CHECK(!Run(1025, 769, true, 0, 0, 0)); CHECKLOG("mode8:1025x769:32:4:60 mode8:1025x769:32:0:0 mode8:1024x768:32:0:0 ");
    CHECK(!Run(800, 600, true, 0, 0, 0)); CHECKLOG("mode8:800x600:32:4:60 mode8:800x600:32:0:0 mode8:800x600:32:0:0 ");
    g_restore = 2; g_localDetail = 0;
    CHECK(!Run(800, 600, true, 2, 0, 0)); CHECKLOG("mode8:800x600:32:4:60 interval8:0:1:1 weather7:3 filter6:3 water:3 hires4:600 distance3:1:5 scene1 restore ");
    if (g_bad) { std::printf("00b24690 FAIL\n"); return 1; }
    std::printf("00b24690_TEST PASS\n");
    return 0;
}
