// Behaviour test for 0x00B25C00 CEngine::RenderColorFilteredQuad(float, float, const C4DVector&, float, float, CTexture*), linked with the object of the row.
// the quad is drawn by the colour filter inside a capture block of the render states, with constant layout 3; the old
// layout comes back behind it.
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

#pragma comment(linker, "/alternatename:@RenderColorFilteredQuad@32=?RenderColorFilteredQuad@CEngine@@UAEXMMABVC4DVector@@MMPAVCTexture@@@Z")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@RestoreCaptureBlock@4")
#pragma comment(linker, "/alternatename:?SetVertexShaderConstantLayout@CShaderRenderManager@@QAEXJ@Z=@SetVertexShaderConstantLayout@12")
#pragma comment(linker, "/alternatename:?SetDefaultRenderStates@CEngine@@AAEXXZ=@SetDefaultRenderStates@4")
#pragma comment(linker, "/alternatename:?RenderColorFilteredQuad@CEngineScreenEffectColourFilter@@QAEXMMABVC4DVector@@MMPAVCTexture@@@Z=@FilterRenderQuad@32")
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_g_shaders")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_states")
#pragma comment(linker, "/alternatename:?GPScreenEffectColourFilter@NEngineInternal@@3PAVCEngineScreenEffectColourFilter@@A=_g_filter")
extern "C" void __fastcall RenderColorFilteredQuad(void* self, void*, float x, float y, const void* colour, float width, float height, void* texture);
static char g_manager[0x3A40]; extern "C" { char g_shaders[0x2000]; void* g_states = g_manager; void* g_filter = (void*)6; }
extern "C" void __fastcall RestoreCaptureBlock(void* self) { CHECK(self == g_manager); Log("restore%d:%d ", At<long>(g_manager, 0x2808), At<long>(g_manager, 0x2814)); }
extern "C" void __fastcall SetVertexShaderConstantLayout(void* self, void*, long layout) { CHECK(self == g_shaders); Log("layout%d ", layout); At<long>(g_shaders, 8) = layout; }
extern "C" void __fastcall SetDefaultRenderStates(void* self) { Log("defaults%d:%d ", self, At<long>(g_manager, 0x2808)); }
extern "C" void __fastcall FilterRenderQuad(void* self, void*, float x, float y, const void* colour, float width, float height, void* texture)
{
    Log("quad%d:%d:%d:%d:%d:%d:%d ", self, (int)(2 * x), (int)(2 * y), colour, (int)(2 * width), (int)(2 * height), texture);
}
int main()
{
    std::memset(g_manager, 0x11, sizeof g_manager); At<long>(g_manager, 0x2808) = 2; At<long>(g_manager, 0x2814) = 5; At<long>(g_shaders, 8) = 9;
    RenderColorFilteredQuad((void*)4, 0, 1.5f, 2.5f, (void*)77, 3.5f, 4.5f, (void*)88);
    CHECKLOG("defaults4:3 layout3 quad6:3:5:77:7:9:88 layout9 restore3:10 ");
    CHECK(At<void*>(g_manager, 8 + 2 * 8) == g_manager + 0x3A24 && At<long>(g_manager, 8 + 2 * 8 + 4) == 0x11111111 && At<long>(g_manager, 8 + 8) == 0x11111111 && At<long>(g_manager, 0x280C) == 0x11111111);
    if (g_bad) { std::printf("00b25c00 FAIL\n"); return 1; }
    std::printf("00b25c00_TEST PASS\n");
    return 0;
}
