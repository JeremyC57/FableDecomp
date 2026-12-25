// Behaviour test for 0x00725EF0 CTCPhysicsControlled::`scalar deleting destructor': runs the row's own function: ~CTCPhysicsStandard, then operator delete when bit 0 of the flags is set.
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
#define FABLE_RETAIL_CTHINGPHYSICSMESHINFO
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLAGS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_OVERRIDES
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_SETPHYSICSMESHBANKINDEX
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_VSLOTS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLUSHNORMAL_PASS26
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLUSHONGROUND
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_UPDATEINTERPOLATION
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE_OVERRIDE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_WHOLE_TABLE
#define FABLE_RETAIL_CTCPHYSICSCONTROLLED
#define FABLE_RETAIL_CTCPHYSICSCONTROLLED_VTABLE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCPhysicsControlled.h"
#include "engine/CThingPhysicsMeshInfo.h"
#include "engine/C2DBoxI.h"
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
void CTCPhysicsStandard::SetRHSetAsFlushOnNormal(const C3DVector& a0) STUB
void CTCPhysicsStandard::ResetInterpolation() STUB
void CTCPhysicsStandard::UpdateInterpolation() STUB
void CTCPhysicsStandard::UpdateOnSurface(std::vector<CThing*>& a0, C3DVector& a1) STUB
C2DBoxI CTCPhysicsStandard::GetPossibleCollidedWithArea() const { Unexpected(__LINE__); return GetPossibleCollidedWithArea(); }
void CTCPhysicsStandard::Move() STUB
C2DVector CTCPhysicsStandard::GetOffsetVector() const { Unexpected(__LINE__); return GetOffsetVector(); }
bool CTCPhysicsStandard::IsPhysicsEnabled() const STUBR(0)
void CTCPhysicsStandard::EnableGravity(bool a0) STUB
bool CTCPhysicsStandard::IsGravityEnabled() const STUBR(0)
bool CTCPhysicsStandard::HasNavigationLayers() const STUBR(0)
bool CTCPhysicsStandard::IsAlwaysFacingMovementDirection() const STUBR(0)
bool CTCPhysicsStandard::IsAffectedByGravity() const STUBR(0)
bool CTCPhysicsStandard::IsAffectedByAir() const STUBR(0)
bool CTCPhysicsStandard::IsAngledWithGround() const STUBR(0)
bool CTCPhysicsStandard::IsImmoveable() const STUBR(0)
bool CTCPhysicsStandard::IsOnAnySurface() const STUBR(0)
bool CTCPhysicsStandard::IsOnMeshSurface() const STUBR(0)
bool CTCPhysicsStandard::IsOnGroundSurface() const STUBR(0)
bool CTCPhysicsStandard::CanCollideWithThings() const STUBR(0)
bool CTCPhysicsStandard::CanCollideWithThingsOneWay() const STUBR(0)
bool CTCPhysicsStandard::CanCollideWithLandscape() const STUBR(0)
bool CTCPhysicsStandard::CanInteractWithThings() const STUBR(0)
bool CTCPhysicsStandard::IsExcludingCreatures() const STUBR(0)
bool CTCPhysicsStandard::IsPhysicsMeshImpassable() const STUBR(0)
C3DVector CTCPhysicsStandard::GetFacingVector() const { Unexpected(__LINE__); return GetFacingVector(); }
const CRightHandedSet& CTCPhysicsStandard::GetRHSet() const { Unexpected(__LINE__); return *(const CRightHandedSet*)0; }
const CRightHandedSet& CTCPhysicsStandard::GetLastRHSet() const { Unexpected(__LINE__); return *(const CRightHandedSet*)0; }
bool CTCPhysicsStandard::IsPushableByHero() const STUBR(0)
void CTCPhysicsStandard::SetAsPushableByHero(bool a0) STUB
void CTCPhysicsStandard::SetPhysicsMeshBankIndex(long a0) STUB
void CTCPhysicsStandard::SetScaleFromOwner() STUB
const CThingPhysicsMeshInfo* CTCPhysicsStandard::GetPhysicsMeshInfo() const STUBR(0)
bool CTCPhysicsStandard::IsAffectedByWind() const STUBR(0)
void CTCPhysicsStandard::SetRHSetAsFlushOnGround() STUB
void CTCPhysicsStandard::OnSerialise(CPersistContext& a0, bool a1) STUB
void CTCPhysicsStandard::ConstructFromParams(const CTCParamsBase& a0) STUB
void CTCPhysicsStandard::OnCreate() STUB
CCharString CTCPhysicsStandard::GetClassTypeName() const { Unexpected(__LINE__); return GetClassTypeName(); }
void CTCPhysicsStandard::ResetRHSet(const CRightHandedSet& a0) STUB
void CTCPhysicsStandard::EnablePhysics(bool a0) STUB
void CTCPhysicsStandard::SetInteractionFlags(long a0) STUB
void CTCPhysicsStandard::ReturnToDefaultInteractionFlags() STUB
bool CTCPhysicsStandard::IsOnAnyStationarySurface() const STUBR(0)
float CTCPhysicsStandard::GetFacingAngleXY() const STUBR(0)
float CTCPhysicsStandard::GetFacingAngleYZ() const STUBR(0)
float CTCPhysicsStandard::GetFacingAngleXZ() const STUBR(0)
void CTCPhysicsStandard::SetFacingAngleXY(float a0) STUB
void CTCPhysicsStandard::SetFacingAngleYZ(float a0) STUB
void CTCPhysicsStandard::SetFacingAngleXZ(float a0) STUB
C3DVector CTCPhysicsStandard::GetFacingVector(float a0) const { Unexpected(__LINE__); return GetFacingVector(a0); }
CRightHandedSet CTCPhysicsStandard::GetRHSet(float a0) const { Unexpected(__LINE__); return GetRHSet(a0); }
void CTCPhysicsStandard::SetFacingAnglesFromRHSet(const CRightHandedSet& a0) STUB
void CTCPhysicsStandard::SetRHSet(const CRightHandedSet& a0) STUB
void CTCPhysicsStandard::FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo& a0) const STUB
C3DVector CTCPhysicsStandard::GetOffsetVector3D() const { Unexpected(__LINE__); return GetOffsetVector3D(); }
void CTCPhysicsStandard::UpdateOldRHSet() STUB
void CTCPhysicsControlled::OnCreate() STUB
CCharString CTCPhysicsControlled::GetClassTypeName() const { Unexpected(__LINE__); return GetClassTypeName(); }
void CTCPhysicsControlled::SetForcedToMovePos(const C3DVector& a0, bool a1) STUB
void CTCPhysicsControlled::ResetMovementState() STUB
C3DVector CTCPhysicsControlled::GetImpulse() const { Unexpected(__LINE__); return GetImpulse(); }
float CTCPhysicsControlled::GetRenderZOffset(float a0) const STUBR(0)
void CTCPhysicsControlled::ApplyControlledImpulse(const C3DVector& a0) STUB
void CTCPhysicsControlled::ApplyControlledAcceleration(const C3DVector& a0, float a1) STUB
void CTCPhysicsControlled::FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo& a0) const STUB
C2DBoxI CTCPhysicsControlled::GetPossibleCollidedWithArea() const { Unexpected(__LINE__); return GetPossibleCollidedWithArea(); }
void CTCPhysicsControlled::Move() STUB
void CTCPhysicsControlled::UpdateOnSurface(std::vector<CThing*>& a0, C3DVector& a1) STUB
// The deleting destructor cannot be named in C++: it is called through slot 0 of the class table that the row's object holds.
typedef void* (__fastcall* DeletingDestructor)(void* self, int, unsigned int flags);
static void* RunSlot0(void* object, unsigned int flags) { return (*(DeletingDestructor**)object)[0](object, 0, flags); }
static int g_freed = 0; static void* g_lastFreed = 0;
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
static CThing g_thing; static unsigned char g_memory[0xc0];
static long& At(int offset) { return *(long*)(g_memory + offset); }
static int g_standards = 0, g_standardDtors = 0; static CThing* g_standardThing = 0; static void* g_lastStandardDtor = 0;
CTCPhysicsBase::CTCPhysicsBase(CThing& thing) : CTCBase(thing) { }
CTCPhysicsStandard::CTCPhysicsStandard(CThing& thing) : CTCPhysicsBase(thing) { ++g_standards; g_standardThing = &thing; }
CTCPhysicsStandard::~CTCPhysicsStandard() { ++g_standardDtors; g_lastStandardDtor = this; }
int main()
{
    void* object = new (g_memory) CTCPhysicsControlled(g_thing);
    CHECK(RunSlot0(object, 0) == object && g_standardDtors == 1 && g_lastStandardDtor == object && g_freed == 0);
    object = new (g_memory) CTCPhysicsControlled(g_thing);
    CHECK(RunSlot0(object, 1) == object && g_standardDtors == 2 && g_lastStandardDtor == object && g_freed == 1);
    object = new (g_memory) CTCPhysicsControlled(g_thing);
    CHECK(RunSlot0(object, 2) == object && g_standardDtors == 3 && g_lastStandardDtor == object && g_freed == 1);
    CHECK(g_lastFreed == g_memory);
    std::printf(g_failed ? "00725ef0_TEST FAIL\n" : "CLandscapeBackgroundPatch_00725ef0_TEST PASS\n");
    return g_failed;
}
