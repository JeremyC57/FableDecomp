// Behaviour test for 0x00B52090, CEngineWeatherRenderer::ClipBoxToWeatherMaskSphere. It links the row's object.
// Three mask spheres and the sphere of the box: inside each one, outside all, and exactly on the edge, which is outside.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ToMasks@12=?ClipBoxToWeatherMaskSphere@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@@Z")
#pragma comment(linker, "/alternatename:?GetBoxBoundingSphereRadiusSquared@CEngineWeatherRenderer@@ABEMXZ=@RadiusSquared@4")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_Unexpected")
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
extern "C" int __fastcall ToMasks(const void* renderer, int, const float* pos);
static int g_bad;
static void Bad(const char* what, long a, long b) { if (g_bad++ < 12) std::printf("%s (%ld, %ld)\n", what, a, b); }
static bool Near(double a, double b, double limit) { double d = a > b ? a - b : b - a; double m = b < 0 ? -b : b; return d <= limit * (1.0 + m); }
static unsigned long g_weather[0x1328 / 4];
static int g_asked;
extern "C" float __fastcall RadiusSquared(const void* renderer) { if (renderer != g_weather) Bad("renderer", 0, 0); ++g_asked; return 4.0f; }

int main()
{
    static const float mask[3][4] = { { 0, 0, 0, 1 }, { 100, 0, 0, 5 }, { 0, 50, 0, 2 } }; for (int m = 0; m < 3; ++m) std::memcpy((char*)g_weather + 0x66c + 0x5c * m, mask[m], 16);
    static const float at[][4] = { { 2.5f, 0, 0, 1 }, { 106, 0, 0, 1 }, { 0, 54.5f, 0, 0 }, { 0, 0, 3, 0 }, { 0, 0, 2.99f, 1 }, { 0, 46.01f, 0, 1 }, { 0, 46, 0, 0 }, { 93, 0, 0, 0 }, { 93.01f, 0, 0, 1 }, { 100, 4, 5, 1 }, { 100, 5, 5, 0 }, { -2, -2, -2, 0 }, { 50, 50, 50, 0 } };
    for (int i = 0; i < (int)(sizeof at / sizeof at[0]); ++i) if (ToMasks(g_weather, 0, at[i]) != (int)at[i][3]) Bad("position", i, 0);
    if (g_asked != 13) Bad("radius asked", g_asked, 13);
    if (g_bad) { std::printf("00b52090_TEST FAIL\n"); return 1; }
    std::printf("00b52090_TEST PASS\n"); return 0;
}
