// Behaviour test for 0x00B26360: CEngine::Initialise(init) -- makes the parts of the engine, its render layers and its starting values
// With and without definitions, with and without a world, without memory; the definition of the engine known or not, another one held before. The two copies of the lookup by name and number are called, too.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8192]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { if (++g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CEngineLayerRenderer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCEngineLayerRenderer@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Render@CEngineLayerRenderer@@UAEXABVCEngineComponentParams@@@Z=_Unused")
#pragma warning(disable: 4101 4035)
static void LogF(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); if (strlen(g_log) + strlen(line) + 2 < sizeof g_log) Log(line); }
struct Text { char Chars[120]; }; static int g_strings;                   // the text object behind a CCharString; how many CCharStrings live
static void NewText(Text** self, const char* text) { Text* t = (Text*)malloc(sizeof(Text)); strcpy(t->Chars, text); *self = t; ++g_strings; }
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); NewText(self, text); return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); free(*self); *self = 0; --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static void* g_defTable[16]; static char g_defs[3][0xC0]; static long g_others;   // definitions by number; what others hold of each
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall DeleteDefinition(void* d) { LogF("gone%d", ((char*)d - g_defs[0]) / 0xC0); }
static void SetDefinitions(long others)
{
    int i; g_others = others; for (i = 0; i < 16; ++i) g_defTable[i] = (void*)Wrong; g_defTable[1] = (void*)DeleteDefinition; memset(g_defs, 0, sizeof g_defs);
    for (i = 0; i < 3; ++i) { At<void*>(g_defs[i], 0) = g_defTable; At<long>(g_defs[i], 4) = others; }
}
static bool DefinitionsFree() { for (int i = 0; i < 3; ++i) if (At<long>(g_defs[i], 4) != g_others) return false; return true; }

