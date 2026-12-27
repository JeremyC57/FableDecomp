// Behaviour test for 0x0075AA80: CTCPhysicsRigidBody::CTCPhysicsRigidBody(CThing& thing) -- no physics mesh, no collisions, no vertices
// It links the row's own object. Expected from the code of Fable.exe: the base, the class table, no mesh info, and six empty vectors, of which three belong to the body.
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
// What the constructor has to leave: memory that it does not name keeps the 0xAB that it had.
static char g_want[sizeof g_object];
static void Prepare() { memset(g_object, 0xAB, sizeof g_object); memset(g_want, 0xAB, sizeof g_want); g_log[0] = 0; }
template<class T> static void Want(int offset, T value) { memcpy(g_want + offset, &value, sizeof value); }
static void Zero(int offset, int size) { memset(g_want + offset, 0, size); }
static void Compare() { for (int i = 0; i < (int)sizeof g_object; ++i) if (g_object[i] != g_want[i]) { ++g_fails; printf("offset %x is %02x, expected %02x\n", i, (unsigned char)g_object[i], (unsigned char)g_want[i]); } }
extern "C" void* __fastcall Function(void* object, void* edx, void* thing);
extern "C" void* __fastcall Base(void* object, void*, void* thing) { Log("base", object); CHECK(thing == g_thing); At<void*>(object, 4) = thing; return object; }
#pragma comment(linker, "/alternatename:??0CTCPhysicsBase@@QAE@AAVCThing@@@Z=@Base@12")
#pragma comment(linker, "/alternatename:@Function@12=??0CTCPhysicsRigidBody@@QAE@AAVCThing@@@Z")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CTCPhysicsRigidBody@@UAE@XZ=_Unused")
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
void operator delete(void*) { CHECK(false); }
int main()
{
    Prepare(); void* made = Function(g_object, 0, g_thing); CHECK(made == g_object); EXPECT("base+0 "); Want(0, (void*)Table0); Want(4, (void*)g_thing);
    Zero(0x40, 0x28); Zero(0xE4, 12); Zero(0x198, 12); Zero(0x24C, 12); Compare();
    printf(g_fails ? "0075aa80_TEST FAIL\n" : "0075aa80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
