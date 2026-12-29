// Links the row's object: CGroundNavigatorExternalInterface::GetPNavigatorObstacles. The list at +0x40 of the creature's CTCCreatureNavigation (interface 7), or null
// when the creature has none.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_components[8];
static long g_interfaces[8][2]; static unsigned char g_creature[0x100];
static void Interfaces(const long* types, int n)                     // the interface map (+0x44) of the creature and its bit 7 (+0x20)
{
    int i; std::memset(g_creature, 0x5A, sizeof(g_creature)); At<long>(g_creature, 0x20) = 0; At<void*>(g_creature, 0x44) = g_interfaces; At<void*>(g_creature, 0x48) = g_interfaces + n;
    for (i = 0; i < n; ++i) { g_interfaces[i][0] = types[i]; g_interfaces[i][1] = (long)(g_components + i); if (types[i] == 7) At<long>(g_creature, 0x20) |= 0x80; else if (types[i] < 32) At<long>(g_creature, 0x20) |= 1 << types[i]; }
}
extern "C" void* __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?GetPNavigatorObstacles@CGroundNavigatorExternalInterface@@UAEPAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@XZ")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCNavigatorExternalInterface@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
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
#pragma comment(linker, "/alternatename:?AgentLists@CNavigatorExternalInterface@@1V?$list@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@A=_Never")
#pragma comment(linker, "/alternatename:??1CGroundNavigatorExternalInterface@@UAE@XZ=_Never")
int main()
{
    static const long sets[7][6] = { { 7 }, { 3, 7 }, { 7, 9, 300 }, { 1, 2, 5, 7, 8 }, { 0, 1, 2, 3, 4, 7 }, { 3, 6, 8, 40 }, { 0 } }; static const int sizes[7] = { 1, 2, 3, 5, 6, 4, 0 }, places[7] = { 0, 1, 0, 3, 5, -1, -1 };
    int i; void* self[3]; self[0] = 0; self[1] = g_creature; self[2] = 0;
    for (i = 0; i < 7; ++i) { Interfaces(sets[i], sizes[i]); CHECK(Row(self, 0) == (places[i] < 0 ? 0 : g_components + places[i] + 0x40)); CHECK(self[0] == 0 && self[1] == g_creature && self[2] == 0); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006cd7b0_TEST PASS\n");
    return 0;
}
