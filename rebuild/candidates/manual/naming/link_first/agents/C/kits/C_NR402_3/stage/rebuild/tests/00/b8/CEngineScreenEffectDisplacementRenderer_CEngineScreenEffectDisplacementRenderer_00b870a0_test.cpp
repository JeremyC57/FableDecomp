// Behaviour test for 0x00B870A0 CEngineScreenEffectDisplacementRenderer::~CEngineScreenEffectDisplacementRenderer(), linked with the object of the row.
// the memory page is given back when there is one (handle 0 is one), an open capture block of the states is closed, the four shaders
// are let go (the last user deletes the data) and the two surfaces of the kept target are freed, then the base classes end.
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

#pragma comment(linker, "/alternatename:@EndRenderer@4=??1CEngineScreenEffectDisplacementRenderer@@UAE@XZ")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@RestoreCaptureBlock@4")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_states")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_g_resources")
#pragma comment(linker, "/alternatename:?FreeMemoryPage@CGPUScratchBufferTextureManager@@QAEXJ@Z=@FreeMemoryPage@12")
#pragma comment(linker, "/alternatename:??1CEngineComponent@@UAE@XZ=@EndComponent@4")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@UninitialiseSurface@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndBase@4")
extern "C" void __cdecl Unused() { std::printf("a call that does not belong here\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?GetDebugName@CShaderBase@@MBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?CountReferences@CVertexShader@@EAEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?CountReferences@CPixelShader@@EAEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetEffectQuality@CEngineScreenEffectDisplacementRenderer@@UAE_NABVCEngineVideoOptionsDef@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnReleaseDefaultPoolResources@CEngineScreenEffectDisplacementRenderer@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PeekSceneFilterFlags@CEngineScreenEffectDisplacementRenderer@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetConsoleEnableFunctionName@CEngineScreenEffectDisplacementRenderer@@UAE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?PostLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PreLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Render@CEngineScreenEffectDisplacementRenderer@@UAEXABVCEngineComponentRenderParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameEnd@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameStart@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_Unused")
extern "C" void __fastcall EndRenderer(void* self);
#pragma comment(linker, "/alternatename:_g_rendererTable=??_7CEngineScreenEffectDisplacementRenderer@@6B@")
extern "C" void* g_rendererTable[];
#pragma comment(linker, "/alternatename:_g_shaderTable=??_7CShaderBase@@6B@")
extern "C" void* g_shaderTable[];
#pragma comment(linker, "/alternatename:_g_vertexTable=??_7CVertexShader@@6B@")
extern "C" void* g_vertexTable[];
#pragma comment(linker, "/alternatename:_g_pixelTable=??_7CPixelShader@@6B@")
extern "C" void* g_pixelTable[];
#pragma comment(linker, "/alternatename:_g_surfaceTable=??_7CSurface@@6B@")
extern "C" void* g_surfaceTable[];
static char g_self[0x150]; extern "C" { void *g_states = (void*)64, *g_resources = (void*)0x1000; }
static int Part(const void* part) { return (int)((const char*)part - g_self); }
extern "C" void __fastcall RestoreCaptureBlock(void* self) { CHECK(!At<bool>(g_self, 0x144)); Log("restore%d ", self); }
extern "C" void __fastcall FreeMemoryPage(void* self, void*, long handle) { CHECK(At<void*>(g_self, 0) == g_rendererTable); Log("page%X:%d ", self, handle); }
extern "C" void __fastcall UninitialiseSurface(void* self) { CHECK(At<void*>(self, 0) == g_surfaceTable); Log("surface%X ", Part(self)); }
extern "C" void __fastcall EndBase(void* self) { Log("base%X ", Part(self)); }
extern "C" void __fastcall EndComponent(void* self) { Log("component%X", Part(self)); }
struct CData { void** Table; long Words[5]; }; static CData g_data[4]; static void* g_dataTable[1];
// shader i stands at +0x124 + 8 * i: its table, then its data; the users are counted at +0x10 of the data of a vertex shader and at +8 of that of a pixel shader
static void* __fastcall DeleteData(void* self, void*, unsigned int flags)
{
    int i = (CData*)self - g_data; CHECK(flags == 1 && At<void*>(g_self, 0x124 + 8 * i) == (i & 1 ? g_pixelTable : g_vertexTable)); Log("data%d ", i); return self;
}
static void Run(long page, bool capture, int data, int last, const char* expected)
{
    int i, k; std::memset(g_self, 0, sizeof g_self); At<long>(g_self, 0x18) = page; At<bool>(g_self, 0x144) = capture; g_dataTable[0] = (void*)DeleteData;
    for (i = 0; i < 4; ++i) {
        g_data[i].Table = g_dataTable; for (k = 0; k < 5; ++k) g_data[i].Words[k] = 30 + k;
        g_data[i].Words[i & 1 ? 1 : 3] = last >> i & 1 ? 1 : 2; At<void*>(g_self, 0x128 + 8 * i) = data >> i & 1 ? &g_data[i] : 0;
    }
    EndRenderer(g_self); CHECKLOG(expected);
    CHECK(At<void*>(g_self, 0) == g_rendererTable && At<bool>(g_self, 0x144) == false);
    for (i = 0; i < 4; ++i) {
        CHECK(At<void*>(g_self, 0x124 + 8 * i) == g_shaderTable);
        for (k = 0; k < 5; ++k) CHECK(g_data[i].Words[k] == (k == (i & 1 ? 1 : 3) ? (last >> i & 1 ? 1 : 2) - (data >> i & 1) : 30 + k));
    }
}
#define END "surface104 surfaceF4 baseF0 component0"
int main()
{
    Run(-1, false, 0, 0, END); Run(0, false, 0, 0, "page4190:0 " END); Run(12, true, 15, 0, "page4190:12 restore64 " END); Run(-5, true, 15, 15, "restore64 data3 data2 data1 data0 " END);
    Run(-1, false, 15, 1, "data0 " END); Run(-1, false, 15, 2, "data1 " END); Run(-1, false, 15, 4, "data2 " END); Run(-1, false, 15, 8, "data3 " END); Run(-1, false, 10, 10, "data3 data1 " END); Run(-1, false, 5, 5, "data2 data0 " END);
    if (g_bad) { std::printf("00b870a0 FAIL\n"); return 1; }
    std::printf("00b870a0_TEST PASS\n");
    return 0;
}
