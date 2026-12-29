// Behaviour test for 0x00B87680 CEngineScreenEffectDisplacementRenderer::BeginDisplacementRendering(), linked with the object of the row.
// the target and viewport in use are kept, the displacement texture becomes the target, it is cleared when it has no content yet, and red is not written.
// The state is tried unsaved, saved already, and with the wanted value already; the texture and its content there already or not.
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

#pragma comment(linker, "/alternatename:@BeginDisplacement@4=?BeginDisplacementRendering@CEngineScreenEffectDisplacementRenderer@@QAE_NXZ")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_g_render")
#pragma comment(linker, "/alternatename:?StartTextureUse@CGPUScratchBufferTextureManager@@QAEPAVCTexture@@J@Z=@StartTextureUse@12")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_g_resources")
#pragma comment(linker, "/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_g_display")
#pragma comment(linker, "/alternatename:?SetRenderTarget@CDisplayManager@@QAE_NAAVCRenderTarget@@@Z=@SetRenderTarget@12")
#pragma comment(linker, "/alternatename:??4CSurface@@QAEAAV0@ABV0@@Z=@AssignSurface@12")
#pragma comment(linker, "/alternatename:??0CRenderTarget@@QAE@AAVCSurface@@0@Z=@MakeTarget@16")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@MakeBase@4")
#pragma comment(linker, "/alternatename:?AttachTarget@CRenderTarget@@QAEXABVCSurface@@@Z=@AttachTarget@12")
#pragma comment(linker, "/alternatename:?GetSurfaceLevel@CTexture@@QBE?AVCSurface@@J@Z=@GetSurfaceLevel@16")
#pragma comment(linker, "/alternatename:?ClearRenderTarget@CRenderManager2D@@QAEXABVCRGBColour@@K@Z=@ClearTarget@16")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@UninitialiseSurface@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndBase@4")
extern "C" unsigned char __fastcall BeginDisplacement(void* self);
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
#pragma comment(linker, "/alternatename:_g_surfaceTable=??_7CSurface@@6B@")
extern "C" void* g_surfaceTable[];
// A render target is a base class (+0) and two surfaces (+4, +0x14); the second word of a surface is its number here.
static long& Number(void* target, int surface) { return At<long>(target, 8 + 0x10 * surface); }
static char g_displayData[0x210]; extern "C" { void* g_display = g_displayData; } static int g_bases; static void* g_base[8];
extern "C" void* __fastcall MakeBase(void* self) { g_base[g_bases++] = self; std::memset((char*)self + 4, 0xCC, 0x20); return self; }          // the surfaces are made after the base
extern "C" void __fastcall EndBase(void* self) { --g_bases; CHECK(g_bases >= 0 && self == g_base[g_bases]); }
extern "C" void* __fastcall MakeTarget(void* self, void*, void* first, void* second) { g_base[g_bases++] = self; At<void*>(self, 4) = At<void*>(self, 0x14) = g_surfaceTable; Number(self, 0) = At<long>(first, 4); Number(self, 1) = At<long>(second, 4); Log("target%d:%d ", Number(self, 0), Number(self, 1)); return self; }
extern "C" void* __fastcall AssignSurface(void* self, void*, const void* other) { At<long>(self, 4) = At<long>((void*)other, 4); Log("assign%d ", At<long>(self, 4)); return self; }
extern "C" void __fastcall UninitialiseSurface(void* self) { CHECK(At<void*>(self, 0) == g_surfaceTable); Log("free%d ", At<long>(self, 4)); }
extern "C" void* __fastcall GetSurfaceLevel(const void* self, void*, void* surface, long level) { At<long>(surface, 4) = *(const long*)self + level; Log("level%d:%d ", *(const long*)self, level); return surface; }
extern "C" void __fastcall AttachTarget(void* self, void*, const void* surface)
{
    for (int i = 0; i < 2; ++i) CHECK(At<void*>(self, 4 + 0x10 * i) == g_surfaceTable && Number(self, i) == 0 && At<long>(self, 12 + 0x10 * i) == 0);
    Number(self, 0) = At<long>((void*)surface, 4); Log("attach%d ", Number(self, 0));
}
extern "C" bool __fastcall SetRenderTarget(void* self, void*, void* target) { CHECK(self == g_displayData); Log("set%d:%d ", Number(target, 0), Number(target, 1)); return true; }
static void SetDisplay()
{
    std::memset(g_displayData, 0, sizeof g_displayData); At<long>(g_displayData, 0x10) = 21; At<long>(g_displayData, 0x20) = 22;
    for (int i = 0; i < 4; ++i) At<long>(g_displayData, 0x1F4 + 4 * i) = 61 + i;
}
static bool IsViewport(void* place) { long* box = (long*)place; return box[0] == 61 && box[1] == 62 && box[2] == 63 && box[3] == 64; }
static char g_resourceData[0x31A0]; extern "C" { void* g_resources = g_resourceData; }
static long g_textures[60]; extern "C" void* __fastcall StartTextureUse(void* self, void*, long handle) { CHECK(self == g_resourceData + 0x3190); Log("start%d ", handle); return &g_textures[handle]; }
static void SetTextures() { for (int i = 0; i < 60; ++i) g_textures[i] = 100 * i; }
extern "C" void __fastcall ClearTarget(void* self, void*, const unsigned char* colour, unsigned long flags) { CHECK(self == g_render); Log("clear%d:%d:%d:%d:%d ", colour[0], colour[1], colour[2], colour[3], flags); }
static const CExpected g_expected[1] = { { 0x2840, 14 } };
#define KEEP "target21:22 assign21 assign22 free22 free21 "
#define DRAW "level%d:0 attach%d free%d set%d:0 "
int main()
{
    char self[0x130]; int mode, i; SetTextures();
    std::memset(self, 0, sizeof self); SetStates(FRESH, g_expected, 1, 2, 4); CHECK(!BeginDisplacement(self)); CHECKLOG(""); CheckStates(FRESH, g_expected, 0, __LINE__);
    for (i = 0; i < (int)sizeof self; ++i) CHECK(self[i] == 0);
    for (mode = 0; mode < 3; ++mode) for (i = 0; i < 4; ++i) {
        const bool texture = (i & 1) != 0, content = (i & 2) != 0; const int number = texture ? 700 : 500; char expected[400];
        std::memset(self, 0, sizeof self); self[8] = 1; At<void*>(self, 0x10) = texture ? &g_textures[7] : 0; At<long>(self, 0x14) = 5; At<bool>(self, 0x1C) = content; self[0xE0] = 31; self[0xE4] = 32;
        SetDisplay(); SetStates(mode, g_expected, 1, 2, 4); CHECK(BeginDisplacement(self) == 1);
        sprintf(expected, "%s" KEEP DRAW "%sfree0 free%d ", texture ? "" : "start5 ", number, number, number, number, content ? "" : "clear31:32:255:0:4 ", number); CHECKLOG(expected);
        CheckStates(mode, g_expected, 1, __LINE__); CHECK(g_bases == 0 && At<unsigned char>(self, 0x1C) == 1 && self[8] == 1 && At<long>(self, 0x14) == 5 && At<void*>(self, 0x10) == &g_textures[texture ? 7 : 5]);
        CHECK(Number(self + 0xF0, 0) == 21 && Number(self + 0xF0, 1) == 22 && IsViewport(self + 0x114) && At<long>(self, 0x124) == 0);
    }
    if (g_bad) { std::printf("00b87680 FAIL\n"); return 1; }
    std::printf("00b87680_TEST PASS\n");
    return 0;
}
