// Links the row's object: the scalar deleting destructor of CGroundNavigatorExternalInterface. The destructor (bound here) runs, bit 0 of the flags frees the object.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=??_GCGroundNavigatorExternalInterface@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CGroundNavigatorExternalInterface@@UAE@XZ=@Gone@8")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCNavigatorExternalInterface@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?Clone@CGroundNavigatorExternalInterface@@UBEPAVCNavigatorExternalInterface@@XZ=_Never")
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
static char g_log[32]; static int g_logs = 0, g_deletes = 0; static const void *g_self, *g_deleted = 0;
static void Log(char c) { g_log[g_logs++] = c; g_log[g_logs] = 0; }
void operator delete(void* p) { ++g_deletes; g_deleted = p; Log('D'); }
extern "C" void __fastcall Gone(void* self, int) { CHECK(self == g_self); Log('X'); }
int main()
{
    unsigned int flags; static unsigned long self[64]; g_self = self;
    for (flags = 0; flags < 8; ++flags) {
        int i; for (i = 0; i < 64; ++i) self[i] = 0x5A5A5A5A; g_logs = g_deletes = 0; g_deleted = 0;
        CHECK(Row(self, 0, flags) == self); CHECK(std::strcmp(g_log, flags & 1 ? "XD" : "X") == 0); CHECK(g_deletes == (int)(flags & 1) && g_deleted == (flags & 1 ? self : 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_006ce710_TEST PASS\n");
    return 0;
}
