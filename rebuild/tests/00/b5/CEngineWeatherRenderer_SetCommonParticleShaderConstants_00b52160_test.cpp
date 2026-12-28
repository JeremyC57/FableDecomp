// Behaviour test for 0x00B52160, CEngineWeatherRenderer::SetCommonParticleShaderConstants. It links the row's object.
// Sixteen constants from the given index on: the span, then for each mask three columns of its transform and the two corners of its box. A second run changes the manager,
// the index and a mask during the first call: all are read again for each constant.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Common@12=?SetCommonParticleShaderConstants@CEngineWeatherRenderer@@AAEXAAJ@Z")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKMMMM@Z=@SetFloats@28")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC3DVector@@M@Z=@SetVector@20")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBoxBoundingSphereRadiusSquared@CEngineWeatherRenderer@@ABEMXZ=_Unexpected")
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
class CShaderRenderManager; namespace NEngineInternal { CShaderRenderManager* GPShaderRenderManager; }
extern "C" void __fastcall Common(void* renderer, int, long* index);
static int g_bad;
static void Bad(const char* what, long a, long b) { if (g_bad++ < 12) std::printf("%s (%ld, %ld)\n", what, a, b); }
static bool Near(double a, double b, double limit) { double d = a > b ? a - b : b - a; double m = b < 0 ? -b : b; return d <= limit * (1.0 + m); }
static unsigned long g_weather[0x1328 / 4];
static float* Setting(long offset) { return (float*)((char*)g_weather + 0x114 + offset); }
struct Constant { const void* Manager; long Index; float V[4]; };
static Constant g_constants[80]; static int g_count; static void OnConstant();
extern "C" void __fastcall SetFloats(void* manager, int, unsigned long index, float x, float y, float z, float w) { Constant c = { manager, (long)index, { x, y, z, w } }; if (g_count < 80) g_constants[g_count++] = c; OnConstant(); }
extern "C" void __fastcall SetVector(void* manager, int edx, unsigned long index, const float* v, float w) { SetFloats(manager, edx, index, v[0], v[1], v[2], w); }
static void Want(int at, long index, double x, double y, double z, double w)
{
    const Constant& c = g_constants[at]; if (at >= g_count || c.Index != index || !Near(c.V[0], x, 1e-5) || !Near(c.V[1], y, 1e-5) || !Near(c.V[2], z, 1e-5) || !Near(c.V[3], w, 1e-5)) Bad("constant", at, index);
}
static float* Mask(int m) { return (float*)((char*)g_weather + 0x66c + 0x5c * m); }      // sphere, two box corners, 4 x 3 inverse transform
static void FillMasks() { for (int m = 0; m < 3; ++m) for (int i = 4; i < 22; ++i) Mask(m)[i] = (float)(1000 * m + 10 * i + 1); }
static void WantCommon(int at, long index)
{
    const float* span = Setting(0xc0); Want(at++, index++, span[0], span[1], span[2], 8388608.0);
    for (int m = 0; m < 3; ++m) { const float* v = Mask(m); for (int c = 0; c < 3; ++c) Want(at++, index++, v[10 + c], v[13 + c], v[16 + c], v[19 + c]); Want(at++, index++, v[4], v[5], v[6], 0.0); Want(at++, index++, v[7], v[8], v[9], 0.0); }
}
static unsigned long g_managers[2]; static long g_index = 7; static bool g_live;
static void OnConstant()
{
    if (g_index != g_constants[g_count - 1].Index + 1) Bad("index counted after the call", g_index, 0);
    if (g_live && g_count == 1) { g_index += 10; NEngineInternal::GPShaderRenderManager = (CShaderRenderManager*)(g_managers + 1); Mask(0)[17] = -7.0f; }
}

int main()
{
    float* span = Setting(0xc0); span[0] = 11.0f; span[1] = -22.0f; span[2] = 33.0f; FillMasks(); NEngineInternal::GPShaderRenderManager = (CShaderRenderManager*)g_managers;
    Common(g_weather, 0, &g_index); if (g_count != 16 || g_index != 23) Bad("count, index", g_count, g_index); WantCommon(0, 7);
    for (int i = 0; i < g_count; ++i) if (g_constants[i].Manager != g_managers) Bad("manager", i, 0);
    g_live = true; g_count = 0; g_index = 7; Common(g_weather, 0, &g_index); if (g_count != 16 || g_index != 33) Bad("second run: count, index", g_count, g_index);
    for (int k = 0; k < g_count; ++k) if (g_constants[k].Index != (k ? 17 + k : 7) || g_constants[k].Manager != (k ? g_managers + 1 : g_managers)) Bad("second run", k, g_constants[k].Index);
    if (g_constants[2].V[2] != -7.0f) Bad("second run: changed mask", 0, 0);
    if (g_bad) { std::printf("00b52160_TEST FAIL\n"); return 1; }
    std::printf("00b52160_TEST PASS\n"); return 0;
}
