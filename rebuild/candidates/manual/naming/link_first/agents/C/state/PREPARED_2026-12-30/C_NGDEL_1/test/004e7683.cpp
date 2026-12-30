// Behaviour test for 0x004E7683: the deleting destructor of CTCLightningNode ends the object's parts in the order listed below, each at its place, frees the object only when bit 0 of the
// flags is set, and returns the object. The test links the object of the row; the row's unit is the file of the destructor and also writes the class table, so the other functions
// they refer to share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
static const void*& Word(int offset) { return *(const void**)(g_object + offset); }
extern "C" void __fastcall Destroy0(void* object) { Note("~vector", object); }
#pragma comment(linker, "/alternatename:??1?$vector@V?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@V?$allocator@V?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@@std@@@std@@QAE@XZ=@Destroy0@4")
extern "C" void __fastcall Destroy1(void* object) { Note("~CBaseIntelligentPointer", object); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@Destroy1@4")
extern "C" void __fastcall Destroy2(void* object) { Note("~CTCBase", object); }
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@Destroy2@4")
// the definition the node points to: class table, count of references; slot 1 of the table ends it
struct Definition { const void* const* Table; int Count; };
static void __fastcall EndDefinition(void* definition) { Note("definition", definition); }
static const void* const g_definitionTable[2] = { 0, (const void*)&EndDefinition };
static Definition g_definition;
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCLightningNode@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCLightningNode@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCLightningNode@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCLightningNode@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCLightningNode@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCLightningNode@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCLightningNode@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCTCLightningNode@@UAEPAXI@Z")

static const Event kExpected[] = {
    { "~vector", g_object + 0x2c },
    { "definition", &g_definition },
    { "~CBaseIntelligentPointer", g_object + 0x1c },
    { "~CBaseIntelligentPointer", g_object + 0x14 },
    { "~CBaseIntelligentPointer", g_object + 0xc },
    { "~CTCBase", g_object },
};

static void Prepare()
{
    std::memset(g_object, 0, sizeof g_object);
    g_count = 0;
    g_definition.Table = g_definitionTable; g_definition.Count = 1; Word(0x24) = &g_definition;
}

static bool Same(const Event* expected, int count, bool deleted)
{
    if (g_count != count + (deleted ? 1 : 0) || g_other != 0) return false;
    for (int i = 0; i < count; ++i)
        if (std::strcmp(g_events[i].What, expected[i].What) != 0 || (expected[i].Where != 0 && g_events[i].Where != expected[i].Where)) return false;
    return !deleted || (std::strcmp(g_events[count].What, "operator delete") == 0 && g_events[count].Where == g_object);
}

int main()
{
    const int count = sizeof kExpected / sizeof kExpected[0];
    Prepare();
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Same(kExpected, count, false) || !(Word(0x24) == 0)) { std::printf("004e7683_TEST FAIL without the flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Same(kExpected, count, false) || !(Word(0x24) == 0)) { std::printf("004e7683_TEST FAIL with another flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kExpected, count, true) || !(Word(0x24) == 0)) { std::printf("004e7683_TEST FAIL with the flag\n"); return 1; }
    // a definition with a second owner stays, one reference lower
    Prepare(); g_definition.Count = 3; DeletingDestructor(g_object, 0, 0);
    if (g_definition.Count != 2 || g_count != 5 || std::strcmp(g_events[1].What, "~CBaseIntelligentPointer") != 0) { std::printf("004e7683_TEST FAIL shared definition\n"); return 1; }
    // no definition
    Prepare(); Word(0x24) = 0; DeletingDestructor(g_object, 0, 0);
    if (g_count != 5 || std::strcmp(g_events[1].What, "~CBaseIntelligentPointer") != 0) { std::printf("004e7683_TEST FAIL no definition\n"); return 1; }
    std::printf("AUTO_TINY_004e7683_TEST PASS\n");
    return 0;
}
