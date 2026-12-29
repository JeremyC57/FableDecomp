// Behaviour test for 0x00BF44A0 CEngineLandscapePatch::RenderForegroundWater(), linked with the object of the row.
// the patch's water mesh (+0x14) goes into the renderer's list of its water type: 4 reflective sea (+0x244), 5 non-reflective
// sea (+0x250), 8 ice with the bounding box of the patch (+0x220), any other (+0x1FC); no mesh, no entry.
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

#pragma comment(linker, "/alternatename:@RenderForegroundWater@4=?RenderForegroundWater@CEngineLandscapePatch@@QAEXXZ")
#pragma comment(linker, "/alternatename:?GPWaterRenderer@NEngineInternal@@3PAVCEngineWaterRenderer@@A=_g_water")
struct CVector { char *Start, *Finish, *End; };
extern "C" void __fastcall RenderForegroundWater(void* self);
static char g_renderer[0x260]; extern "C" { void* g_water = g_renderer; }
static int Count(int list, int size) { CVector& v = At<CVector>(g_renderer, list); return (v.Finish - v.Start) / size; }
int main()
{
    long patch[14], mesh[4][8]; int i, k; const int types[10] = { 4, 5, 8, 1, 0, 2, 3, 6, 7, 9 };
    for (i = 0; i < 14; ++i) patch[i] = 300 + i;
    patch[5] = 0; RenderForegroundWater(patch);
    CHECK(Count(0x1FC, 1) + Count(0x220, 1) + Count(0x244, 1) + Count(0x250, 1) == 0);
    for (k = 0; k < 6; ++k) for (i = 0; i < 4; ++i) { mesh[i][6] = 4; mesh[i][7] = types[i]; patch[5] = (long)mesh[i]; patch[8] = 1000 * k + 308; RenderForegroundWater(patch); }     // the lists grow while they are filled
    CHECK(Count(0x244, 4) == 6 && Count(0x250, 4) == 6 && Count(0x220, 28) == 6 && Count(0x1FC, 4) == 6 && Count(0x220, 1) == 168);
    for (k = 0; k < 6; ++k) {
        CHECK(((long**)At<CVector>(g_renderer, 0x244).Start)[k] == mesh[0] && ((long**)At<CVector>(g_renderer, 0x250).Start)[k] == mesh[1] && ((long**)At<CVector>(g_renderer, 0x1FC).Start)[k] == mesh[3]);
        long* entry = (long*)At<CVector>(g_renderer, 0x220).Start + 7 * k; CHECK(entry[0] == 1000 * k + 308 && entry[6] == (long)mesh[2]); for (i = 1; i < 6; ++i) CHECK(entry[i] == 308 + i);
    }
    for (k = 4; k < 10; ++k) { mesh[3][7] = types[k]; patch[5] = (long)mesh[3]; RenderForegroundWater(patch); CHECK(Count(0x1FC, 4) == k + 3); }
    CHECK(Count(0x244, 4) == 6 && Count(0x250, 4) == 6 && Count(0x220, 28) == 6);
    for (i = 0; i < 0x260; i += 4) if (i < 0x1FC || (i >= 0x208 && i < 0x220) || (i >= 0x22C && i < 0x244) || i >= 0x25C) CHECK(At<long>(g_renderer, i) == 0);
    if (g_bad) { std::printf("00bf44a0 FAIL\n"); return 1; }
    std::printf("00bf44a0_TEST PASS\n");
    return 0;
}
