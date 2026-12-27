// Behaviour test for 0x0075A480: CTCPhysicsRigidBody::~CTCPhysicsRigidBody() -- deletes the physics mesh info
// It links the row's own object. Expected from the code of Fable.exe: the mesh info is deleted, the six vectors are freed from the last to the first, the definition of the base part is let go, and the destructor of CTCBase comes last.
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
#pragma comment(linker, "/alternatename:_Table0=??_7CTCPhysicsRigidBody@@6B@")
extern "C" void __fastcall Function(void* object);
// A counted definition: the class table, then the count; slot 1 runs when the last one lets go.
struct Def { void** Table; long Count; };
static void __fastcall Wrong(void*) { CHECK(false); }
static void __fastcall Delete(Def* def) { sprintf(g_log + strlen(g_log), "def:%ld ", def->Count); }
static void* g_defTable[] = { (void*)Wrong, (void*)Delete, (void*)Wrong };
// The C library's free, replaced for this program: it notes the block and leaves the memory alone.
extern "C" void __cdecl free(void* block) { if (block && (unsigned)(size_t)block < 0x10000) sprintf(g_log + strlen(g_log), "free:%x ", (unsigned)(size_t)block); }      // only the blocks of this test
void operator delete(void* block) { if (block) sprintf(g_log + strlen(g_log), "delete:%x ", (unsigned)(size_t)block); }
extern "C" void __fastcall BaseGone(void* object) { Log("base", object); CHECK(At<void**>(object, 0) == Table0); }
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@BaseGone@4")
#pragma comment(linker, "/alternatename:@Function@4=??1CTCPhysicsRigidBody@@UAE@XZ")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?ApplyControlledAcceleration@CTCPhysicsBase@@UAEXABVC3DVector@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?ApplyControlledImpulse@CTCPhysicsBase@@UAEXABVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?CanCollideWithLandscape@CTCPhysicsRigidBody@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?CanCollideWithThings@CTCPhysicsRigidBody@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?CanCollideWithThingsOneWay@CTCPhysicsRigidBody@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?CanInteractWithThings@CTCPhysicsRigidBody@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCPhysicsRigidBody@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawGetPhysicsDebugInfo@CTCPhysicsBase@@UBE_NAAVCThingPhysicalDebugInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?EnableGravity@CTCPhysicsBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?EnableNavigator@CTCPhysicsBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?EnablePhysics@CTCPhysicsBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?FillPhysicsDebugInfoForSelf@CTCPhysicsBase@@UBEXAAVCPhysicsDebugInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCPhysicsBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCPhysicsRigidBody@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFacingAngleXY@CTCPhysicsRigidBody@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFacingAngleXZ@CTCPhysicsRigidBody@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFacingAngleYZ@CTCPhysicsRigidBody@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFacingVector@CTCPhysicsBase@@UBE?AVC3DVector@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetFacingVector@CTCPhysicsRigidBody@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetImpulse@CTCPhysicsBase@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCPhysicsBase@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetLastRHSet@CTCPhysicsRigidBody@@UBEABVCRightHandedSet@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetOffsetVector3D@CTCPhysicsBase@@MBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetOffsetVector@CTCPhysicsRigidBody@@UBE?AVC2DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPhysicsMeshInfo@CTCPhysicsRigidBody@@UBEPBVCThingPhysicsMeshInfo@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPossibleCollidedWithArea@CTCPhysicsRigidBody@@MBE?AVC2DBoxI@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetRHSet@CTCPhysicsRigidBody@@UBE?AVCRightHandedSet@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetRHSet@CTCPhysicsRigidBody@@UBEABVCRightHandedSet@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetRenderZOffset@CTCPhysicsBase@@UBEMM@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasCollidedWithLandscapeAt@CTCPhysicsBase@@UBE_NABVC3DVector@@AAVCPhysicsCollideResponse@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasCollidedWithThingAt@CTCPhysicsBase@@UBE_NABV1@ABVC3DVector@@AAVCPhysicsCollideResponse@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasCollidedWithThingFromTo@CTCPhysicsBase@@UBE_NABV1@ABVC3DVector@@1AAVCPhysicsCollideResponse@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?HasNavigationLayers@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCPhysicsBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAffectedByAir@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAffectedByGravity@CTCPhysicsRigidBody@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAffectedByWind@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAlwaysFacingMovementDirection@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAngledWithGround@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsExcludingCreatures@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsGravityEnabled@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsImmoveable@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsNavigationEnabled@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOnAnyStationarySurface@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOnAnySurface@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOnGroundSurface@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOnMeshSurface@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPhysicsEnabled@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPhysicsMeshImpassable@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPushableByHero@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCPhysicsBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Move@CTCPhysicsRigidBody@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAddedToUpdateList@CTCPhysicsBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCPhysicsRigidBody@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDroppedFromUpdateList@CTCPhysicsBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCPhysicsRigidBody@@UAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?ResetInterpolation@CTCPhysicsBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetMovementState@CTCPhysicsBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetPosition@CTCPhysicsBase@@UAEXABVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ResetRHSet@CTCPhysicsBase@@UAEXABVCRightHandedSet@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ReturnToDefaultInteractionFlags@CTCPhysicsBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetAsPushableByHero@CTCPhysicsBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetFacingAngleXY@CTCPhysicsRigidBody@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetFacingAngleXZ@CTCPhysicsRigidBody@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetFacingAngleYZ@CTCPhysicsRigidBody@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetFacingAnglesFromRHSet@CTCPhysicsRigidBody@@UAEXABVCRightHandedSet@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetForcedToMovePos@CTCPhysicsBase@@UAEXABVC3DVector@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetInteractionFlags@CTCPhysicsBase@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPhysicsMeshBankIndex@CTCPhysicsRigidBody@@MAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CTCPhysicsBase@@UAEXABVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPositionToNavigateTo@CTCPhysicsBase@@UAEXABVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetRHSet@CTCPhysicsRigidBody@@UAEXABVCRightHandedSet@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetRHSetAsFlushOnGround@CTCPhysicsBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetRHSetAsFlushOnNormal@CTCPhysicsBase@@UAEXABVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetScaleFromOwner@CTCPhysicsBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateInterpolation@CTCPhysicsRigidBody@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateOldPos@CTCPhysicsBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateOldRHSet@CTCPhysicsBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
int main()
{
    static const int vectors[6] = { 0x24C, 0x198, 0xE4, 0x58, 0x4C, 0x40 };
    for (int k = 0; k < 512; ++k) {
        memset(g_object, 0, sizeof g_object); char want[256]; want[0] = 0;
        if (k & 1) { At<int>(g_object, 0x64) = 0x5000; strcat(want, "delete:5000 "); }
        for (int v = 0; v < 6; ++v) if (k >> v & 2) { At<int>(g_object, vectors[v]) = 0x6000 + v; sprintf(want + strlen(want), "free:%x ", 0x6000 + v); }
        static Def def; def.Table = g_defTable; int count = k >> 7 & 3; def.Count = count; At<Def*>(g_object, 0x38) = count ? &def : 0; if (count == 1) strcat(want, "def:0 ");
        Function(g_object); strcat(want, "base+0 "); EXPECT(want); CHECK(!count || def.Count == count - 1);
    }
    printf(g_fails ? "0075a480_TEST FAIL\n" : "0075a480_TEST PASS\n");
    return g_fails ? 1 : 0;
}
