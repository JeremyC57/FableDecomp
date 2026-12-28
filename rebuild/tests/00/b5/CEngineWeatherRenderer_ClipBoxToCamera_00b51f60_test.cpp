// Behaviour test for 0x00B51F60, CEngineWeatherRenderer::ClipBoxToCamera. It links the row's object.
// The distance less the smallest of the three spans against the radius (equality is still near), then the camera's test with the box matrix (spans on the diagonal, the
// position in the last row); a value that is no number clips the box. The settings stay as they are.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ToCamera@16=?ClipBoxToCamera@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@M@Z")
#pragma comment(linker, "/alternatename:?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z=@ClipBox@12")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBoxBoundingSphereRadiusSquared@CEngineWeatherRenderer@@ABEMXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC3DVector@@M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKMMMM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:_malloc=_Unexpected")
#pragma comment(linker, "/alternatename:?Uninitialise@CGraphicFrameData@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?RenderRainBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GetVolumeTexture@CGraphicInfo@@QBE_NPAPAVCVolumeTexture@@K@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B=_Unexpected")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?RenderSnowBox@CEngineWeatherRenderer@@AAEXABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GPEngineEnvironment@NEngineInternal@@3PAVCEngineEnvironment@@A=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
class CEngineCamera; namespace NEngineInternal { CEngineCamera* GPCamera; }
extern "C" int __fastcall ToCamera(const void* renderer, int, const float* pos, float radius);
static int g_bad;
static void Bad(const char* what, long a, long b) { if (g_bad++ < 12) std::printf("%s (%ld, %ld)\n", what, a, b); }
static bool Near(double a, double b, double limit) { double d = a > b ? a - b : b - a; double m = b < 0 ? -b : b; return d <= limit * (1.0 + m); }
static unsigned long g_weather[0x1328 / 4];
static float* Setting(long offset) { return (float*)((char*)g_weather + 0x114 + offset); }
static unsigned long g_camera[0x228 / 4]; static float g_pos[3]; static bool g_answer; static int g_calls;
extern "C" bool __fastcall ClipBox(const void* camera, int, const float* box)
{
    const float* span = Setting(0xc0); ++g_calls; if (camera != g_camera) Bad("camera", 0, 0);
    for (int i = 0; i < 12; ++i) if (box[i] != (i > 8 ? g_pos[i - 9] : i % 4 == 0 ? span[i / 4] : 0.0f)) Bad("box matrix", i, 0);
    return g_answer;
}
static void Run(float sx, float sy, float sz, float distance, float radius, bool answer, int want, int calls)
{
    NEngineInternal::GPCamera = (CEngineCamera*)g_camera; float span[3] = { sx, sy, sz }, pos[3] = { 10.0f, 20.0f, 30.0f }, at[3] = { 10.0f + distance, 20.0f, 30.0f };
    std::memcpy(Setting(0xc0), span, sizeof span); std::memcpy(g_camera + 0x54 / 4, at, sizeof at); std::memcpy(g_pos, pos, sizeof pos); g_answer = answer; g_calls = 0;
    int got = ToCamera(g_weather, 0, pos, radius); if (got != want || g_calls != calls) Bad("answer, calls", got, g_calls);
    if (std::memcmp(Setting(0xc0), span, sizeof span)) Bad("settings changed", 0, 0);
}

int main()
{
    Run(2, 4, 6, 8, 6, true, 0, 1); Run(4, 2, 6, 8, 5.9f, true, 1, 0); Run(4, 6, 2, 8, 6, false, 1, 1); Run(2, 4, 6, 0, 0, true, 0, 1); Run(-2, 4, 6, 0, 1, true, 1, 0); Run(4, 4, 4, 7, 3, true, 0, 1);
    unsigned long bits = 0x7fc00000; float none; std::memcpy(&none, &bits, 4); Run(2, 4, 6, 8, none, true, 1, 0); Run(2, 4, none, 8, 100, true, 1, 0); Run(2, 4, 6, none, 100, true, 1, 0);
    float pos[3] = { 1.0f, 2.0f, 3.0f }, at[3] = { 3.0f, 5.0f, 9.0f }; std::memcpy(g_camera + 0x54 / 4, at, sizeof at); std::memcpy(g_pos, pos, sizeof pos); Setting(0xc0)[0] = Setting(0xc0)[1] = Setting(0xc0)[2] = 1.0f; g_answer = true;
    if (ToCamera(g_weather, 0, pos, 6.0f) != 0 || ToCamera(g_weather, 0, pos, 5.99f) != 1) Bad("seven away in three directions", 0, 0);
    if (g_bad) { std::printf("00b51f60_TEST FAIL\n"); return 1; }
    std::printf("00b51f60_TEST PASS\n"); return 0;
}
