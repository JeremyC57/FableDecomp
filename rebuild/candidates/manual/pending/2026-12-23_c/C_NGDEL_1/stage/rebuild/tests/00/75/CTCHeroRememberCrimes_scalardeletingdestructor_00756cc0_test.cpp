// Behaviour test for 0x00756CC0: the deleting destructor of CTCHeroRememberCrimes ends the object's parts in the order listed below, each at its place, frees the object only when bit 0 of the
// flags is set, and returns the object. The test links the object of the row; the row's unit also writes the constructor and the class table, so the other functions
// they refer to share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
static const void*& Word(int offset) { return *(const void**)(g_object + offset); }
extern "C" void __fastcall Destroy0(void* object) { Note("~CTCBase", object); }
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@Destroy0@4")
extern "C" void __cdecl free(void* block) { Note("free", block); }   // the C library's name: the container memory comes from malloc
// the tree of the map: the header node stands at +0x0C of the object, the number of entries at +0x10; the root is at +4 of the header node, left and right at +8 and +0x0C
static const void* g_header[4];
static char g_root[16];
extern "C" void __fastcall EraseTree(void* map, int, void* node) { Note("tree of", map); Note("tree from", node); }
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@2@@Z=@EraseTree@12")
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCHeroRememberCrimes@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCHeroRememberCrimes@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCHeroRememberCrimes@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCHeroRememberCrimes@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCHeroRememberCrimes@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCHeroRememberCrimes@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCHeroRememberCrimes@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCTCHeroRememberCrimes@@UAEPAXI@Z")

static const Event kExpected[] = {
    { "tree of", g_object + 0xc },
    { "tree from", g_root },
    { "free", g_header },
    { "~CTCBase", g_object },
};

static void Prepare()
{
    std::memset(g_object, 0, sizeof g_object);
    g_count = 0;
    g_header[0] = 0; g_header[1] = g_root; g_header[2] = g_header[3] = g_root; Word(0xc) = g_header; Word(0x10) = (const void*)3;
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
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Same(kExpected, count, false) || !(g_header[1] == 0 && g_header[2] == g_header && g_header[3] == g_header && Word(0x10) == 0)) { std::printf("00756cc0_TEST FAIL without the flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Same(kExpected, count, false) || !(g_header[1] == 0 && g_header[2] == g_header && g_header[3] == g_header && Word(0x10) == 0)) { std::printf("00756cc0_TEST FAIL with another flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kExpected, count, true) || !(g_header[1] == 0 && g_header[2] == g_header && g_header[3] == g_header && Word(0x10) == 0)) { std::printf("00756cc0_TEST FAIL with the flag\n"); return 1; }
    // an empty map: its header node is freed, no entry is ended; without a header node nothing is freed
    Prepare(); Word(0x10) = 0; DeletingDestructor(g_object, 0, 0);
    if (g_count != 2 || std::strcmp(g_events[0].What, "free") != 0 || g_events[0].Where != g_header) { std::printf("00756cc0_TEST FAIL empty map\n"); return 1; }
    Prepare(); Word(0x10) = 0; Word(0xc) = 0; DeletingDestructor(g_object, 0, 0);
    if (g_count != 1) { std::printf("00756cc0_TEST FAIL no header node\n"); return 1; }
    std::printf("PASS_00756cc0\n");
    return 0;
}
