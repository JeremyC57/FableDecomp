// Behaviour test for 0x007EBDD0: CTCActionUseBed::~CTCActionUseBed() -- leaves the list of the components with a global update
// It links the row's own object. Expected from the code of Fable.exe: the component leaves the list of the global updates, both pointers go, the second first, the definition of the base part is let go, and the destructor of CTCBase comes last.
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
#pragma comment(linker, "/alternatename:_Table0=??_7CTCActionUseBed@@6B@")
extern "C" void __fastcall Function(void* object);
// A counted definition: the class table, then the count; slot 1 runs when the last one lets go.
struct Def { void** Table; long Count; };
static void __fastcall Wrong(void*) { CHECK(false); }
static void __fastcall Delete(Def* def) { sprintf(g_log + strlen(g_log), "def:%ld ", def->Count); }
static void* g_defTable[] = { (void*)Wrong, (void*)Delete, (void*)Wrong };
extern "C" void __fastcall Remove(void* object) { Log("remove", object); CHECK(At<void**>(object, 0) == Table0); }
#pragma comment(linker, "/alternatename:?RemoveFromGlobalTCs@CTCBase@@QAEXXZ=@Remove@4")
extern "C" void __fastcall PointerGone(void* pointer) { Log("pointer", pointer); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerGone@4")
extern "C" void __fastcall BaseGone(void* object) { Log("base", object); }
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@BaseGone@4")
#pragma comment(linker, "/alternatename:@Function@4=??1CTCActionUseBed@@UAE@XZ")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CTCActionUseBase@@QAE@AAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCActionUseBed@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCActionUseBase@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWhenToActivate@CTCActionUseBase@@UBE?AW4EWhenToActivate@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCActionUseBed@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCActionUseBed@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess@CTCActionUseBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUsableWhileThingPerformingAction@CTCActionUseBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnActionUse@CTCActionUseBed@@UAEXAAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCActionUseBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCActionUseBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCActionUseBed@@UAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
void operator delete(void*) { CHECK(false); }
int main()
{
    for (int count = 0; count < 4; ++count) {
        memset(g_object, 0, sizeof g_object); static Def def; def.Table = g_defTable; def.Count = count; At<Def*>(g_object, 0xC) = count ? &def : 0;
        Function(g_object); EXPECT(count == 1 ? "remove+0 pointer+2b pointer+23 def:0 base+0 " : "remove+0 pointer+2b pointer+23 base+0 "); CHECK(!count || def.Count == count - 1);
    }
    printf(g_fails ? "007ebdd0_TEST FAIL\n" : "007ebdd0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
