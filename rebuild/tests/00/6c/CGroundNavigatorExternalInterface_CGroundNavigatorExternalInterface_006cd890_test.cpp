// Links the row's object: the constructor of CGroundNavigatorExternalInterface. Its table, the creature (+4) and the width extension (+8): the float
// at +0x30 of the creature's navigation definition, plus 0.1 for a creature whose byte at +0x10 is 2. The obstacle list of the creature goes once into AgentLists. The
// lookup of the definition and the string functions are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_components[8];
static long g_interfaces[8][2]; static unsigned char g_creature[0x100];
static void Interfaces(const long* types, int n)                     // the interface map (+0x44) of the creature and its bit 7 (+0x20)
{
    int i; std::memset(g_creature, 0x5A, sizeof(g_creature)); At<long>(g_creature, 0x20) = 0; At<void*>(g_creature, 0x44) = g_interfaces; At<void*>(g_creature, 0x48) = g_interfaces + n;
    for (i = 0; i < n; ++i) { g_interfaces[i][0] = types[i]; g_interfaces[i][1] = (long)(g_components + i); if (types[i] == 7) At<long>(g_creature, 0x20) |= 0x80; else if (types[i] < 32) At<long>(g_creature, 0x20) |= 1 << types[i]; }
}
struct Def { void** Table; long References; long Fill[5]; void* Manager; long Rest[16]; };       // a definition: table, count, +0x1C the definition manager
static long g_deletes = 0; static const void* g_deletedDef = 0;
static int __fastcall WrongSlot(void*, int) { CHECK(!"slot"); return 0; }
static void __fastcall DeleteDef(Def* self, int) { CHECK(self->References == 0); ++g_deletes; g_deletedDef = self; }
static int g_strings = 0, g_stringsGone = 0; static const char* g_text;
extern "C" const char** __fastcall StringMake(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_strings; g_text = text; *self = text; return self; }
extern "C" void __fastcall StringGone(const char** self, int) { ++g_stringsGone; *self = 0; }
struct Link { Link *Next, *Previous; void* Value; };
extern "C" void* NavigatorTable[]; extern "C" { Link* AgentLists; }
extern "C" void* __fastcall Row(void* self, int, void* creature);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=??0CGroundNavigatorExternalInterface@@QAE@AAVCThingCreatureBase@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?AgentLists@CNavigatorExternalInterface@@1V?$list@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@A=_AgentLists")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_GCNavigatorExternalInterface@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?Clone@CGroundNavigatorExternalInterface@@UBEPAVCNavigatorExternalInterface@@XZ=_Never")
#pragma comment(linker, "/alternatename:??_GCGroundNavigatorExternalInterface@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?GetForwardNavigationWidthExtension@CGroundNavigatorExternalInterface@@UBEMXZ=_Never")
#pragma comment(linker, "/alternatename:?IsDead@CGroundNavigatorExternalInterface@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsPlayer@CGroundNavigatorExternalInterface@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetMaxPathCost@CGroundNavigatorExternalInterface@@UBEMXZ=_Never")
#pragma comment(linker, "/alternatename:?GetMinPathCost@CGroundNavigatorExternalInterface@@UBEMXZ=_Never")
#pragma comment(linker, "/alternatename:?GetConstantFPS@CGroundNavigatorExternalInterface@@UBEJXZ=_Never")
#pragma comment(linker, "/alternatename:?GetNavigationLevelAt@CGroundNavigatorExternalInterface@@UBEJABVC3DVector@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetProximityForDirectApproach@CGroundNavigatorExternalInterface@@UBEMXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPThingToNotAvoid@CGroundNavigatorExternalInterface@@UBEPBVCSteeringAgent@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetNavigatorObstacles@CGroundNavigatorExternalInterface@@UBEABV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetNavigatorObstacles@CGroundNavigatorExternalInterface@@UAEAAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@XZ=_Never")
#pragma comment(linker, "/alternatename:?PeekNavigatorMaxSpeed@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@@Z=_Never")
#pragma comment(linker, "/alternatename:?PeekNavigatorPosition3D@CGroundNavigatorExternalInterface@@UBE?AVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?PeekNavigatorPosition2D@CGroundNavigatorExternalInterface@@UBE?AVC2DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?PeekNavigatorOrientation@CGroundNavigatorExternalInterface@@UBE?AVC2DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?PeekNavigatorRadius@CGroundNavigatorExternalInterface@@UBEM_N@Z=_Never")
#pragma comment(linker, "/alternatename:?FindPosZAtIncludingThemes@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@_N@Z=_Never")
#pragma comment(linker, "/alternatename:?FindPosZAt@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@_N@Z=_Never")
#pragma comment(linker, "/alternatename:?GetThemeHeightAt@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetTerrainHeightAt@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetTerrainDesirabilityAt@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsMovementBlockedAt@CGroundNavigatorExternalInterface@@UBE_NABVC3DVector@@0AA_N1@Z=_Never")
#pragma comment(linker, "/alternatename:??1CGroundNavigatorExternalInterface@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:_NavigatorTable=??_7CGroundNavigatorExternalInterface@@6B@")
static Def g_base, g_navigation; static long g_index = 4711; static char g_manager;
static long* __fastcall FindSub(Def* self, int, const char** name) { CHECK(self == &g_base && std::strcmp(*name, "CCreatureNavigationDef") == 0); return &g_index; }
extern "C" Def** __fastcall DefOf(void* self, int, Def** result, long index) { CHECK(self == &g_manager && index == 4711); ++g_navigation.References; *result = &g_navigation; return result; }
int main()
{
    static const long with[3] = { 2, 7, 11 }, without[2] = { 2, 11 }; void* table[24]; Link header, link[3]; int c, i, n, before = Live();
    for (i = 0; i < 24; ++i) table[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; table[0x38 / 4] = (void*)FindSub;
    for (c = 0; c < 48; ++c) {                                       // an obstacle list or none; the definition held or not; the byte at +0x10; the list of lists: empty, two others, with this one in front or behind
        bool has = (c & 1) != 0, held = (c & 2) != 0; int kind = c >> 2 & 3, lists = c >> 4; float self[4], width; void* mine = has ? g_components + 1 + 0x40 : 0; int links = lists == 0 ? 0 : 2, there;
        if (has) Interfaces(with, 3); else Interfaces(without, 2);
        std::memset(&g_base, 0, sizeof(g_base)); std::memset(&g_navigation, 0, sizeof(g_navigation)); g_base.Table = g_navigation.Table = table; g_base.References = 5; g_base.Manager = &g_manager; g_navigation.References = held; At<float>(&g_navigation, 0x30) = 0.25f + c; At<float>(&g_navigation, 0x34) = 99; At<float>(&g_navigation, 0x2C) = 98;
        At<void*>(g_creature, 0x70) = &g_base; g_creature[0x10] = (unsigned char)(kind + 1); g_deletes = 0; g_strings = g_stringsGone = 0;
        header.Next = header.Previous = &header; header.Value = mine; AgentLists = &header;
        for (i = 0; i < links; ++i) { link[i].Value = Row; link[i].Next = &header; link[i].Previous = header.Previous; header.Previous->Next = link + i; header.Previous = link + i; }
        if (lists == 2) link[held].Value = mine; there = lists == 2;
        for (i = 0; i < 4; ++i) self[i] = 7777;
        CHECK(Row(self, 0, g_creature) == self); CHECK(At<void**>(self, 0) == NavigatorTable && At<void*>(self, 4) == g_creature && self[3] == 7777);
        width = 0.25f + c; CHECK(self[2] - (kind == 1 ? width + 0.1f : width) < 0.00001f && self[2] - (kind == 1 ? width + 0.1f : width) > -0.00001f);
        n = 0; { Link* l; for (l = header.Next; l != &header; l = l->Next) { ++n; CHECK(l->Next->Previous == l && l->Previous->Next == l); } }
        CHECK(n == links + !there); CHECK(Live() == before + !there);
        if (!there) { CHECK(IsBlock(header.Previous, 12) && header.Previous->Value == mine); free(header.Previous); }
        CHECK(g_navigation.References == held && g_deletes == !held && g_base.References == 5 && g_strings == 1 && g_stringsGone == 1 && g_wrong == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006cd890_TEST PASS\n");
    return 0;
}
