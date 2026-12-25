// Behaviour test for 0x006B14D0 CTCPhysicsBase::`scalar deleting destructor': runs the row's own function: ~CTCPhysicsBase 0x006B14F0, then operator delete when bit 0 of the flags is set.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/C2DVector.h"
class CThing { public: unsigned char body[0x98]; };
class CPersistContext; class CTCParamsBase; class CEnginePrimitivePrepareInfo;
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
// The class table in the row's object refers to every virtual function of the class (separate rows in retail): stubs for the link
void CTCBase::OnSerialise(CPersistContext&, bool) STUB
void CTCBase::OnRemove() STUB
void CTCBase::ConstructFromParams(const CTCParamsBase&) STUB
void CTCBase::OnCreate() STUB
void CTCBase::InitialActivate() STUB
void CTCBase::OnInitialActivate() STUB
void CTCBase::RenderUpdate(float) STUB
bool CTCBase::HasFrameUpdate() const STUBR(false)
void CTCBase::FrameUpdate() STUB
void CTCBase::BulletTimeFrameUpdate() STUB
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) STUB
void CTCBase::Copy(const CTCBase&) STUB
void CTCBase::OnDie() STUB
void CTCBase::OnKill() STUB
void CTCBase::OnLevelUnload() STUB
void CTCBase::OnSetInLimbo(bool) STUB
bool CTCBase::Validate(CCharString&) const STUBR(false)
bool CTCBase::IsFreeForDeletion() const STUBR(false)
bool CTCBase::IsSerialiseCreatable() const STUBR(false)
bool CTCBase::IsSerialisableForHeroState() const STUBR(false)
bool CTCBase::IsComponentSerialisable() const STUBR(false)
bool CTCBase::IsDriver() const STUBR(false)
bool CTCBase::IsCopyable() const STUBR(false)
void CTCBase::GlobalUpdate(bool) STUB
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) STUB
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
static int g_bases = 0, g_baseDtors = 0; static void* g_lastBaseDtor = 0; static CThing* g_baseThing = 0;
CTCBase::CTCBase(CThing& thing) { ++g_bases; g_baseThing = &thing; ParentThing = &thing; ToBeRemoved = false; IsInGlobalUpdateTCs = false; }
CTCBase::~CTCBase() { ++g_baseDtors; g_lastBaseDtor = this; }
ETCInterfaceType CTCPhysicsBase::GetInterfaceType() const STUBR((ETCInterfaceType)0)
C2DVector CTCPhysicsBase::GetOffsetVector() const { Unexpected(__LINE__); return GetOffsetVector(); }
C3DVector CTCPhysicsBase::GetOffsetVector3D() const { Unexpected(__LINE__); return GetOffsetVector3D(); }
void CTCPhysicsBase::SetPosition(const C3DVector& a0) STUB
void CTCPhysicsBase::ResetPosition(const C3DVector& a0) STUB
void CTCPhysicsBase::ResetRHSet(const CRightHandedSet& a0) STUB
void CTCPhysicsBase::SetPositionToNavigateTo(const C3DVector& a0) STUB
void CTCPhysicsBase::SetForcedToMovePos(const C3DVector& a0, bool a1) STUB
void CTCPhysicsBase::ResetMovementState() STUB
void CTCPhysicsBase::EnablePhysics(bool a0) STUB
bool CTCPhysicsBase::IsPhysicsEnabled() const STUBR(0)
void CTCPhysicsBase::EnableGravity(bool a0) STUB
bool CTCPhysicsBase::IsGravityEnabled() const STUBR(0)
void CTCPhysicsBase::EnableNavigator(bool a0) STUB
bool CTCPhysicsBase::IsNavigationEnabled() const STUBR(0)
bool CTCPhysicsBase::HasNavigationLayers() const STUBR(0)
void CTCPhysicsBase::SetInteractionFlags(long a0) STUB
void CTCPhysicsBase::ReturnToDefaultInteractionFlags() STUB
void CTCPhysicsBase::OnDroppedFromUpdateList() STUB
void CTCPhysicsBase::OnAddedToUpdateList() STUB
bool CTCPhysicsBase::IsAlwaysFacingMovementDirection() const STUBR(0)
bool CTCPhysicsBase::IsAffectedByGravity() const STUBR(0)
bool CTCPhysicsBase::IsAffectedByAir() const STUBR(0)
bool CTCPhysicsBase::IsAffectedByWind() const STUBR(0)
bool CTCPhysicsBase::IsAngledWithGround() const STUBR(0)
bool CTCPhysicsBase::IsImmoveable() const STUBR(0)
bool CTCPhysicsBase::IsOnAnySurface() const STUBR(0)
bool CTCPhysicsBase::IsOnAnyStationarySurface() const STUBR(0)
bool CTCPhysicsBase::IsOnMeshSurface() const STUBR(0)
bool CTCPhysicsBase::IsOnGroundSurface() const STUBR(0)
bool CTCPhysicsBase::CanCollideWithThings() const STUBR(0)
bool CTCPhysicsBase::CanCollideWithThingsOneWay() const STUBR(0)
bool CTCPhysicsBase::CanCollideWithLandscape() const STUBR(0)
bool CTCPhysicsBase::CanInteractWithThings() const STUBR(0)
bool CTCPhysicsBase::IsExcludingCreatures() const STUBR(0)
bool CTCPhysicsBase::IsPhysicsMeshImpassable() const STUBR(0)
float CTCPhysicsBase::GetFacingAngleXY() const STUBR(0)
float CTCPhysicsBase::GetFacingAngleYZ() const STUBR(0)
float CTCPhysicsBase::GetFacingAngleXZ() const STUBR(0)
void CTCPhysicsBase::SetFacingAngleXY(float a0) STUB
void CTCPhysicsBase::SetFacingAngleYZ(float a0) STUB
void CTCPhysicsBase::SetFacingAngleXZ(float a0) STUB
C3DVector CTCPhysicsBase::GetFacingVector() const { Unexpected(__LINE__); return GetFacingVector(); }
C3DVector CTCPhysicsBase::GetFacingVector(float a0) const { Unexpected(__LINE__); return GetFacingVector(a0); }
const CRightHandedSet & CTCPhysicsBase::GetRHSet() const { Unexpected(__LINE__); return *(const CRightHandedSet*)0; }
CRightHandedSet CTCPhysicsBase::GetRHSet(float a0) const { Unexpected(__LINE__); return GetRHSet(a0); }
const CRightHandedSet & CTCPhysicsBase::GetLastRHSet() const { Unexpected(__LINE__); return *(const CRightHandedSet*)0; }
void CTCPhysicsBase::SetFacingAnglesFromRHSet(const CRightHandedSet& a0) STUB
void CTCPhysicsBase::SetRHSet(const CRightHandedSet& a0) STUB
C3DVector CTCPhysicsBase::GetImpulse() const { Unexpected(__LINE__); return GetImpulse(); }
void CTCPhysicsBase::SetRHSetAsFlushOnNormal(const C3DVector& a0) STUB
void CTCPhysicsBase::SetRHSetAsFlushOnGround() STUB
float CTCPhysicsBase::GetRenderZOffset(float a0) const STUBR(0)
void CTCPhysicsBase::ResetInterpolation() STUB
void CTCPhysicsBase::ApplyControlledImpulse(const C3DVector& a0) STUB
void CTCPhysicsBase::ApplyControlledAcceleration(const C3DVector& a0, float a1) STUB
bool CTCPhysicsBase::IsPushableByHero() const STUBR(0)
void CTCPhysicsBase::SetAsPushableByHero(bool a0) STUB
void CTCPhysicsBase::FrameUpdate() STUB
bool CTCPhysicsBase::HasFrameUpdate() const STUBR(0)
void CTCPhysicsBase::SetPhysicsMeshBankIndex(long a0) STUB
void CTCPhysicsBase::SetScaleFromOwner() STUB
void CTCPhysicsBase::ConstructFromParams(const CTCParamsBase& a0) STUB
void CTCPhysicsBase::OnCreate() STUB
void CTCPhysicsBase::InitialActivate() STUB
void CTCPhysicsBase::Move() STUB
bool CTCPhysicsBase::DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo& a0) const STUBR(0)
void CTCPhysicsBase::OnSerialise(CPersistContext& a0, bool a1) STUB
bool CTCPhysicsBase::IsComponentSerialisable() const STUBR(0)
bool CTCPhysicsBase::IsSerialisableForHeroState() const STUBR(0)
bool CTCPhysicsBase::IsCopyable() const STUBR(0)
void CTCPhysicsBase::FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo& a0) const STUB
bool CTCPhysicsBase::HasCollidedWithThingFromTo(const CTCPhysicsBase& a0, const C3DVector& a1, const C3DVector& a2, CPhysicsCollideResponse& a3) const STUBR(0)
bool CTCPhysicsBase::HasCollidedWithThingAt(const CTCPhysicsBase& a0, const C3DVector& a1, CPhysicsCollideResponse& a2) const STUBR(0)
bool CTCPhysicsBase::HasCollidedWithLandscapeAt(const C3DVector& a0, CPhysicsCollideResponse& a1) const STUBR(0)
const CThingPhysicsMeshInfo * CTCPhysicsBase::GetPhysicsMeshInfo() const STUBR(0)
void CTCPhysicsBase::UpdateInterpolation() STUB
void CTCPhysicsBase::UpdateOldRHSet() STUB
void CTCPhysicsBase::UpdateOldPos() STUB
// The deleting destructor cannot be named in C++: it is called through slot 0 of the class table that the row's object holds.
typedef void* (__fastcall* DeletingDestructor)(void* self, int, unsigned int flags);
static void* RunSlot0(void* object, unsigned int flags) { return (*(DeletingDestructor**)object)[0](object, 0, flags); }
static int g_freed = 0; static void* g_lastFreed = 0;
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
// A definition as the counted pointer sees it: class table (slot 1 = Delete), reference count
static int g_deleted = 0; static void* g_deletedDef = 0;
static void __fastcall DeleteDef(void* self) { ++g_deleted; g_deletedDef = self; }
static void* g_defTable[2] = { 0, (void*)DeleteDef };
struct SDef { void** table; long count; };
static CThing g_thing; static unsigned char g_memory[0x90];
static long& At(int offset) { return *(long*)(g_memory + offset); }
static float F(int offset) { return *(float*)(g_memory + offset); }
// While an object of a class derived from CTCPhysicsBase and from Spy is made, Spy's constructor runs behind the base's constructor and before the derived class table is
// stored: there the object holds the base's own table, the one with the row's function.
static void* g_baseTable = 0;
struct Spy { Spy() { g_baseTable = *(void**)g_memory; } };
struct Derived : CTCPhysicsBase, Spy { Derived(CThing& thing) : CTCPhysicsBase(thing) { } virtual CCharString GetClassTypeName() const { Unexpected(__LINE__); return GetClassTypeName(); } };
static void* MakeBase() { new (g_memory) Derived(g_thing); CHECK(g_baseTable != 0 && g_baseTable != *(void**)g_memory); *(void**)g_memory = g_baseTable; return g_memory; }
int main()
{
    SDef def = { g_defTable, 2 }; void* object = MakeBase(); At(0x38) = (long)&def;
    CHECK(RunSlot0(object, 0) == object && g_freed == 0);
    CHECK(def.count == 1 && g_deleted == 0 && At(0x38) == 0 && g_baseDtors == 1 && g_lastBaseDtor == object);
    object = MakeBase(); At(0x38) = (long)&def;
    CHECK(RunSlot0(object, 1) == object && g_freed == 1 && g_lastFreed == object);
    CHECK(def.count == 0 && g_deleted == 1 && g_deletedDef == &def && At(0x38) == 0 && g_baseDtors == 2);
    object = MakeBase();                                              // no definition: only ~CTCBase
    CHECK(RunSlot0(object, 2) == object && g_freed == 1);
    CHECK(g_deleted == 1 && g_baseDtors == 3);
    std::printf(g_failed ? "006b14d0_TEST FAIL\n" : "CLandscapeBackgroundPatch_006b14d0_TEST PASS\n");
    return g_failed;
}
