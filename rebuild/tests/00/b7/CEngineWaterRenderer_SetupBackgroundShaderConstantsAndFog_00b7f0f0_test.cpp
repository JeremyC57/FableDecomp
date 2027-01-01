// Behaviour test for 0x00B7F0F0 CEngineWaterRenderer::SetupBackgroundShaderConstantsAndFog(), linked with the object of the row.
// Four bone matrices of the settings; with the better water a user constant of the bump factors, else two constants of the pixel shader that are made at the first call only; then PrepareForRender, with each update flag by itself.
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

#pragma comment(linker, "/alternatename:@Setup@4=?SetupBackgroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@RestoreCaptureBlock@4")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_states")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_g_render")
#pragma comment(linker, "/alternatename:?D3DTextureUVModeTable@CRenderStateManager@@0PAKA=_g_uvModes")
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
#pragma comment(linker, "/alternatename:?resize@?$vector@UCPreTransposedBoneMatrix@@V?$allocator@UCPreTransposedBoneMatrix@@@std@@@std@@QAEXIABUCPreTransposedBoneMatrix@@@Z=@Resize@16")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKMMMM@Z=@SetUserConstant@28")
#pragma comment(linker, "/alternatename:?SetBoneTransform@CShaderRenderManager@@QAEXKABVCMatrix3x4@@@Z=@SetBoneTransform@16")
#pragma comment(linker, "/alternatename:?RenderBackgroundList@CEngineWaterRenderer@@AAEXAAV?$CArray@PAVCEngineWaterBackgroundSubPatch@@@@M@Z=_Never")
#pragma comment(linker, "/alternatename:?GPLightingManager@NEngineInternal@@3PAVCEngineLightingManager@@A=_g_lighting")
extern "C" void __fastcall Setup(void* self);
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
static char g_manager[0x4000]; extern "C" { void* g_render = g_manager; char g_behindRender[16] = { 0 }; }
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
extern "C" { void* g_states = g_manager; }
extern "C" void __fastcall RestoreCaptureBlock(void* self) { CHECK(self == g_manager); Log("restore"); }
extern "C" { unsigned long g_uvModes[4] = { 31, 32, 33, 34 }; void* g_lighting; }
static char g_self[0x5C4], g_lightingData[0x40]; static float g_diffuse[4] = { 0.5f, 0.25f, 2.0f, 0.75f }, g_constants[8][4];
static int Part(const void* part) { return (int)((const char*)part - g_self); }
extern "C" void __fastcall ApplyVertexShader(void* self, void*, const void* shader, bool software) { CHECK(self == g_shader); Log("vs%X:%d ", Part(shader), software); }
extern "C" void __fastcall ApplyPixelShader(void* self, void*, const void* shader) { CHECK(self == g_shader); Log("ps%X ", Part(shader)); }
extern "C" void __fastcall Resize(void* self, void*, unsigned int count, const void* value) { CHECK(self == g_shaderData + 0x3DC && value != 0); Log("bones%d ", count); }
extern "C" void __fastcall SetBoneTransform(void* self, void*, unsigned long index, const void* matrix) { CHECK(self == g_shader); Log("bone%d:%X ", index, Part(matrix)); }
extern "C" void __fastcall SetUserConstant(void* self, void*, unsigned long index, float x, float y, float z, float w) { CHECK(self == g_shader); Log("user%d:%d:%d:%d:%d ", index, (int)(100 * x), (int)(100 * y), (int)(100 * z), (int)(100 * w)); }
#define BONES "bones4 bone0:504 bone1:414 bone2:474 bone3:444 "
#define HIGH BONES "user3:150:0:-75:100 "
static bool Near(float a, float b) { return a - b < 1e-6f && b - a < 1e-6f; }
static void Run(bool highEnd)
{
    std::memset(g_self, 0, sizeof g_self); At<bool>(g_self, 0x274) = highEnd; At<float>(g_self, 0x5C0) = 0.5f; At<float>(g_self, 0x2DC) = 3.0f;
    At<void*>(g_shaderData, 0x3CC) = g_constants; At<void*>(g_lightingData, 0x3C) = g_diffuse; g_lighting = g_lightingData; std::memset(g_constants, 0, sizeof g_constants);
    Setup(g_self);
}
int main()
{
    int i; SetShaders(0, true, 0); Run(true); CHECKLOG(HIGH); CHECK(At<long>(g_shaderData, 0x3D8) == 0);
    for (i = 0; i < 2; ++i) {                                         // the constants are made at the first call only
        SetShaders(0, true, 0); Run(false); CHECKLOG(BONES "PixelConstants ");
        CHECK(At<unsigned long>(g_shaderData, 0x3D8) == 2 && Near(g_constants[5][0], 0.8f) && Near(g_constants[5][1], 0.8f) && g_constants[5][2] == 0 && g_constants[5][3] == 0);
        CHECK(g_constants[6][0] == 0 && Near(g_constants[6][1], 0.1f) && Near(g_constants[6][2], 1.6f) && Near(g_constants[6][3], 0.75f) && g_constants[4][3] == 0 && g_constants[7][0] == 0);
        g_diffuse[0] = 9;                                             // red of the colour is 0
    }
    static const struct { unsigned long Flag; const char* Calls; } updates[] = {
        { 1, "PixelShader " }, { 2, "PixelConstants " }, { 4, "Presets17:32:3 Ambient " }, { 8, "Camera " }, { 0x10, "" }, { 0x20, "Bones " }, { 0x40, "" }, { 0x80, "Projection " }, { 0x100, "" }, { 0x200, "" },
        { 0x400, "LightGlobals " }, { 0x800, "" }, { 0x1000, "" }, { 0x2000, "WorldFog " }, { 0x4000, "" }, { 0x8000, "" }, { 0x10000, "" }, { 0x20000, "FogColour " },
        { 0xFFFFFFFF, "Presets17:32:3 PixelShader PixelConstants Bones WorldFog Ambient FogColour LightGlobals Projection Camera " } };
    for (i = 0; i < (int)(sizeof updates / sizeof updates[0]); ++i) {
        char expected[600]; sprintf(expected, HIGH "%s", updates[i].Calls);
        SetShaders(updates[i].Flag, true, 3); Run(true); CHECKLOG(expected);
    }
    SetShaders(0, false, 0); Run(true); CHECKLOG(HIGH "ResetWorld ");
    SetShaders(4, true, 0); Run(true); CHECKLOG(HIGH "Presets17:320:0 Ambient ");
    if (g_bad) { std::printf("00b7f0f0 FAIL\n"); return 1; }
    std::printf("00b7f0f0_TEST PASS\n");
    return 0;
}
