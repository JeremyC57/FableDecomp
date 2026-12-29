// Behaviour test for 0x00BAD2E0 CEnginePrimitiveManagerSprites::RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType), linked with the object of the row.
// the sprite group (manager 27 of the type table) draws the sprite with constant layout 5, clamped texture, the depth test
// of the sprite, alpha blending; no depth writing, alpha test or fog; all inside a capture block.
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

#pragma comment(linker, "/alternatename:@RenderSubPrimitive@16=?RenderSubPrimitive@CEnginePrimitiveManagerSprites@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@RestoreCaptureBlock@4")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_states")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_g_render")
#pragma comment(linker, "/alternatename:?D3DTextureUVModeTable@CRenderStateManager@@0PAKA=_g_uvModes")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_g_shader")
#pragma comment(linker, "/alternatename:?ResetWorldTransform@CShaderRenderManager@@QAEXXZ=@ResetWorld@4")
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_g_singleton")
#pragma comment(linker, "/alternatename:?SetVertexShaderConstantLayout@CShaderRenderManager@@QAEXJ@Z=@SetLayout@12")
#pragma comment(linker, "/alternatename:?RenderSingleSprite@CEnginePrimitiveManagerParticleSpriteGroup@@QAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z=@RenderSingleSprite@16")
#pragma comment(linker, "/alternatename:?UpdateGlobalLightingStates@CEngineLightingManager@@QAEXXZ=@UpdateLighting@4")
#pragma comment(linker, "/alternatename:?GPLightingManager@NEngineInternal@@3PAVCEngineLightingManager@@A=_g_lighting")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_g_types")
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
extern "C" { void* g_states = g_manager; }
extern "C" void __fastcall RestoreCaptureBlock(void* self) { CHECK(self == g_manager); Log("restore"); }
static long g_typeData[64], g_sub[8]; static unsigned char g_sprite[0x90];
extern "C" { unsigned long g_uvModes[4] = { 31, 32, 33, 34 }; void *g_shader = (void*)5, *g_lighting = (void*)6; void* g_types = g_typeData; char g_singleton[0x2000]; }
extern "C" void __fastcall ResetWorld(void* self) { Log("world%d ", self); }
extern "C" void __fastcall SetLayout(void* self, void*, long layout) { CHECK(self == g_singleton); Log("layout%d ", layout); At<long>(g_singleton, 8) = layout; }
extern "C" void __fastcall UpdateLighting(void* self) { Log("lighting%d ", self); }
extern "C" void __fastcall RenderSingleSprite(void* self, void*, void* subPrimitive, int pass) { CHECK(subPrimitive == g_sub); Log("sprite%d:%d ", self, pass); }
int main()
{
    int i;
    for (i = 0; i < 64; ++i) g_typeData[i] = 100 + i;
    g_sub[3] = (long)g_sprite;
    for (i = 0; i < 6; ++i) {
        CExpected expected[7] = { { 0x2EE4, 33 }, { 0x2F84, 33 }, { 0x2868, 1 }, { 0x2854, 0 }, { 0x28B8, 1 }, { 0x28CC, 0 }, { 0x2944, 0 } };
        expected[2].Value = i & 1; g_sprite[0x84] = (unsigned char)(i & 1 ? 0x40 : 0xBF);
        SetStates(i / 2, expected, 7, 2, 2); At<long>(g_singleton, 8) = 9;
        RenderSubPrimitive(0, 0, g_sub, 6);
        CHECKLOG("layout5 lighting6 world5 sprite131:6 world5 layout9 restore"); CheckStates(i / 2, expected, 7, __LINE__);
    }
    if (g_bad) { std::printf("00bad2e0 FAIL\n"); return 1; }
    std::printf("00bad2e0_TEST PASS\n");
    return 0;
}