extern "C" bool __fastcall Function(void* self, void*, const void* init);
#pragma comment(linker, "/alternatename:@Function@12=?Initialise@CEngine@@UAE_NABVCEngineInit@@@Z")
class CEngineInit; class CEngineMemoryInit; class CCharString; class CEngineDef; class CEngineVideoOptionsDef; class CEnvironmentDef; template<class T> class CDefPointer;
static char g_self[0x160], g_manager[8], g_display[8], g_input[8], g_system[0x64], g_initData[0x64]; static void* g_selfTable[90]; static const CEngineInit* g_init; static const void* g_memory; static int g_flags;
static bool g_noMemory; static void* g_new; static size_t g_size; static int g_made, g_added, g_layer; static char g_noLayer[4]; static char* g_heap; static const void* g_drawn[40][5]; static int g_count[40];
void* __cdecl operator new(size_t size) { g_size = size; g_made = -1; g_new = g_noMemory ? 0 : g_heap + 0x1000 * (g_added + g_layer + 1); return g_new; }
static void Made(int k, const void* part) { CHECK(part == g_new && k == g_added); g_made = k; }
#define PART(k, C, PARAMS, CHECKS) class C { public: C PARAMS; }; C::C PARAMS { Made(k, this); CHECKS }
// the parts of the engine: number, class, constructor, the pointer to it, the bytes asked for and the flag it is added with
PART(0, CEnginePrimitiveTypeInfo, (), ;, 0xCC, 0)
namespace NEngineInternal { CEnginePrimitiveTypeInfo* GPPrimitiveTypeInfo; }
PART(1, CEngineResourceManager, (const CEngineInit& init, const CEngineMemoryInit& memory), CHECK(&init == g_init && &memory == g_memory);, 0x31E0, 1)
namespace NEngineInternal { CEngineResourceManager* GPResourceManager; }
PART(2, CEngineOcclusionManager, (), ;, 0x240C0, 0)
namespace NEngineInternal { CEngineOcclusionManager* GPOcclusionManager; }
PART(3, CEnginePrimitiveOcclusionManager, (), ;, 0x38, 0)
namespace NEngineInternal { CEnginePrimitiveOcclusionManager* GPPrimitiveOcclusionManager; }
PART(4, CEngineEnvironment, (), ;, 0x654, 0)
namespace NEngineInternal { CEngineEnvironment* GPEngineEnvironment; }
PART(5, CEngineCamera, (bool on), CHECK(on);, 0x228, 0)
namespace NEngineInternal { CEngineCamera* GPCamera; }
PART(6, CEngineStateBlocks, (), ;, 0x34, 0)
namespace NEngineInternal { CEngineStateBlocks* GPEngineStateBlocks; }
PART(7, CEngineBillboardGenerator, (), ;, 0x20, 0)
namespace NEngineInternal { CEngineBillboardGenerator* GPBillboardGenerator; }
PART(8, CEngineScreenEffectOutlineGlow, (const CEngineInit& init), CHECK(&init == g_init);, 0x1E4, 0)
namespace NEngineInternal { CEngineScreenEffectOutlineGlow* GPScreenEffectOutlineGlow; }
PART(9, CEngineScreenEffectDisplacementRenderer, (const CEngineInit& init), CHECK(&init == g_init);, 0x1AC, 0)
namespace NEngineInternal { CEngineScreenEffectDisplacementRenderer* GPScreenEffectDisplacementRenderer; }
PART(10, CEngineSubPrimitiveRenderer, (), ;, 0x190, 0)
namespace NEngineInternal { CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer; }
PART(11, CEnginePrimitiveRenderer, (), ;, 0x350, 0)
namespace NEngineInternal { CEnginePrimitiveRenderer* GPPrimitiveRenderer; }
PART(12, CEnginePrimitiveRenderer2D, (), ;, 0x374, 0)
namespace NEngineInternal { CEnginePrimitiveRenderer2D* GPPrimitiveRenderer2D; }
PART(13, CEngineLightingManager, (), ;, 0x46D0, 0)
namespace NEngineInternal { CEngineLightingManager* GPLightingManager; }
PART(14, CEnginePrimitiveAttachmentManager, (), ;, 0x14, 0)
namespace NEngineInternal { CEnginePrimitiveAttachmentManager* GPPrimitiveAttachmentManager; }
PART(15, CEngineSurfaceCompositionManager, (), ;, 0x10DC, 0)
namespace NEngineInternal { CEngineSurfaceCompositionManager* GPSurfaceCompositionManager; }
PART(16, CEngineSimulationManager, (), ;, 0x1078, 0)
namespace NEngineInternal { CEngineSimulationManager* GPSimulationManager; }
PART(17, CEngineShadowRenderer, (), ;, 0x340, 0)
namespace NEngineInternal { CEngineShadowRenderer* GPShadowRenderer; }
PART(18, CEngineWorldMap, (const CEngineInit& init), CHECK(&init == g_init);, 0x1C0, 0)
namespace NEngineInternal { CEngineWorldMap* GPEngineWorldMap; }
PART(19, CEngineWaterRenderer, (const CEngineInit& init), CHECK(&init == g_init);, 0x5C4, 0)
namespace NEngineInternal { CEngineWaterRenderer* GPWaterRenderer; }
PART(20, CEngineLandscapeRenderer, (const CEngineMemoryInit& memory), CHECK(&memory == g_memory);, 0x6B4, 0)
namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer; }
PART(21, CEngineSkyRenderer, (const CEngineInit& init), CHECK(&init == g_init);, 0x194, 0)
namespace NEngineInternal { CEngineSkyRenderer* GPSkyRenderer; }
PART(22, CEngineWeatherRenderer, (), ;, 0x12FC, 0)
namespace NEngineInternal { CEngineWeatherRenderer* GPWeatherRenderer; }
PART(23, CEngineLocalDetailGenerator, (bool on), CHECK(on == ((g_flags & 4) != 0));, 0x7C, 0)
namespace NEngineInternal { CEngineLocalDetailGenerator* GPLocalDetailGenerator; }
PART(24, CEngineScreenEffectColourFilter, (const CEngineInit& init), CHECK(&init == g_init);, 0xEC, 0)
namespace NEngineInternal { CEngineScreenEffectColourFilter* GPScreenEffectColourFilter; }
PART(25, CEngineScreenEffectGlowRenderer, (const CEngineInit& init), CHECK(&init == g_init);, 0x280, 0)
namespace NEngineInternal { CEngineScreenEffectGlowRenderer* GPScreenEffectGlowRenderer; }
PART(26, CEngineScreenEffectRadialBlurRenderer, (const CEngineInit& init), CHECK(&init == g_init);, 0x22C, 0)
namespace NEngineInternal { CEngineScreenEffectRadialBlurRenderer* GPScreenEffectRadialBlurRenderer; }
static const struct { const char* Name; const void* Slot; int Size, Flag; } g_parts[27] = {
    { "CEnginePrimitiveTypeInfo", &NEngineInternal::GPPrimitiveTypeInfo, 0xCC, 0 },
    { "CEngineResourceManager", &NEngineInternal::GPResourceManager, 0x31E0, 1 },
    { "CEngineOcclusionManager", &NEngineInternal::GPOcclusionManager, 0x240C0, 0 },
    { "CEnginePrimitiveOcclusionManager", &NEngineInternal::GPPrimitiveOcclusionManager, 0x38, 0 },
    { "CEngineEnvironment", &NEngineInternal::GPEngineEnvironment, 0x654, 0 },
    { "CEngineCamera", &NEngineInternal::GPCamera, 0x228, 0 },
    { "CEngineStateBlocks", &NEngineInternal::GPEngineStateBlocks, 0x34, 0 },
    { "CEngineBillboardGenerator", &NEngineInternal::GPBillboardGenerator, 0x20, 0 },
    { "CEngineScreenEffectOutlineGlow", &NEngineInternal::GPScreenEffectOutlineGlow, 0x1E4, 0 },
    { "CEngineScreenEffectDisplacementRenderer", &NEngineInternal::GPScreenEffectDisplacementRenderer, 0x1AC, 0 },
    { "CEngineSubPrimitiveRenderer", &NEngineInternal::GPSubPrimitiveRenderer, 0x190, 0 },
    { "CEnginePrimitiveRenderer", &NEngineInternal::GPPrimitiveRenderer, 0x350, 0 },
    { "CEnginePrimitiveRenderer2D", &NEngineInternal::GPPrimitiveRenderer2D, 0x374, 0 },
    { "CEngineLightingManager", &NEngineInternal::GPLightingManager, 0x46D0, 0 },
    { "CEnginePrimitiveAttachmentManager", &NEngineInternal::GPPrimitiveAttachmentManager, 0x14, 0 },
    { "CEngineSurfaceCompositionManager", &NEngineInternal::GPSurfaceCompositionManager, 0x10DC, 0 },
    { "CEngineSimulationManager", &NEngineInternal::GPSimulationManager, 0x1078, 0 },
    { "CEngineShadowRenderer", &NEngineInternal::GPShadowRenderer, 0x340, 0 },
    { "CEngineWorldMap", &NEngineInternal::GPEngineWorldMap, 0x1C0, 0 },
    { "CEngineWaterRenderer", &NEngineInternal::GPWaterRenderer, 0x5C4, 0 },
    { "CEngineLandscapeRenderer", &NEngineInternal::GPLandscapeRenderer, 0x6B4, 0 },
    { "CEngineSkyRenderer", &NEngineInternal::GPSkyRenderer, 0x194, 0 },
    { "CEngineWeatherRenderer", &NEngineInternal::GPWeatherRenderer, 0x12FC, 0 },
    { "CEngineLocalDetailGenerator", &NEngineInternal::GPLocalDetailGenerator, 0x7C, 0 },
    { "CEngineScreenEffectColourFilter", &NEngineInternal::GPScreenEffectColourFilter, 0xEC, 0 },
    { "CEngineScreenEffectGlowRenderer", &NEngineInternal::GPScreenEffectGlowRenderer, 0x280, 0 },
    { "CEngineScreenEffectRadialBlurRenderer", &NEngineInternal::GPScreenEffectRadialBlurRenderer, 0x22C, 0 }
};
static const struct { unsigned Layer; int Flags, Filter; const char* Parts; } g_layers[34] = {
    { 0x1, 0, 1, "" },
    { 0x2, 0, 1, "17 11" },
    { 0x4, 0, 1, "20" },
    { 0x8, 1, 1, "11" },
    { 0x10, 0, 1, "11" },
    { 0x40, 0, 1, "20" },
    { 0x20, 1, 1, "11" },
    { 0x100, 0, 1, "11" },
    { 0x400, 0, 1, "11" },
    { 0x1000, 1, 1, "11" },
    { 0x2000, 0, 1, "21" },
    { 0x4000, 0, 1, "11" },
    { 0x8000, 0, 1, "11" },
    { 0x20000, 0, 1, "19" },
    { 0x100000, 0, 1, "11" },
    { 0x8000000, 0, 3, "11" },
    { 0x10000000, 0, 3, "11" },
    { 0x10000, 0, 1, "9" },
    { 0x40000, 0, 1, "11" },
    { 0x800, 2, 1, "11" },
    { 0x80000, 2, 1, "11" },
    { 0x200000, 2, 1, "11 12" },
    { 0x400000, 2, 1, "11 21" },
    { 0x800000, 2, 1, "11" },
    { 0x2000000, 2, 1, "20 11" },
    { 0x80, 0, 1, "11" },
    { 0x200, 0, 1, "11" },
    { 0x4000000, 0, 1, "8" },
    { 0x1000000, 0, 1, "24" },
    { 0x8000000, 0, 3, "11" },
    { 0x10000000, 0, 3, "11" },
    { 0x20000000, 0, 1, "22 9 25 26" },
    { 0x40000000, 0, 3, "1" },
    { 0x80000000, 2, 2, "12" }
};
class CEngine { private: template<class T> void AddEngineComponent(T* part, T*& slot, unsigned char flag); };
template<class T> void CEngine::AddEngineComponent(T* part, T*& slot, unsigned char flag)
{
    int k = g_added++; CHECK((char*)this == g_self && k < 27); if (k >= 27) return; CHECK(&slot == g_parts[k].Slot && flag == g_parts[k].Flag && (int)g_size == g_parts[k].Size && part == g_new && g_made == (g_noMemory ? -1 : k)); slot = part;
}
template void CEngine::AddEngineComponent(CEnginePrimitiveTypeInfo*, CEnginePrimitiveTypeInfo*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineResourceManager*, CEngineResourceManager*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineOcclusionManager*, CEngineOcclusionManager*&, unsigned char);
template void CEngine::AddEngineComponent(CEnginePrimitiveOcclusionManager*, CEnginePrimitiveOcclusionManager*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineEnvironment*, CEngineEnvironment*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineCamera*, CEngineCamera*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineStateBlocks*, CEngineStateBlocks*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineBillboardGenerator*, CEngineBillboardGenerator*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineScreenEffectOutlineGlow*, CEngineScreenEffectOutlineGlow*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineScreenEffectDisplacementRenderer*, CEngineScreenEffectDisplacementRenderer*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineSubPrimitiveRenderer*, CEngineSubPrimitiveRenderer*&, unsigned char);
template void CEngine::AddEngineComponent(CEnginePrimitiveRenderer*, CEnginePrimitiveRenderer*&, unsigned char);
template void CEngine::AddEngineComponent(CEnginePrimitiveRenderer2D*, CEnginePrimitiveRenderer2D*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineLightingManager*, CEngineLightingManager*&, unsigned char);
template void CEngine::AddEngineComponent(CEnginePrimitiveAttachmentManager*, CEnginePrimitiveAttachmentManager*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineSurfaceCompositionManager*, CEngineSurfaceCompositionManager*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineSimulationManager*, CEngineSimulationManager*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineShadowRenderer*, CEngineShadowRenderer*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineWorldMap*, CEngineWorldMap*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineWaterRenderer*, CEngineWaterRenderer*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineLandscapeRenderer*, CEngineLandscapeRenderer*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineSkyRenderer*, CEngineSkyRenderer*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineWeatherRenderer*, CEngineWeatherRenderer*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineLocalDetailGenerator*, CEngineLocalDetailGenerator*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineScreenEffectColourFilter*, CEngineScreenEffectColourFilter*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineScreenEffectGlowRenderer*, CEngineScreenEffectGlowRenderer*&, unsigned char);
template void CEngine::AddEngineComponent(CEngineScreenEffectRadialBlurRenderer*, CEngineScreenEffectRadialBlurRenderer*&, unsigned char);
class CDefaultEngineMemoryInit { public: CDefaultEngineMemoryInit(); void ApplyCustomSettings(const CEngineMemoryInit& custom); };
CDefaultEngineMemoryInit::CDefaultEngineMemoryInit() { g_memory = this; Log("memory"); }
void CDefaultEngineMemoryInit::ApplyCustomSettings(const CEngineMemoryInit& custom) { CHECK(this == g_memory && (char*)&custom == g_initData + 0x34); Log("custom"); }
extern "C" { void *g_definitionManager, *g_renderManager, *g_shaderManager, *g_displayManager, *g_inputManager, *g_engine, *g_engineDef, *g_environmentDef; char g_shader[4]; }
extern "C" void* __fastcall MakeBase(void* layer) { CHECK(layer == g_new && g_size == 0x1C); return layer; }
extern "C" void* __fastcall AddLayer(void* self, void*, void* layer)
{
    int k = g_layer++; CHECK(self == g_self && layer == g_new && k < 34); if (!layer || k >= 34) return g_noLayer;
    CHECK(At<unsigned>(layer, 4) == g_layers[k].Layer && At<int>(layer, 8) == g_layers[k].Flags && At<int>(layer, 12) == g_layers[k].Filter && At<int>(layer, 16) == 0 && At<int>(layer, 20) == 0 && At<int>(layer, 24) == 0); return layer;
}
extern "C" void __fastcall AddPart(void* layer, void*, void* part) { int k = g_layer - 1; CHECK(layer == (g_noMemory ? g_noLayer : g_new) && g_count[k] < 5); if (g_count[k] < 5) g_drawn[k][g_count[k]++] = part; }
static const void* Component(int k) { char* part = *(char**)g_parts[k].Slot; return part ? part + (k == 11 ? 0x268 : 0) : 0; }   // the CEngineComponent in a part; only CEnginePrimitiveRenderer has another base before it
extern "C" void* __fastcall GetSystem() { return g_system; }
extern "C" void __fastcall AddCallback(void* display, void*, void* callback) { CHECK(display == g_display && callback == g_self + 12 && g_engine == g_self); Log("callback"); }
extern "C" double __fastcall GetTime() { return 1234.5; }
static void __fastcall Uninitialise(void* self) { CHECK(self == g_self); Log("uninitialise"); }
static bool g_unknown; static char g_scene[8];                              // another definition of the surroundings, held before
static void __fastcall DeleteAny(void* d) { if (d == g_scene) Log("scene"); else DeleteDefinition(d); }
extern "C" void** __fastcall FindDefinition(void* manager, void*, void** result, Text** name, long index)
{
    CHECK(manager == g_manager && index == 1); LogF("find-%s", (*name)->Chars); int k = strcmp((*name)->Chars, "ENGINE") ? 1 : 0; CHECK(!k || !strcmp((*name)->Chars, "ENVIRONMENT")); *result = 0; if (!g_unknown) { *result = g_defs[k]; ++At<long>(g_defs[k], 4); } return result;
}
class CDefinitionManager { public: template<class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; template<class T> bool GetDef(const CCharString& name, long index, CDefPointer<const T>* out) const; };
template<> bool CDefinitionManager::GetDef(const CCharString& name, CDefPointer<const CEngineVideoOptionsDef>* out) const { CHECK((char*)this == g_manager); LogF("%s-%x", (*(Text**)&name)->Chars, (char*)out - g_self); return true; }
#pragma comment(linker, "/alternatename:?GPDefinitionManager@NEngineInternal@@3PBVCDefinitionManager@@B=_g_definitionManager")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_g_renderManager")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_g_shaderManager")
#pragma comment(linker, "/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_g_displayManager")
#pragma comment(linker, "/alternatename:?GPInputManager@NEngineInternal@@3PAVCInputManager@@A=_g_inputManager")
#pragma comment(linker, "/alternatename:?GPEngine@NEngineInternal@@3PAVCEngine@@A=_g_engine")
#pragma comment(linker, "/alternatename:?GPEngineDef@NEngineInternal@@3PBVCEngineDef@@B=_g_engineDef")
#pragma comment(linker, "/alternatename:?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B=_g_environmentDef")
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_g_shader")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@MakeBase@4")
#pragma comment(linker, "/alternatename:?AddRenderLayer@CEngine@@AAEAAVCEngineLayerRenderer@@PAV2@@Z=@AddLayer@12")
#pragma comment(linker, "/alternatename:?AddComponent@CEngineLayerRenderer@@QAEXPAVCEngineComponent@@@Z=@AddPart@12")
#pragma comment(linker, "/alternatename:?GFGetSystemManager@@YIPAVCSystemManager@@XZ=@GetSystem@0")
#pragma comment(linker, "/alternatename:?AddDeviceResetCallback@CDisplayManager@@QAEXPAVCDeviceResetCallback@@@Z=@AddCallback@12")
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@GetTime@0")
#pragma comment(linker, "/alternatename:?GetPDefFromClassIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@J@Z=@FindDefinition@20")
#define IS(type, offset, value) CHECK(At<type>(g_self, offset) == (value))
template<class T> static void Lookup(int k, const char* text)               // the row's own copy of GetDef<T>(name, index, out)
{
    for (int i = 0; i < 24; ++i) {
        SetDefinitions(i & 1); g_unknown = (i & 2) != 0; int kind = (i >> 2) % 3, index = i < 12 ? 1 : 0; void* before = kind == 2 ? g_defs[2] : kind ? g_defs[k] : 0; if (kind) ++At<long>(before, 4); void* out = before; Text* name; NewText(&name, text); char want[40];
        bool done = index && !g_unknown; CHECK(((CDefinitionManager*)g_manager)->GetDef(*(const CCharString*)&name, index, (CDefPointer<const T>*)&out) == done); CHECK(out == (done ? g_defs[k] : before)); sprintf(want, index ? "find-%s %s" : "", text, done && kind == 2 && !g_others ? "gone2 " : ""); EXPECT(want);
        if (out) --At<long>(out, 4); CHECK(DefinitionsFree()); FreeString(&name);
    }
}
int main()
{
    int i, j, k; for (i = 0; i < 90; ++i) g_selfTable[i] = (void*)Wrong; g_selfTable[85] = (void*)Uninitialise; g_heap = (char*)malloc(0x1000 * 64); g_init = (CEngineInit*)g_initData; At<void*>(g_system, 0x58) = g_input; At<void*>(g_system, 0x60) = g_display;
    Lookup<CEngineDef>(0, "ENGINE"); Lookup<CEnvironmentDef>(1, "ENVIRONMENT");
    for (k = 0; k < 256; ++k) {
        bool manager = (k & 1) != 0, held = (k & 16) != 0; g_flags = (manager && k & 2 ? 1 : 0) | (k & 4 ? 4 : 0) | 0xF0; g_noMemory = (k & 8) != 0; g_unknown = (k & 32) != 0; bool world = (g_flags & 1) != 0, scene = (k & 128) != 0; SetDefinitions(k >> 6 & 1);
        memset(g_self, 0x55, sizeof g_self); At<void*>(g_self, 0) = g_selfTable; At<void*>(g_self, 0x11C) = held ? g_defs[2] : 0; if (held) ++At<long>(g_defs[2], 4); At<void*>(g_self, 0x118) = scene ? g_scene : 0; if (scene) { At<void*>(g_scene, 0) = g_defTable; At<long>(g_scene, 4) = 1; }
        At<void*>(g_initData, 0) = manager ? g_manager : 0; At<void*>(g_initData, 8) = g_shader + 1; At<int>(g_initData, 0x60) = g_flags; memset(g_heap, 0x77, 0x1000 * 64); memset(g_count, 0, sizeof g_count);
        for (i = 0; i < 27; ++i) *(void**)g_parts[i].Slot = 0; g_added = g_layer = 0; g_engineDef = g_environmentDef = 0;
        char want[400]; sprintf(want, "uninitialise %s%s%scallback memory custom %s", manager ? "find-ENGINE " : "", manager && held && !g_unknown && !g_others ? "gone2 " : "", manager ? "ENGINE_VIDEO_OPTIONS_LOW-120 ENGINE_VIDEO_OPTIONS_NORMAL-124 ENGINE_VIDEO_OPTIONS_HIGH-128 ENGINE_VIDEO_OPTIONS_HIGHEST-12c " : "", world ? scene && !g_unknown ? "find-ENVIRONMENT scene " : "find-ENVIRONMENT " : "");
        g_defTable[1] = (void*)DeleteAny; CHECK(Function(g_self, 0, g_initData)); EXPECT(want); CHECK(g_added == (world ? 27 : 18) && g_layer == 34 && g_strings == 0);
        for (i = 0; i < 34; ++i) { const char* p = g_layers[i].Parts; for (j = 0; *p; ) { int part = strtol(p, (char**)&p, 10); CHECK(j < g_count[i] && g_drawn[i][j] == Component(part)); ++j; } CHECK(g_count[i] == j); }
        void* def = manager && !g_unknown ? g_defs[0] : held ? g_defs[2] : 0; CHECK(At<void*>(g_self, 0x11C) == def && g_engineDef == (manager ? def : 0)); void* environment = world && !g_unknown ? g_defs[1] : scene ? g_scene : 0; CHECK(At<void*>(g_self, 0x118) == environment && g_environmentDef == (world ? environment : 0) && (!scene || At<long>(g_scene, 4) == (environment == g_scene)));
        if (def) --At<long>(def, 4); if (environment && environment != g_scene) --At<long>(environment, 4); CHECK(DefinitionsFree());
        CHECK(g_definitionManager == At<void*>(g_initData, 0) && g_renderManager == g_shader + 1 && g_shaderManager == g_shader && g_displayManager == g_display && g_inputManager == g_input && g_engine == g_self);
        IS(double, 0x98, 0); IS(double, 0xA0, 0); IS(char, 0xBC, 0); IS(char, 0x10, 0); IS(char, 0x11, 1); IS(char, 0x13, 1); IS(char, 0xBD, 1); IS(char, 0x84, 1); IS(int, 0x88, 0); IS(int, 0x8C, 0); IS(int, 0x90, 0); IS(int, 0xB0, 15); IS(char, 0xB4, 0); IS(int, 0x158, 2); IS(char, 0x18, 1);
        IS(float, 0x20, 20.0f); IS(int, 0x1C, 0); IS(char, 0x24, 0); IS(float, 0x28, 2.5f); IS(float, 0x2C, 1.0f / 15.0f); IS(float, 0x30, 0.1f); IS(float, 0x34, 7.0f); IS(char, 0x38, 0); IS(char, 0x39, 0); IS(int, 0xB8, 3); IS(char, 0xF8, 0); IS(char, 0xF9, 1); IS(int, 0xFC, 0); IS(float, 0x100, 10.0f); IS(float, 0x104, 3.0f); IS(float, 0x108, 10.0f); IS(double, 0x110, 1234.5);
        if (g_fails > 20) break;
    }
    printf(g_fails ? "00b26360_TEST FAIL\n" : "00b26360_TEST PASS\n");
    return g_fails ? 1 : 0;
}
