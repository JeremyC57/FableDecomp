// Behaviour test for 0x00B89A20 CEngineScreenEffectOutlineGlow::BeginOutlineRendering(), linked with the object of the row.
// the render states, the target and the viewport in use are kept, the three textures are fetched where they are missing, and the outline
// texture becomes the target and is cleared with black. Each texture is there already or not; nothing happens when the effect is off.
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

#pragma comment(linker, "/alternatename:@BeginOutline@4=?BeginOutlineRendering@CEngineScreenEffectOutlineGlow@@QAEXXZ")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_states")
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
extern "C" void __fastcall BeginOutline(void* self);
extern "C" { void* g_render = (void*)48; }
static char g_manager[0x3A40]; extern "C" { void* g_states = g_manager; }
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
int main()
{
    char self[0x1F0]; int i, k; SetTextures();
    std::memset(self, 0, sizeof self); std::memset(g_manager, 0, sizeof g_manager); At<long>(g_manager, 0x2808) = 2; At<long>(g_manager, 0x2814) = 4;
    BeginOutline(self); CHECKLOG(""); for (i = 0; i < (int)sizeof self; ++i) CHECK(self[i] == 0); CHECK(At<long>(g_manager, 0x2808) == 2 && At<long>(g_manager, 0x2814) == 4);
    for (i = 0; i < 8; ++i) {
        char expected[400]; const int number = i & 1 ? 700 : 500;
        std::memset(self, 0, sizeof self); self[8] = 1; for (k = 0; k < 3; ++k) { At<void*>(self, 0xC + 4 * k) = i >> k & 1 ? &g_textures[7 + k] : 0; At<long>(self, 0x18 + 4 * k) = 5 + 5 * k; }
        std::memset(g_manager, 0, sizeof g_manager); At<long>(g_manager, 0x2808) = 2; At<long>(g_manager, 0x2814) = 4; SetDisplay(); BeginOutline(self);
        sprintf(expected, "%s%s%starget21:22 assign21 assign22 free22 free21 level%d:0 attach%d free%d set%d:0 clear0:0:0:0:4 free0 free%d ", i & 1 ? "" : "start5 ", i & 2 ? "" : "start10 ", i & 4 ? "" : "start15 ", number, number, number, number, number);
        CHECKLOG(expected); CHECK(g_bases == 0 && At<unsigned char>(self, 0x1E0) == 1 && At<long>(g_manager, 0x2808) == 3 && At<long>(g_manager, 0x2814) == 8 && At<void*>(g_manager, 8 + 2 * 8) == g_manager + 0x3A24);
        for (k = 0; k < 3; ++k) CHECK(At<void*>(self, 0xC + 4 * k) == &g_textures[i >> k & 1 ? 7 + k : 5 + 5 * k]);
        CHECK(Number(self + 0x14C, 0) == 21 && Number(self + 0x14C, 1) == 22 && IsViewport(self + 0x170) && At<long>(self, 0x180) == 0);
    }
    if (g_bad) { std::printf("00b89a20 FAIL\n"); return 1; }
    std::printf("00b89a20_TEST PASS\n");
    return 0;
}
