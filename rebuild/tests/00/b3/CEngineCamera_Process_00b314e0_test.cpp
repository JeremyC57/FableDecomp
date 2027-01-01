// Behaviour test for 0x00B314E0 CEngineCamera::Process: links the row's object. A running debug script takes over. Else the window comes from the console size or the game window, the angles of view turn from turns into radians, and the matrix holds the right, up and forward vectors as columns.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Normalise@4")
#pragma comment(linker, "/alternatename:?GFVBoxToABox@@YIXABVC2DBoxF@@AAV1@@Z=@Window@8")
#pragma comment(linker, "/alternatename:?GetFOVFlags@CCamera@@QBEKXZ=@Flags@4")
#pragma comment(linker, "/alternatename:?GetHorizontalFOV@CCamera@@QBEMXZ=@Horizontal@4")
#pragma comment(linker, "/alternatename:?GetVerticalFOV@CCamera@@QBEMXZ=@Vertical@4")
#pragma comment(linker, "/alternatename:?ProcessDebugScript@CEngineCamera@@AAEXXZ=@Script@4")
#pragma comment(linker, "/alternatename:?SetCameraState@CEngineCamera@@QAEXABUCEngineCameraDesc@@_N1@Z=@Set@20")
#pragma comment(linker, "/alternatename:?ZBUFFER_PARTITION_MAIN_SCENE_START@@3MB=_g_start")
#pragma comment(linker, "/alternatename:@Row@12=?Process@CEngineCamera@@QAEX_N@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
#include <math.h>
struct Description { float window[4], matrix[12], place[3], horizontal, vertical; unsigned char twoAngles, p1[3]; float nearest, farthest, start, end; unsigned char valid, p2[3]; };
extern "C" { float g_start = 0.0625f; } static char g_self[0x240]; static float g_camera[9] = { 100, 200, 300, 0, 0, 2, 0, 3, 0 }, g_gameWindow[4]; static Description g_state; static int g_sets, g_scripts, g_windows, g_normalised; static unsigned long g_flags, g_flag;
extern "C" void __fastcall Script(void* self) { WANT(self == g_self); ++g_scripts; }
extern "C" void __fastcall Window(const void* from, float* to) { WANT(from == g_gameWindow); ++g_windows; for (int i = 0; i < 4; ++i) to[i] = 50.0f + i; }
extern "C" float __fastcall Horizontal(const void* self) { WANT(self == g_camera); return 0.25f; }
extern "C" float __fastcall Vertical(const void* self) { WANT(self == g_camera); return 0.125f; }
extern "C" unsigned long __fastcall Flags(const void* self) { WANT(self == g_camera); return g_flags; }
extern "C" void* __fastcall Normalise(float* v) { float l = (float)sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); v[0] /= l; v[1] /= l; v[2] /= l; ++g_normalised; return v; }
extern "C" void __fastcall Set(void* self, int, const Description* state, unsigned long one, unsigned long flag) { WANT(self == g_self && (one & 0xff) == 1 && (flag & 0xff) == g_flag); ++g_sets; g_state = *state; }
extern "C" void __fastcall Row(void* self, int, unsigned long flag);
static bool Near(float a, float b) { return a - b < 1e-6f && b - a < 1e-6f; }
int main()
{
    At<void*>(g_self, 0xC) = g_camera; At<void*>(g_self, 0x10) = g_gameWindow; int i;
    for (int width = -1; width < 2; ++width) for (g_flags = 0; g_flags < 4; ++g_flags) for (g_flag = 0; g_flag < 2; ++g_flag) {
        At<long>(g_self, 0x200) = width * 640; At<long>(g_self, 0x204) = 480; g_self[0x218] = 1; g_sets = g_scripts = g_windows = g_normalised = 0; Row(g_self, 0, g_flag); WANT(g_scripts == 1 && g_sets == 0 && g_windows == 0);
        g_self[0x218] = 0; Row(g_self, 0, 0xCCCCCC00 | g_flag); WANT(g_scripts == 1 && g_sets == 1 && g_windows == (width < 1) && g_normalised == 3);
        static const float window[2][4] = { { 50, 51, 52, 53 }, { 0, 0, 640, 480 } }, matrix[12] = { 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0 }; for (i = 0; i < 4; ++i) WANT(g_state.window[i] == window[width > 0][i]);
        float sign = g_state.matrix[0]; WANT(sign == 1 || sign == -1); g_state.matrix[0] = 1; for (i = 0; i < 12; ++i) WANT(Near(g_state.matrix[i], matrix[i])); WANT(sign == 1);
        WANT(Near(g_state.horizontal, 1.5707964f) && Near(g_state.vertical, g_flags & 2 ? 0.7853982f : 0.0f) && g_state.twoAngles == (g_flags >> 1 & 1)); WANT(g_state.place[0] == 100 && g_state.place[1] == 200 && g_state.place[2] == 300);
        WANT(g_state.nearest == 0.1f && g_state.farthest == 4000.0f && g_state.start == 0.0625f && g_state.end == 0.99f && g_state.valid == 1);
    }
    printf(g_bad ? "00b314e0_TEST FAIL\n" : "00b314e0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
