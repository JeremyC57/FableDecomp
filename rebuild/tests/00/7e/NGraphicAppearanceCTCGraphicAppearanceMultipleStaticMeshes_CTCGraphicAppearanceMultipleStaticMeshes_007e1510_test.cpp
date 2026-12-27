// Behaviour test for 0x007E1510: NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes::~CTCGraphicAppearanceMultipleStaticMeshes() -- leaves the graphic appearance of the thing, unless the
// It links the row's own object. Expected from the code of Fable.exe: a living thing: the component leaves its graphic appearance; then the definition is let go, the memory of the vector is freed, and the base class comes last.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024]; static char g_object[0x300], g_thing[0x100], g_graphic[0x80];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_object)); }      // with the offset in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* Table0[];
#pragma comment(linker, "/alternatename:_Table0=??_7CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@6BCTCBase@@@")
extern "C" void* Table1[];
#pragma comment(linker, "/alternatename:_Table1=??_7CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@6BCAGraphicAppearanceComponent@1@@")
extern "C" void* Table2[];
#pragma comment(linker, "/alternatename:_Table2=??_7CAGraphicAppearanceComponent@NGraphicAppearance@@6B@")
extern "C" void __fastcall Function(void* object);
extern "C" void __fastcall Unregister(void* graphic, void*, void* component) { Log("unregister", component); CHECK(graphic == g_graphic && At<void**>(g_object, 0) == Table0 && At<void**>(component, 0) == Table1); }
#pragma comment(linker, "/alternatename:?UnregisterComponent@CTCGraphicAppearance@NGraphicAppearance@@QAEXAAVCAGraphicAppearanceComponent@2@@Z=@Unregister@12")
extern "C" void __fastcall BaseGone(void* object) { Log("base", object); CHECK(At<void**>(object, 0xC) == Table2); }
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@BaseGone@4")
// A counted definition: the class table, then the count; slot 1 runs when the last one lets go.
struct Def { void** Table; long Count; };
static void __fastcall Wrong(void*) { CHECK(false); }
static void __fastcall Delete(Def* def) { sprintf(g_log + strlen(g_log), "def:%ld ", def->Count); }
static void* g_defTable[] = { (void*)Wrong, (void*)Delete, (void*)Wrong };
// The C library's free, replaced for this program: it notes the block and leaves the memory alone.
extern "C" void __cdecl free(void* block) { if (block && (unsigned)(size_t)block < 0x10000) sprintf(g_log + strlen(g_log), "free:%x ", (unsigned)(size_t)block); }      // only the blocks of this test
void operator delete(void* block) { if (block) sprintf(g_log + strlen(g_log), "delete:%x ", (unsigned)(size_t)block); }
#pragma comment(linker, "/alternatename:@Function@4=??1CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UAE@XZ")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMeshesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetMeshesUsed@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetTexturesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAppearanceSentEveryRenderFrame@CAGraphicAppearanceComponent@NGraphicAppearance@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAppearanceClear@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAppearanceDraw@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UAE_NAAVCTCGraphicAppearance@2@ABVCGraphicAppearanceDrawInfo@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
int main()
{
    At<void*>(g_thing, 0x64) = g_graphic;
    for (int k = 0; k < 16; ++k) {
        bool dead = (k & 1) != 0; memset(g_object, 0, sizeof g_object); At<void*>(g_object, 4) = g_thing; g_thing[0x91] = dead ? (char)0xFF : (char)0xFE; char want[256]; strcpy(want, dead ? "" : "unregister+c ");
        static Def def0; def0.Table = g_defTable; int count0 = k >> 1 & 3; def0.Count = count0; At<Def*>(g_object, 0x1C) = count0 ? &def0 : 0; if (count0 == 1) strcat(want, "def:0 ");             // none, the last one, or one of several
        At<void*>(g_object, 0x10) = (k & 8) ? (void*)0x5100 : 0; if ((k & 8)) strcat(want, "free:5100 ");
        Function(g_object); strcat(want, "base+0 "); EXPECT(want);
        CHECK(!count0 || def0.Count == count0 - 1);
    }
    printf(g_fails ? "007e1510_TEST FAIL\n" : "007e1510_TEST PASS\n");
    return g_fails ? 1 : 0;
}
