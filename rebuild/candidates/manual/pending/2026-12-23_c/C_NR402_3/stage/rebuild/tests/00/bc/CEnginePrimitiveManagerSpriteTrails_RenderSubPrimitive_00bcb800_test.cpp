// Behaviour test for 0x00BCB800 CEnginePrimitiveManagerSpriteTrails::RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType), linked with the object of the row.
// the trail is drawn with the frame of its graphic: vertex shaders on, pixel shaders off, smooth added alpha, no depth
// writing, culling or fog, clamped texture; nothing is drawn without the frame. The frame is let go, the shaders and the states come back.
// The states are tried unsaved, saved already, and with the wanted value already.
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

#pragma comment(linker, "/alternatename:@RenderSubPrimitive@16=?RenderSubPrimitive@CEnginePrimitiveManagerSpriteTrails@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@RestoreCaptureBlock@4")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_states")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_g_render")
#pragma comment(linker, "/alternatename:?D3DTextureUVModeTable@CRenderStateManager@@0PAKA=_g_uvModes")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_g_shader")
#pragma comment(linker, "/alternatename:?ResetWorldTransform@CShaderRenderManager@@QAEXXZ=@ResetWorld@4")
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_g_singleton")
#pragma comment(linker, "/alternatename:?D3DPolyCullModeTable@CRenderStateManager@@0PAKA=_g_cullModes")
#pragma comment(linker, "/alternatename:?DisableVertexShaders@CShaderRenderManager@@QAEXXZ=@VertexShadersOff@4")
#pragma comment(linker, "/alternatename:?EnableVertexShaders@CShaderRenderManager@@QAEXXZ=@VertexShadersOn@4")
#pragma comment(linker, "/alternatename:?DisablePixelShaders@CShaderRenderManager@@QAEXXZ=@PixelShadersOff@4")
#pragma comment(linker, "/alternatename:?EnablePixelShaders@CShaderRenderManager@@QAEXXZ=@PixelShadersOn@4")
#pragma comment(linker, "/alternatename:?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z=@ApplyVertexShader@16")
#pragma comment(linker, "/alternatename:?Uninitialise@CGraphicFrameData@@QAEXXZ=@UninitialiseFrame@4")
#pragma comment(linker, "/alternatename:?GetFrame@CGraphicInfo@@QBE_NAAVCGraphicFrame@@KKK@Z=@GetFrame@24")
#pragma comment(linker, "/alternatename:?RenderSpriteTrail@CEnginePrimitiveManagerSpriteTrails@@QAEXABVCEngineInternalPrimitiveSpriteTrail@@_N@Z=@RenderSpriteTrail@16")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_g_resources")
#pragma comment(linker, "/alternatename:?GPEngineStateBlocks@NEngineInternal@@3PAVCEngineStateBlocks@@A=_g_blocks")
extern "C" void __fastcall RenderSubPrimitive(void* self, void*, void* subPrimitive, int pass);
static const bool g_captures = true;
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
static void* g_deviceTable[70]; static void* g_device = g_deviceTable;
static int __stdcall SetTexture(void* device, long stage, void* texture)
{
    CHECK(device == &g_device && At<void*>(g_manager, 0x3D00 + 4 * stage) == texture); Log("texture%d:%d:%d ", stage, texture, At<long>(g_manager, 0x3CB8)); return 0;
}
static void SetDevice(long stages) { g_deviceTable[65] = (void*)SetTexture; At<void*>(g_manager, 0x3CF0) = &g_device; At<long>(g_manager, 0x3CB8) = stages; }
extern "C" { void* g_states = g_manager; }
extern "C" void __fastcall RestoreCaptureBlock(void* self) { CHECK(self == g_manager); Log("restore"); }
static bool g_logFrees = false; void __cdecl operator delete(void* block) { if (g_logFrees) Log("free%d ", At<long>(block, 0x1C)); else std::free(block); }
static char g_self[0x80], g_resourceData[0x960], g_blockData[0x40], g_bank[0x200], g_infos[3][0x2C], g_trail[0x60]; static long g_sub[8]; static void* g_blockTable[1];
extern "C" { unsigned long g_uvModes[4] = { 31, 32, 33, 34 }, g_cullModes[3] = { 71, 72, 73 }; void* g_shader = (void*)5; char g_singleton[0x2000]; void *g_resources = g_resourceData, *g_blocks = g_blockData; }
extern "C" void __fastcall ResetWorld(void* self) { Log("world%d ", self); }
extern "C" void __fastcall VertexShadersOff(void* self) { CHECK(self == g_singleton); Log("vsoff "); At<bool>(g_singleton, 0x390) = false; }
extern "C" void __fastcall VertexShadersOn(void* self) { CHECK(self == g_singleton); Log("vson "); At<bool>(g_singleton, 0x390) = true; }
extern "C" void __fastcall PixelShadersOff(void* self) { CHECK(self == g_singleton); Log("psoff "); At<bool>(g_singleton, 0x391) = false; }
extern "C" void __fastcall PixelShadersOn(void* self) { CHECK(self == g_singleton); Log("pson "); At<bool>(g_singleton, 0x391) = true; }
extern "C" void __fastcall ApplyVertexShader(void* self, void*, const void* shader, bool software) { Log("vs%d:%X:%d ", self, (const char*)shader - g_self, software); }
static void __fastcall ApplyBlock(void* self) { Log("block%X ", (char*)self - g_blockData); }
static long g_texture[1] = { 81 }; static long g_frame[8], g_count[8]; static bool g_found;
static void __fastcall DeleteTexture(void* data) { Log("delete%d ", data); }
extern "C" bool __fastcall GetFrame(void* self, void*, void* frame, unsigned long number, unsigned long mipmap, unsigned long last)
{
    CHECK(At<long>(frame, 0) == 0); Log("frame%d:%d:%d:%d ", self ? ((char*)self - g_infos[0]) / 0x2C : -1, number, mipmap, last); if (g_frame[0]) At<void*>(frame, 0) = g_frame; return g_found;
}
extern "C" void __fastcall UninitialiseFrame(void* self) { CHECK(self == g_frame); Log("uninitialise "); }
extern "C" void __fastcall RenderSpriteTrail(void* self, void*, const void* trail, bool flag) { CHECK(self == g_self && trail == g_trail); Log("trail%d ", flag); }
static const CExpected g_expected[5] = { { 0x2854, 0 }, { 0x2890, 73 }, { 0x2EE4, 33 }, { 0x2F84, 33 }, { 0x2944, 0 } };
static void Run(int mode, long stages) { SetStates(mode, g_expected, 5, 2, 2); SetDevice(stages); g_logFrees = true; RenderSubPrimitive(g_self, 0, g_sub, 6); g_logFrees = false; }
static void SetFrame(long references, unsigned char flags, void* texture, long textureReferences)
{
    std::memset(g_frame, 0, sizeof g_frame); g_frame[0] = references; At<unsigned char>(g_frame, 0x1A) = flags; g_frame[2] = (long)texture; g_frame[3] = textureReferences ? (long)g_count : 0; g_frame[7] = 1;
    g_count[0] = textureReferences; g_count[1] = (long)DeleteTexture; g_count[2] = 82; g_count[7] = 2;
}
static void SetShaders(bool vertex, bool pixel) { At<bool>(g_singleton, 0x390) = vertex; At<bool>(g_singleton, 0x391) = pixel; At<bool>(g_singleton, 0x395) = !pixel; }
#define BEGIN "vs5:C:0 block20 frame1:77:0:0 "
#define DRAW "world5 trail1 "
int main()
{
    g_sub[3] = (long)g_trail; At<long>(g_trail, 0x4C) = 1; At<long>(g_trail, 0x50) = 77; At<void*>(g_resourceData, 0x954) = g_bank; At<void*>(g_bank, 0x1E0) = g_infos[0]; At<void*>(g_bank, 0x1E4) = g_infos[2];
    g_blockTable[0] = (void*)ApplyBlock; At<void*>(g_blockData, 0x20) = g_blockTable; g_found = true;
    SetShaders(true, false); SetFrame(2, 0x10, g_texture, 1);
    Run(FRESH, 0); CHECKLOG(BEGIN "texture0:81:0 " DRAW "restore"); CheckStates(FRESH, g_expected, 5, __LINE__); CHECK(g_frame[0] == 1 && g_count[0] == 1 && At<long>(g_manager, 0x3CB8) == 1);
    Run(SAVED, 4); CHECKLOG(BEGIN "texture0:81:4 " DRAW "uninitialise delete82 free2 free1 restore"); CheckStates(SAVED, g_expected, 5, __LINE__); CHECK(g_frame[2] == 0 && g_frame[3] == 0 && At<long>(g_manager, 0x3CB8) == 4);
    SetFrame(1, 0xEF, 0, 2); Run(SAME, 4); CHECKLOG(BEGIN DRAW "free1 restore"); CheckStates(SAME, g_expected, 5, __LINE__); CHECK(g_count[0] == 1);          // no texture: nothing to select
    SetFrame(1, 0, g_texture, 0); SetShaders(false, true); Run(SAME, 4); CHECKLOG("vson psoff " BEGIN "texture0:81:4 " DRAW "free1 vsoff pson restore"); CHECK(!At<bool>(g_singleton, 0x390) && At<bool>(g_singleton, 0x391));
    g_frame[0] = 0; g_found = false; SetShaders(true, true); Run(FRESH, 4); CHECKLOG("psoff " BEGIN "pson restore"); CheckStates(FRESH, g_expected, 2, __LINE__);
    At<long>(g_trail, 0x4C) = 2; SetShaders(true, false); Run(FRESH, 4); CHECKLOG("vs5:C:0 block20 frame-1:77:0:0 restore"); CheckStates(FRESH, g_expected, 2, __LINE__);      // no such graphic
    if (g_bad) { std::printf("00bcb800 FAIL\n"); return 1; }
    std::printf("00bcb800_TEST PASS\n");
    return 0;
}
