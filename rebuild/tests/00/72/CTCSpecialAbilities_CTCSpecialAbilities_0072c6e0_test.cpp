// Behaviour test for 0x0072C6E0: the constructor of CTCSpecialAbilities builds the component for the owner, sets its class table, clears the flags and the current ability, makes the empty
// list of undead followers (one node that points to itself), keeps the owner and asks the empty ability vector for 20 entries that are true. The test links the object of the row;
// what the function does not call shares one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
static char g_owner[16];
static const void* g_place; static unsigned int g_number; static int g_value;
// the C library's names: while the constructor runs, malloc gives the node and looks whether the list's pointer is empty by then; at other times it serves the library itself
static bool g_running = false; static int g_empty = -1, g_nodes = 0; static unsigned int g_size = 0, g_used = 0;
static void* g_node[7]; static double g_arena[0x4000];
extern "C" void* __cdecl malloc(unsigned int size)
{
    if (g_running) { ++g_nodes; g_size = size; g_empty = *(int*)(g_object + 0x14); return g_node; }
    void* block = g_arena + g_used; g_used += (size + 7) / 8; return g_used <= 0x4000 ? block : 0;
}
extern "C" void __cdecl free(void*) { }
extern "C" void* __fastcall ConstructBase(void* component, int, void* owner) { Note("base", component); Note("owner", owner); return component; }
extern "C" void __fastcall FillInsert(void* vector, int, const void* place, unsigned int number, const unsigned char* value) { Note("fill insert", vector); g_place = place; g_number = number; g_value = *value; }
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=@ConstructBase@12")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@_NV?$allocator@_N@std@@@std@@QAEXPA_NIAB_N@Z=@FillInsert@20")
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCSpecialAbilities@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCSpecialAbilities@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCSpecialAbilities@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCSpecialAbilities@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCSpecialAbilities@@EAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCSpecialAbilities@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCSpecialAbilities@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCSpecialAbilities@@UAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CTCSpecialAbilities@@UAE@XZ=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall Construct(void* object, int, void* owner);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@Construct@12=??0CTCSpecialAbilities@@QAE@AAVCThing@@@Z")
extern "C" const void* const ClassTable[];
#pragma comment(linker, "/alternatename:_ClassTable=??_7CTCSpecialAbilities@@6B@")

static int Word(int offset) { return *(int*)(g_object + offset); }

static const char* Run()
{
    std::memset(g_object, 0x5a, sizeof g_object);
    g_place = g_object; g_number = 0; g_value = -1;
    std::memset(g_node, 0x5a, sizeof g_node);
    g_running = true;
    void* result = Construct(g_object, 0, g_owner);
    g_running = false;
    if (result != g_object) return "result";
    if (g_count != 3 || g_other != 0 || std::strcmp(g_events[0].What, "base") != 0 || g_events[0].Where != g_object || g_events[1].Where != g_owner
        || std::strcmp(g_events[2].What, "fill insert") != 0) return "calls";
    if (*(const void* const* const*)g_object != ClassTable) return "class table";
    if (Word(0xc) != 0x5a5a0000 || Word(0x10) != 0) return "flags, current ability";
    if (g_nodes != 1 || g_size != sizeof g_node || g_empty != 0 || *(void***)(g_object + 0x14) != g_node || g_node[0] != g_node || g_node[1] != g_node || g_node[2] != (void*)0x5a5a5a5a) return "list of followers";
    if (*(void**)(g_object + 0x18) != g_owner) return "creature";
    if (Word(0x1c) != 0 || Word(0x20) != 0 || Word(0x24) != 0 || g_events[2].Where != g_object + 0x1c || g_place != 0 || g_number != 20 || g_value != 1) return "abilities";
    if (Word(4) != 0x5a5a5a5a || Word(8) != 0x5a5a5a5a || Word(0x28) != 0x5a5a5a5a) return "a place next to the members";
    return 0;
}

int main()
{
    const char* wrong = Run();
    if (wrong != 0) { std::printf("0072c6e0_TEST FAIL %s\n", wrong); return 1; }
    std::printf("0072c6e0_TEST PASS\n");
    return 0;
}
