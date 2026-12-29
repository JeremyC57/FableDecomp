// Behaviour test for 0x00B80940 CEngineClothSimulationMeshBase::CalculateRunState(const C3DVector&, float) const, linked with the object of the row.
// 0 (running) inside the simulation radius and the view of the camera, 1 (stopped) outside of either: the near and
// the far distance and each of the four side planes is tried on both sides.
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

#pragma comment(linker, "/alternatename:@CalculateRunState@16=?CalculateRunState@CEngineClothSimulationMeshBase@@IBE?AW4ERunState@CEngineSimulationBase@@ABVC3DVector@@M@Z")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_g_camera")
#pragma comment(linker, "/alternatename:?GPSimulationManager@NEngineInternal@@3PAVCEngineSimulationManager@@A=_g_manager")
extern "C" int __fastcall CalculateRunState(const void* self, void*, const float* position, float radius);
static float g_cameraData[0x90]; static char g_managerData[0x1080]; extern "C" { void* g_camera = g_cameraData; void* g_manager = g_managerData; }
static int State(float x, float y, float z, float radius) { float p[3]; p[0] = 10 + x; p[1] = 20 + y; p[2] = 30 + z; return CalculateRunState(0, 0, p, radius); }
int main()
{
    const int planes[4] = { 0x1E0, 0x1F0, 0x1C0, 0x1D0 }; int i, k;
    At<float>(g_cameraData, 0x54) = 10; At<float>(g_cameraData, 0x58) = 20; At<float>(g_cameraData, 0x5C) = 30;      // position
    At<float>(g_cameraData, 0x6C) = -1000; At<float>(g_cameraData, 0x70) = 1000;                                     // near, far
    At<float>(g_managerData, 0x1060) = 25; At<float>(g_managerData, 0x1068) = 4;                                      // radius 100
    CHECK(State(50, 60, 60, 1) == 0 && State(60, 60, 60, 1) == 1 && State(100, 0, 0, 1) == 1 && State(0, 99, 0, 1) == 0 && State(0, 0, 101, 1) == 1 && State(0, -101, 0, 1) == 1 && State(-99, 0, 0, 1) == 0);
    for (k = 0; k < 3; ++k) {                                         // the view direction along each axis
        for (i = 0; i < 3; ++i) At<float>(g_cameraData, 0x1B4 + 4 * i) = i == k ? 1.0f : 0.0f;
        At<float>(g_cameraData, 0x6C) = 5; At<float>(g_cameraData, 0x70) = 50;
        for (i = 0; i < 3; ++i) {
            float p[3] = { 0, 0, 0 }; p[i] = 3; int nearly = State(p[0], p[1], p[2], 1); p[i] = 4.5f; int in = State(p[0], p[1], p[2], 1);
            CHECK(nearly == 1 && in == (i == k ? 0 : 1));
            p[k] = 30; if (i != k) p[i] = 51.5f; else p[i] = 51.5f;
            CHECK(State(p[0], p[1], p[2], 1) == (i == k ? 1 : 0) && State(p[0], p[1], p[2], 2) == 0);
        }
        CHECK(State(k == 0 ? 4.f : 0, k == 1 ? 4.f : 0, k == 2 ? 4.f : 0, 1) == 0);                                   // touches the near distance
        CHECK(State(k == 0 ? 51.f : 0, k == 1 ? 51.f : 0, k == 2 ? 51.f : 0, 1) == 0);                                // and the far distance
    }
    At<float>(g_cameraData, 0x1BC) = 0; At<float>(g_cameraData, 0x6C) = -1; At<float>(g_cameraData, 0x70) = 1;
    for (int plane = 0; plane < 4; ++plane) {
        for (k = 0; k < 3; ++k) {
            At<float>(g_cameraData, planes[plane] + 4 * k) = 1;
            for (i = 0; i < 3; ++i) {
                float p[3] = { 0, 0, 0 }; p[i] = 8;
                CHECK(State(p[0], p[1], p[2], 7) == (i == k ? 1 : 0) && State(p[0], p[1], p[2], 8) == 0 && State(p[0], p[1], p[2], 9) == 0);
                p[i] = -8; CHECK(State(p[0], p[1], p[2], 1) == 0);
            }
            At<float>(g_cameraData, planes[plane] + 4 * k) = 0;
        }
    }
    if (g_bad) { std::printf("00b80940 FAIL\n"); return 1; }
    std::printf("00b80940_TEST PASS\n");
    return 0;
}
