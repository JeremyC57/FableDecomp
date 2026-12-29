// Behaviour test for 0x00BFD290 CEngineWaterBackgroundSubPatch::TesselatePatch(CTesselationData&), linked with the object of the row.
// the buffers go into the data, the tessellator of the water type runs (lake, river, old, ice: +0x564; the three seas:
// +0x584; no other type), the bridge buffers and counts come back.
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

#pragma comment(linker, "/alternatename:@TesselatePatch@12=?TesselatePatch@CEngineWaterBackgroundSubPatch@@QAE_NAAVCTesselationData@@@Z")
#pragma comment(linker, "/alternatename:?TesselatePatch@CLandscapeTesselatorBase@@QAE_NPAVCTesselationData@@PAVCMovableResource@@@Z=@Tesselate@16")
#pragma comment(linker, "/alternatename:?GPWaterRenderer@NEngineInternal@@3PAVCEngineWaterRenderer@@A=_g_water")
extern "C" bool __fastcall TesselatePatch(void* self, void*, void* data);
static char g_renderer[0x5A4], g_patch[0x60], g_data[0x60]; extern "C" { void* g_water = g_renderer; }
static bool g_result;
extern "C" bool __fastcall Tesselate(void* self, void*, void* data, void* patch)
{
    CHECK(data == g_data && patch == g_patch); Log("tesselate%X ", (char*)self - g_renderer);
    CHECK(At<long>(g_data, 0x18) == 100);
    for (int i = 0; i < 4; ++i) {
        CHECK(At<long>(g_data, 0x3C + 4 * i) == 200 + i && At<long>(g_data, 0x2C + 4 * i) == 300 + i && At<long>(g_data, 0x4C + 4 * i) == 65530 + i);
        At<long>(g_data, 0x3C + 4 * i) = 500 + i; At<long>(g_data, 0x2C + 4 * i) = 600 + i; At<long>(g_data, 0x4C + 4 * i) = 0x10000 + 700 + i;
    }
    return g_result;
}
static void Run(int type, bool result, const char* expected)
{
    int i; bool runs = *expected != 0; g_result = result;
    std::memset(g_data, 0x66, sizeof g_data); std::memset(g_patch, 0x55, sizeof g_patch); At<long>(g_patch, 8) = 100; At<int>(g_patch, 0x40) = type;
    for (i = 0; i < 4; ++i) { At<long>(g_patch, 0x10 + 4 * i) = 200 + i; At<long>(g_patch, 0x20 + 4 * i) = 300 + i; At<unsigned short>(g_patch, 0x34 + 2 * i) = (unsigned short)(65530 + i); }
    CHECK(TesselatePatch(g_patch, 0, g_data) == (runs && result)); CHECKLOG(expected);
    for (i = 0; i < 4; ++i) CHECK(At<long>(g_patch, 0x10 + 4 * i) == (runs ? 500 : 200) + i && At<long>(g_patch, 0x20 + 4 * i) == (runs ? 600 : 300) + i && At<unsigned short>(g_patch, 0x34 + 2 * i) == (runs ? 700 : 65530) + i);
    CHECK(At<long>(g_patch, 8) == 100 && At<long>(g_patch, 0xC) == 0x55555555 && At<long>(g_patch, 0x30) == 0x55555555 && At<long>(g_patch, 0x3C) == 0x55555555 && At<int>(g_patch, 0x40) == type);
    CHECK(At<long>(g_data, 0x14) == 0x66666666 && At<long>(g_data, 0x28) == 0x66666666 && At<long>(g_data, 0x5C) == 0x66666666);
}
int main()
{
    static const char* const expected[10] = { "", "tesselate564 ", "tesselate564 ", "tesselate584 ", "tesselate584 ", "tesselate584 ", "tesselate564 ", "", "tesselate564 ", "" };
    for (int type = 0; type < 10; ++type) { Run(type, true, expected[type]); Run(type, false, expected[type]); }
    if (g_bad) { std::printf("00bfd290 FAIL\n"); return 1; }
    std::printf("00bfd290_TEST PASS\n");
    return 0;
}
