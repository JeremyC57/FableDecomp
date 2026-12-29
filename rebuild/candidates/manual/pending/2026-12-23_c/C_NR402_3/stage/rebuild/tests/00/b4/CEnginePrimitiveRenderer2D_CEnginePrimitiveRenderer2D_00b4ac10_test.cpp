// Behaviour test for 0x00B4AC10 CEnginePrimitiveRenderer2D::CEnginePrimitiveRenderer2D(), linked with the object of the row.
// the five managers are made with one shared empty list of scenes, held by counted pointers and put into the list of managers in order;
// then the field of view, the light, the colours and the distances of the 83 layers.
// With memory and without, with a manager whose other users have let go, with a field of view of zero and below.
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

#pragma comment(linker, "/alternatename:@MakeRenderer@4=??0CEnginePrimitiveRenderer2D@@QAE@XZ")
#pragma comment(linker, "/alternatename:??0CEngineComponent@@QAE@XZ=@MakeComponent@4")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Normalise@4")
#pragma comment(linker, "/alternatename:?RegisterPrimitiveManager@CEnginePrimitiveTypeInfo@@QAEXPAVCEnginePrimitiveManager@@@Z=@RegisterManager@12")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_g_types")
#pragma comment(linker, "/alternatename:?GPEngineDef@NEngineInternal@@3PBVCEngineDef@@B=_g_definition")
#pragma comment(linker, "/alternatename:??0CEnginePrimitiveManager2DStaticMeshes@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=@MakeStatic@12")
#pragma comment(linker, "/alternatename:??0CEnginePrimitiveManager2DAnimatedMeshes@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=@MakeAnimated@12")
#pragma comment(linker, "/alternatename:??0CEnginePrimitiveManager2DSprites@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=@MakeSprites@12")
#pragma comment(linker, "/alternatename:??0CEnginePrimitiveManagerParticleGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=@MakeParticles@12")
#pragma comment(linker, "/alternatename:??0CEnginePrimitive2DViewportManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=@MakeViewport@12")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitiveManager2DStaticMeshes@@@@QAEXPAVCEnginePrimitiveManager2DStaticMeshes@@@Z=@HoldStatic@12")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitiveManager2DAnimatedMeshes@@@@QAEXPAVCEnginePrimitiveManager2DAnimatedMeshes@@@Z=@HoldAnimated@12")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitiveManager2DSprites@@@@QAEXPAVCEnginePrimitiveManager2DSprites@@@Z=@HoldSprites@12")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitiveManager2DParticleGroup@@@@QAEXPAVCEnginePrimitiveManager2DParticleGroup@@@Z=@HoldParticles@12")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitive2DViewportManager@@@@QAEXPAVCEnginePrimitive2DViewportManager@@@Z=@HoldViewport@12")
extern "C" void __cdecl Unused() { std::printf("a call that does not belong here\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AddStaticShadowData@CEnginePrimitiveManager@@UAEXAAVCEngineInternalPrimitiveBase@@AAVCShadowSceneContext@NEngineShadowRenderer@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderNonsortedPrimitives@CEnginePrimitiveManager@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Render2DPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAEXAAVCEngineInternalPrimitiveBase@@AAVCEngineSubPrimitiveChain@@W4ESubPrimitiveType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PreloadPrimitive@CEnginePrimitiveManager@@UAE_NAAVCEngineInternalPrimitiveBase@@ABVC3DVector@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderPrimitiveToShadowBuffer@CEnginePrimitiveManager@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderBoundingVolume@CEnginePrimitiveManager@@UAEXAAVCEngineSubPrimitiveBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderSubPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameEnd@CEnginePrimitiveManager@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameStart@CEnginePrimitiveManager@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetSupportedTypes@CEnginePrimitiveManager2DParticleGroup@@UBEXAAVCEnginePrimitiveTypeList@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateInternalPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnReleaseDefaultPoolResources@CEngineComponent@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PeekSceneFilterFlags@CEnginePrimitiveRenderer2D@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetConsoleEnableFunctionName@CEnginePrimitiveRenderer2D@@UAE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?PostLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PreLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Render@CEnginePrimitiveRenderer2D@@UAEXABVCEngineComponentRenderParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameEnd@CEnginePrimitiveRenderer2D@@UAEXABVCEngineComponentParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameStart@CEnginePrimitiveRenderer2D@@UAEXABVCEngineComponentParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CEnginePrimitiveRenderer2D@@UAE@XZ=_Unused")
extern "C" void* __fastcall MakeRenderer(void* self);
#pragma comment(linker, "/alternatename:_g_rendererTable=??_7CEnginePrimitiveRenderer2D@@6B@")
extern "C" void* g_rendererTable[];
#pragma comment(linker, "/alternatename:_g_particleTable=??_7CEnginePrimitiveManager2DParticleGroup@@6B@")
extern "C" void* g_particleTable[];
// A counted pointer is the object and its count { users, function that deletes, object }.
static bool g_logs, g_noMemory; static char g_self[0x380], g_objects[5][0x690]; static long g_counts[5][3]; static int g_made, g_registered, g_drop; static void* g_scenes;
extern "C" { void *g_types = (void*)66, *g_definition; }
void* __cdecl operator new(size_t size)
{
    if (!g_logs) return std::malloc(size);
    Log("new%X ", size); return g_noMemory ? 0 : g_objects[g_made];
}
void __cdecl operator delete(void* block)
{
    for (int i = 0; i < 5; ++i) if (block == g_counts[i]) { Log("free%d ", i); CHECK(g_counts[i][0] == 0); g_counts[i][0] = 50; return; }     // the test owns the counts
    std::free(block);
}
extern "C" void* __fastcall MakeComponent(void* self) { CHECK(self == g_self); Log("component "); return self; }
static void* Make(void* self, long* scenes, const char* name)
{
    CHECK(self == g_objects[g_made] && scenes[0] == 0 && scenes[1] == 0 && scenes[2] == 0 && (g_scenes == 0 || g_scenes == scenes)); g_scenes = scenes; At<long>(self, 0) = 1234; Log("%s ", name); return self;
}
static void __fastcall DeleteObject(void* object) { Log("delete%d ", (int)(((char*)object - g_objects[0]) / 0x690)); }
static void Hold(void* pointer, void* object, int place)
{
    CHECK(At<void*>(g_self, 0) == g_rendererTable && pointer == g_self + place && At<long>(pointer, 0) == 0 && At<long>(pointer, 4) == 0 && object == (g_noMemory ? 0 : g_objects[g_made])); Log("hold%X ", place);
    At<void*>(pointer, 0) = object; if (object) { long* count = g_counts[g_made]; count[0] = 1; count[1] = (long)DeleteObject; count[2] = (long)object; At<void*>(pointer, 4) = count; } ++g_made;
}
extern "C" void* __fastcall MakeStatic(void* self, void*, long* scenes) { return Make(self, scenes, "static"); }
extern "C" void __fastcall HoldStatic(void* pointer, void*, void* object) { Hold(pointer, object, 0x18); }
extern "C" void* __fastcall MakeAnimated(void* self, void*, long* scenes) { return Make(self, scenes, "animated"); }
extern "C" void __fastcall HoldAnimated(void* pointer, void*, void* object) { Hold(pointer, object, 0x20); }
extern "C" void* __fastcall MakeSprites(void* self, void*, long* scenes) { return Make(self, scenes, "sprites"); }
extern "C" void __fastcall HoldSprites(void* pointer, void*, void* object) { Hold(pointer, object, 0x28); }
extern "C" void* __fastcall MakeParticles(void* self, void*, long* scenes) { return Make(self, scenes, "particles"); }
extern "C" void __fastcall HoldParticles(void* pointer, void*, void* object) { Hold(pointer, object, 0x38); }
extern "C" void* __fastcall MakeViewport(void* self, void*, long* scenes) { return Make(self, scenes, "viewport"); }
extern "C" void __fastcall HoldViewport(void* pointer, void*, void* object) { Hold(pointer, object, 0x30); }
extern "C" void __fastcall RegisterManager(void* self, void*, void* manager)
{
    CHECK(self == g_types && manager == (g_noMemory ? 0 : g_objects[g_registered])); Log("register%d ", g_registered);
    if (!g_noMemory) CHECK(g_counts[g_registered][0] == 3);                                     // the member, the list, the argument
    if (g_registered == g_drop) g_counts[g_registered][0] = 1; ++g_registered;                   // the other users let go here
}
extern "C" void* __fastcall Normalise(float* self) { CHECK(self == &At<float>(g_self, 0x7C) && self[0] == 1 && self[1] == 1 && self[2] == 1); Log("normalise"); self[0] = 7; return self; }
static bool Near(double a, double b) { return a - b < 1e-6 && b - a < 1e-6; }
static void Run(bool noMemory, int drop, float fieldOfView, double expectedFieldOfView)
{
    static float definition[24]; static char expected[600]; int i;
    static const char* const made[5] = { "new318 static hold18 ", "new690 animated hold20 ", "new38 sprites hold28 ", "new28 particles hold38 ", "new38 viewport hold30 " };
    static const char* const failed = "new318 hold18 new690 hold20 new38 hold28 new28 hold38 new38 hold30 ";
    for (i = 0; i < 24; ++i) definition[i] = 1000.0f + i; definition[23] = fieldOfView; g_definition = definition;
    std::memset(g_self, 0xCC, sizeof g_self); g_noMemory = noMemory; g_made = g_registered = 0; g_drop = drop;
    g_logs = true; CHECK(MakeRenderer(g_self) == g_self); g_logs = false;
    std::strcpy(expected, "component "); if (noMemory) std::strcat(expected, failed); else for (i = 0; i < 5; ++i) std::strcat(expected, made[i]);
    for (i = 0; i < 5; ++i) { char part[80]; sprintf(part, "register%d ", i); std::strcat(expected, part); if (i == drop) { sprintf(part, "delete%d free%d ", i, i); std::strcat(expected, part); } }
    std::strcat(expected, "normalise"); CHECKLOG(expected);
    void** list = At<void**>(g_self, 0xC); CHECK(At<void**>(g_self, 0x10) == list + 10 && At<void**>(g_self, 0x14) == list + 16);
    for (i = 0; i < 5; ++i) { CHECK(list[2 * i] == (noMemory ? 0 : g_objects[i]) && list[2 * i + 1] == (noMemory ? 0 : g_counts[i])); if (!noMemory && i != drop) CHECK(g_counts[i][0] == 2); }
    if (!noMemory) CHECK(At<void*>(g_objects[3], 0) == g_particleTable && At<long>(g_objects[2], 0) == 1234);
    CHECK(At<void*>(g_self, 0) == g_rendererTable && At<long>(g_self, 0x40) == 0 && At<long>(g_self, 0x44) == 0 && Near(At<float>(g_self, 0x48), expectedFieldOfView) && At<float>(g_self, 0x7C) == 7);
    static const float colours[12] = { 0.5f, 0.5f, 0.5f, 1, 0.5f, 0.5f, 0.5f, 1, 0, 0, 0, 1 }; CHECK(std::memcmp(g_self + 0x4C, colours, sizeof colours) == 0);
    double depth = 0.1; for (i = 0; i < 83; ++i) {
        const double step = i == 72 ? 0.81 : 0.0010975613; CHECK(Near(At<float>(g_self, 0x88 + 4 * i), depth + step / 2) && At<float>(g_self, 0x1D4 + 4 * i) == i && g_self[0x320 + i] == 1); depth += step;
    }
    CHECK(At<unsigned char>(g_self, 0x373) == 0xCC && At<unsigned long>(g_self, 4) == 0xCCCCCCCC);
}
int main()
{
    Run(false, -1, 90, 1.5707963); for (int i = 0; i < 5; ++i) Run(false, i, 45, 0.78539816); Run(true, -1, 60, 1.0471975); Run(false, -1, 1, 0.01745329); Run(false, -1, 0, 0.78539819); Run(false, -1, -10, 0.78539819); Run(false, -1, 360, 6.2831853);
    if (g_bad) { std::printf("00b4ac10 FAIL\n"); return 1; }
    std::printf("00b4ac10_TEST PASS\n");
    return 0;
}
