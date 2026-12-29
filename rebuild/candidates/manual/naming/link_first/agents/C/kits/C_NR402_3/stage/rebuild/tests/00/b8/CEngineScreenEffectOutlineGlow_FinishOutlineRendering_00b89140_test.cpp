// Behaviour test for 0x00B89140 CEngineScreenEffectOutlineGlow::FinishOutlineRendering(), linked with the object of the row.
// the states, the target and the viewport from before come back, the kept target is let go; when the effect was switched off meanwhile
// the outline texture goes back, too. Nothing happens when the effect is off at the start.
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

#pragma comment(linker, "/alternatename:@FinishOutline@4=?FinishOutlineRendering@CEngineScreenEffectOutlineGlow@@QAEXXZ")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@RestoreCaptureBlock@4")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_states")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_g_resources")
#pragma comment(linker, "/alternatename:?EndTextureUse@CGPUScratchBufferTextureManager@@QAEXJ@Z=@EndTextureUse@12")
#pragma comment(linker, "/alternatename:?Uninitialise@CRenderTarget@@QAEXXZ=@UninitialiseTarget@4")
#pragma comment(linker, "/alternatename:?SetViewport@CDisplayManager@@QAEXABVC2DBoxI@@@Z=@SetViewport@12")
#pragma comment(linker, "/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_g_display")
#pragma comment(linker, "/alternatename:?SetRenderTarget@CDisplayManager@@QAE_NAAVCRenderTarget@@@Z=@SetRenderTarget@12")
extern "C" void __fastcall FinishOutline(void* self);
static char g_self[0x1F0]; static bool g_switchOff; extern "C" { void *g_states = (void*)64, *g_display = (void*)65, *g_resources = (void*)0x1000; }
static int Part(const void* part) { return (int)((const char*)part - g_self); }
extern "C" void __fastcall RestoreCaptureBlock(void* self) { Log("restore%d ", self); }
extern "C" bool __fastcall SetRenderTarget(void* self, void*, void* target) { Log("target%d:%X ", self, Part(target)); return true; }
extern "C" void __fastcall SetViewport(void* self, void*, const void* box) { Log("viewport%d:%X ", self, Part(box)); }
extern "C" void __fastcall UninitialiseTarget(void* self) { Log("free%X ", Part(self)); if (g_switchOff) g_self[8] = 0; }
extern "C" void __fastcall EndTextureUse(void* self, void*, long handle) { Log("end%X:%d ", self, handle); }
int main()
{
    for (int i = 0; i < 3; ++i) {
        std::memset(g_self, 0, sizeof g_self); g_self[8] = i > 0; g_switchOff = i == 2; At<long>(g_self, 0xC) = 91; At<long>(g_self, 0x10) = 92; At<long>(g_self, 0x18) = 17; At<long>(g_self, 0x1C) = 18; At<bool>(g_self, 0x1E0) = true;
        FinishOutline(g_self);
        CHECKLOG(i == 0 ? "" : i == 1 ? "restore64 target65:14C viewport65:170 free14C " : "restore64 target65:14C viewport65:170 free14C end4190:17 ");
        CHECK(At<bool>(g_self, 0x1E0) == (i == 0) && At<long>(g_self, 0xC) == (i == 2 ? 0 : 91) && At<long>(g_self, 0x10) == 92 && At<long>(g_self, 0x18) == 17);
    }
    if (g_bad) { std::printf("00b89140 FAIL\n"); return 1; }
    std::printf("00b89140_TEST PASS\n");
    return 0;
}
