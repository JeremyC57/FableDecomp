// Behaviour test for 0x00BB8090 CEnginePrimitiveManagerParticleDecalGroup::RenderMeshDecalStencilClear(const C3DVector&, const C3DVector&), linked with the object of the row.
// the box between the two corners is drawn with 12 triangles that write only a stencil value of zero.
// The states are tried unsaved, saved already, and with the wanted value already; PrepareForRender with each update flag by itself.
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

#pragma comment(linker, "/alternatename:@RenderStencilClear@16=?RenderMeshDecalStencilClear@CEnginePrimitiveManagerParticleDecalGroup@@AAEXABVC3DVector@@0@Z")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_g_render")
#pragma comment(linker, "/alternatename:?UpdateCameraPos@CShaderRenderManager@@AAEXXZ=@UpdateCameraPos@4")
#pragma comment(linker, "/alternatename:?UpdateCombinedProjectionTransform@CShaderRenderManager@@AAEXXZ=@UpdateCombinedProjectionTransform@4")
#pragma comment(linker, "/alternatename:?UpdateLocalisedSphereMapping@CShaderRenderManager@@AAEXXZ=@UpdateLocalisedSphereMapping@4")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceLighting@CShaderRenderManager@@AAEXXZ=@UpdateWorldSpaceLighting@4")
#pragma comment(linker, "/alternatename:?UpdateLightGlobals@CShaderRenderManager@@AAEXXZ=@UpdateLightGlobals@4")
#pragma comment(linker, "/alternatename:?UpdateFogColour@CShaderRenderManager@@AAEXXZ=@UpdateFogColour@4")
#pragma comment(linker, "/alternatename:?UpdateAmbient@CShaderRenderManager@@AAEXXZ=@UpdateAmbient@4")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceFogTransform@CShaderRenderManager@@AAEXXZ=@UpdateObjectSpaceFogTransform@4")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceFogTransform@CShaderRenderManager@@AAEXXZ=@UpdateWorldSpaceFogTransform@4")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceTextureTransform@CShaderRenderManager@@AAEXXZ=@UpdateObjectSpaceTextureTransform@4")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceTextureTransform@CShaderRenderManager@@AAEXXZ=@UpdateWorldSpaceTextureTransform@4")
#pragma comment(linker, "/alternatename:?UpdateBoneTransform@CShaderRenderManager@@AAEXXZ=@UpdateBoneTransform@4")
#pragma comment(linker, "/alternatename:?UpdatePixelShaderConstants@CShaderRenderManager@@AAEXXZ=@UpdatePixelShaderConstants@4")
#pragma comment(linker, "/alternatename:?UpdatePixelShader@CShaderRenderManager@@AAEXXZ=@UpdatePixelShader@4")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceLighting@CShaderRenderManager@@AAEXK@Z=@UpdateObjectSpaceLighting@12")
#pragma comment(linker, "/alternatename:?SetVSConstants@CShaderRenderManager@@AAEXJPBXK@Z=@SetVSConstants@20")
#pragma comment(linker, "/alternatename:?ResetWorldTransform@CShaderRenderManager@@QAEXXZ=@ResetWorld@4")
#pragma comment(linker, "/alternatename:?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z=@ApplyPixelShader@12")
#pragma comment(linker, "/alternatename:?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z=@ApplyVertexShader@16")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_g_shader")
#pragma comment(linker, "/alternatename:?D3DPolyShadeModeTable@CRenderStateManager@@0PAKA=_g_shadeModes")
#pragma comment(linker, "/alternatename:?D3DStencilFuncModeTable@CRenderStateManager@@0PAKA=_g_stencilFunctions")
#pragma comment(linker, "/alternatename:?D3DStencilOperationModeTable@CRenderStateManager@@0PAKA=_g_stencilOperations")
#pragma comment(linker, "/alternatename:?DrawAsIndexedTris@CRenderManagerCore@@QAEXPBXJJPAXJ@Z=@DrawTriangles@28")
#pragma comment(linker, "/alternatename:?g_boxTriangleIndices@@3PAGA=_g_indices")
extern "C" void __fastcall RenderStencilClear(void* self, void*, const float* minimum, const float* maximum);
static const bool g_captures = false;
// The render manager: a state is five words at the offsets of CRenderStateManager::CDeviceState (+0x2818): value of the device, wanted value, blocks that saved
// it, parameter, "on the update list".
static char g_manager[0x4000]; extern "C" { void* g_render = g_manager; char g_behindRender[16] = { 0 }; }
enum { STATE_FIRST = 0x2818, STATE_SIZE = 0x14, STATE_COUNT = 231, FRESH = 0, SAVED = 1, SAME = 2 };
struct CExpected { int Offset; unsigned long Value; };
static unsigned long Old(int offset) { return 5000 + (offset - STATE_FIRST) / STATE_SIZE; }
// FRESH: no state is saved or listed; SAVED: every state is saved in this block and listed; SAME: every state has the wanted value already
static void SetStates(int mode, const CExpected* expected, int count, int stackSize, unsigned long mask)
{
    std::memset(g_manager, 0, sizeof g_manager); int i;
    for (i = 0; i < STATE_COUNT; ++i) {
        int offset = STATE_FIRST + i * STATE_SIZE;
        At<unsigned long>(g_manager, offset + 4) = Old(offset); At<long>(g_manager, offset + 8) = mode == SAVED ? 4 : 8; At<bool>(g_manager, offset + 16) = mode == SAVED;
    }
    if (mode == SAME) for (i = 0; i < count; ++i) At<unsigned long>(g_manager, expected[i].Offset + 4) = expected[i].Value;
    At<long>(g_manager, 0x2808) = stackSize; At<long>(g_manager, 0x280C) = 3; At<unsigned long>(g_manager, 0x2814) = mask;
}
static void CheckStates(int mode, const CExpected* expected, int count, int line)
{
    int i, k, bad = g_bad; const int stack = 2 + (g_captures ? 1 : 0);
    if (g_captures) CHECK(At<void*>(g_manager, 8 + 2 * 8) == g_manager + 0x3A24);
    CHECK(At<long>(g_manager, 0x2814) == 4 && At<long>(g_manager, 0x2808) == stack + (mode == FRESH ? count : 0) && At<long>(g_manager, 0x280C) == 3 + (mode == FRESH ? count : 0));
    for (i = 0; i < STATE_COUNT; ++i) {
        int offset = STATE_FIRST + i * STATE_SIZE;
        for (k = 0; k < count && expected[k].Offset != offset; ++k) { }
        bool changed = k < count && mode != SAME;
        CHECK(At<unsigned long>(g_manager, offset + 4) == (k < count ? expected[k].Value : Old(offset)) && At<long>(g_manager, offset) == 0 && At<long>(g_manager, offset + 12) == 0);
        CHECK(At<long>(g_manager, offset + 8) == (mode == SAVED ? 4 : changed ? 12 : 8) && At<bool>(g_manager, offset + 16) == (mode == SAVED || changed));
        if (g_bad != bad) { std::printf("state +0x%X, line %d, case %d\n", offset, line, mode); return; }
    }
    for (k = 0; k < count && mode == FRESH; ++k) {
        CHECK(At<void*>(g_manager, 8 + 8 * (stack + k)) == g_manager + expected[k].Offset && At<unsigned long>(g_manager, 12 + 8 * (stack + k)) == Old(expected[k].Offset));
        CHECK(At<void*>(g_manager, 0x2008 + 4 * (3 + k)) == g_manager + expected[k].Offset);
    }
}
static char g_shaderData[0x400], g_layout[0x150]; extern "C" { void* g_shader = g_shaderData; }
extern "C" void __fastcall UpdateCameraPos(void* self) { CHECK(self == g_shader); Log("Camera "); }
extern "C" void __fastcall UpdateCombinedProjectionTransform(void* self) { CHECK(self == g_shader); Log("Projection "); }
extern "C" void __fastcall UpdateLocalisedSphereMapping(void* self) { CHECK(self == g_shader); Log("Sphere "); }
extern "C" void __fastcall UpdateWorldSpaceLighting(void* self) { CHECK(self == g_shader); Log("WorldLighting "); }
extern "C" void __fastcall UpdateLightGlobals(void* self) { CHECK(self == g_shader); Log("LightGlobals "); }
extern "C" void __fastcall UpdateFogColour(void* self) { CHECK(self == g_shader); Log("FogColour "); }
extern "C" void __fastcall UpdateAmbient(void* self) { CHECK(self == g_shader); Log("Ambient "); }
extern "C" void __fastcall UpdateObjectSpaceFogTransform(void* self) { CHECK(self == g_shader); Log("ObjectFog "); }
extern "C" void __fastcall UpdateWorldSpaceFogTransform(void* self) { CHECK(self == g_shader); Log("WorldFog "); }
extern "C" void __fastcall UpdateObjectSpaceTextureTransform(void* self) { CHECK(self == g_shader); Log("ObjectTexture "); }
extern "C" void __fastcall UpdateWorldSpaceTextureTransform(void* self) { CHECK(self == g_shader); Log("WorldTexture "); }
extern "C" void __fastcall UpdateBoneTransform(void* self) { CHECK(self == g_shader); Log("Bones "); }
extern "C" void __fastcall UpdatePixelShaderConstants(void* self) { CHECK(self == g_shader); Log("PixelConstants "); }
extern "C" void __fastcall UpdatePixelShader(void* self) { CHECK(self == g_shader); Log("PixelShader "); }
extern "C" void __fastcall UpdateObjectSpaceLighting(void* self, void*, unsigned long flags) { CHECK(self == g_shader); Log("ObjectLighting%X ", flags); }
extern "C" void __fastcall SetVSConstants(void* self, void*, long offset, const void* data, unsigned long count) { CHECK(self == g_shader); Log("Presets%d:%d:%d ", offset, (int)((const char*)data - g_layout), count); }
extern "C" void __fastcall ResetWorld(void* self) { CHECK(self == g_shader); Log("ResetWorld "); }
static void SetShaders(unsigned long updates, bool identity, int presets)
{
    std::memset(g_shaderData, 0, sizeof g_shaderData); At<unsigned long>(g_shaderData, 0x3D8) = updates; At<bool>(g_shaderData, 0x1E8) = identity;
    At<void*>(g_shaderData, 4) = g_layout; At<long>(g_layout, 8) = 17; At<void*>(g_layout, 0x140) = g_layout + 0x20; At<void*>(g_layout, 0x144) = g_layout + 0x20 + 16 * presets;
}
static char g_self[0x100];
extern "C" { unsigned long g_shadeModes[2] = { 41, 42 }, g_stencilFunctions[8] = { 51, 52, 53, 54, 55, 56, 57, 58 }, g_stencilOperations[8] = { 61, 62, 63, 64, 65, 66, 67, 68 }; unsigned short g_indices[36]; }
extern "C" void __fastcall ApplyVertexShader(void* self, void*, const void* shader, bool software) { CHECK(self == g_shader); Log("vs%X:%d ", (const char*)shader - g_self, software); }
extern "C" void __fastcall ApplyPixelShader(void* self, void*, const void* shader) { CHECK(self == g_shader); Log("ps%X ", (const char*)shader - g_self); }
static const float g_minimum[3] = { 1, 2, 3 }, g_maximum[3] = { 10, 20, 30 };
extern "C" void __fastcall DrawTriangles(void* self, void*, const void* vertices, long stride, long count, void* indices, long triangles)
{
    static const float corners[8][3] = { { 1, 20, 30 }, { 10, 20, 30 }, { 1, 2, 30 }, { 10, 2, 30 }, { 1, 20, 3 }, { 10, 20, 3 }, { 1, 2, 3 }, { 10, 2, 3 } };
    CHECK(self == g_manager && indices == g_indices && std::memcmp(vertices, corners, sizeof corners) == 0); Log("draw%d:%d:%d", stride, count, triangles);
}
static const CExpected g_expected[9] = { { 0x2BC4, 62 }, { 0x2BB0, 62 }, { 0x2B9C, 62 }, { 0x2BD8, 58 }, { 0x2840, 0 }, { 0x2868, 0 }, { 0x28B8, 0 }, { 0x28CC, 0 }, { 0x2818, 41 } };
static void Run(int mode, unsigned long updates, bool identity, int presets, const char* calls)
{
    char expected[600]; sprintf(expected, "vs64:0 ps8C %sdraw12:8:12", calls);
    SetStates(mode, g_expected, 9, 2, 4); SetShaders(updates, identity, presets);
    RenderStencilClear(g_self, 0, g_minimum, g_maximum); CHECKLOG(expected); CheckStates(mode, g_expected, 9, __LINE__);
}
int main()
{
    static const struct { unsigned long Flag; const char* Calls; } updates[] = {
        { 1, "PixelShader " }, { 2, "PixelConstants " }, { 4, "Presets17:32:3 Ambient " }, { 8, "" }, { 0x10, "" }, { 0x20, "" }, { 0x40, "" }, { 0x80, "Projection " }, { 0x100, "" }, { 0x200, "" },
        { 0x400, "LightGlobals " }, { 0x800, "" }, { 0x1000, "" }, { 0x2000, "" }, { 0x4000, "" }, { 0x8000, "" }, { 0x10000, "" }, { 0x20000, "FogColour " },
        { 0xFFFFFFFF, "Presets17:32:3 PixelShader PixelConstants Ambient FogColour LightGlobals Projection " } };
    Run(FRESH, 0, true, 0, ""); Run(SAVED, 0, true, 0, ""); Run(SAME, 0, true, 0, "");
    for (int i = 0; i < (int)(sizeof updates / sizeof updates[0]); ++i) Run(SAME, updates[i].Flag, true, 3, updates[i].Calls);
    Run(FRESH, 0, false, 0, "ResetWorld "); Run(FRESH, 4, true, 0, "Presets17:320:0 Ambient ");
    if (g_bad) { std::printf("00bb8090 FAIL\n"); return 1; }
    std::printf("00bb8090_TEST PASS\n");
    return 0;
}
