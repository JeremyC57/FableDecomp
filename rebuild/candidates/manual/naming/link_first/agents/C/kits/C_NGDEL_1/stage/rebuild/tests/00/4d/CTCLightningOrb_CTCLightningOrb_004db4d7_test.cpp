// Behaviour test for 0x004DB4D7: the constructor of CTCLightningOrb builds the component for the owner, then the intelligent pointers PParent and PTarget, sets the class tables and
// the members. The test links the object of the row; the functions that only the class tables name share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x80], g_owner[16];
struct Event { const char* What; const void* Where; const void* Value; };
static Event g_events[8];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where, const void* value) { if (g_count < 8) { g_events[g_count].What = what; g_events[g_count].Where = where; g_events[g_count].Value = value; } ++g_count; }
static const void* const g_baseTable[1] = { 0 };   // what the called constructors write; the function has to write its own tables after the calls
extern "C" void* __fastcall ConstructBase(void* component, int, void* owner) { Note("base", component, owner); *(const void**)component = g_baseTable; return component; }
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=@ConstructBase@12")
extern "C" void* __fastcall ConstructPointer(void* pointer) { Note("pointer", pointer, 0); *(const void**)pointer = g_baseTable; return pointer; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@ConstructPointer@4")
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCLightningOrb@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCLightningOrb@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCLightningOrb@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCLightningOrb@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCLightningOrb@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCLightningOrb@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCTCLightningOrb@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CTCLightningOrb@@UAE@XZ=_Unused")
void __cdecl operator delete(void*) { ++g_other; }
extern "C" void* __fastcall Construct(void* object, int, void* owner);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@Construct@12=??0CTCLightningOrb@@QAE@AAVCThing@@@Z")
extern "C" const void* const OrbTable[];
#pragma comment(linker, "/alternatename:_OrbTable=??_7CTCLightningOrb@@6B@")
extern "C" const void* const PointerTable[];
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThing@@@@6B@")

static int Word(int offset) { return *(int*)(g_object + offset); }
static bool Is(int i, const char* what, int offset, const void* value) { return std::strcmp(g_events[i].What, what) == 0 && g_events[i].Where == g_object + offset && g_events[i].Value == value; }
static const char* Run()
{
    std::memset(g_object, 0x5a, sizeof g_object);
    if (Construct(g_object, 0, g_owner) != g_object) return "result";
    if (g_count != 3 || g_other != 0 || !Is(0, "base", 0, g_owner) || !Is(1, "pointer", 0xc, 0) || !Is(2, "pointer", 0x14, 0)) return "calls";
    if (*(const void**)g_object != OrbTable || *(const void**)(g_object + 0xc) != PointerTable || *(const void**)(g_object + 0x14) != PointerTable) return "class tables";
    if (Word(0x1c) != 0 || Word(0x20) != -1 || Word(0x24) != -1 || Word(0x28) != 1 || Word(0x2c) != 0 || Word(0x30) != 0) return "PDef, Timer, LifeTime, NumFramesForSplineTraversal, PSpline";
    if (Word(4) != 0x5a5a5a5a || Word(8) != 0x5a5a5a5a || Word(0x10) != 0x5a5a5a5a || Word(0x18) != 0x5a5a5a5a || Word(0x34) != 0x5a5a5a5a) return "a place next to the members";
    return 0;
}

int main()
{
    const char* fault = Run();
    if (fault) { std::printf("004db4d7_TEST FAIL (%s)\n", fault); return 1; }
    std::printf("004db4d7_TEST PASS\n");
    return 0;
}
