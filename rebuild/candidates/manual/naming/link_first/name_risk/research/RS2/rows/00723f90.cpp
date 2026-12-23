// CTCPhysicsStandard::~CTCPhysicsStandard() -- delete the owned physics mesh info, then (the implicit CTCPhysicsBase destructor) release PhysicsDef and run the CTCBase base destructor
// Leaf: ??1CTCPhysicsStandard@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00723F90, 57 bytes, thiscall, tail `jmp ~CTCBase`.
// Identity (proven): stores vtable 0x01265F84 first -- RTTI .?AVCTCPhysicsStandard@@ : CTCPhysicsBase : CTCBase
//   (rtti-vtables.tsv / rtti_bases.tsv; its own slot-0 `??_G` 0x00724DE0 expands this body). The two callers are the slot-0
//   `??_G`s of the derived CTCPhysicsControlled (vtable 0x0126616C, 0x00725EF0) and CTCPhysicsNavigator (0x01266314,
//   0x00727200), whose implicit destructors add nothing: siblings calling one distant dtor call the base's (chunk 660).
//   Ego_r.pdb (0x0073AF80) and FableWin.pdb (0x02524EB0) spell ??1CTCPhysicsStandard@@UAE@XZ. The catalog label
//   "~CEngineInternalPrimitiveMeshBase" is propagated.
// Callees: operator delete 0x00BFE9BC, the PhysicsDef pointee's slot-1 Delete through the vtable, CTCBase::~CTCBase 0x00686830.
// Shape: user destructor `if (PPhysicsMeshInfo) delete PPhysicsMeshInfo;` (CThingPhysicsMeshInfo is trivially destructible, so
//   the test/je is the source's own `if`, chunk 664; the pointer is loaded before the vtable store). CTCPhysicsBase's
//   destructor is implicit (no CTCPhysicsBase vtable store), so its PhysicsDef CDefPointer release (engine/CDefPointer.h,
//   Object copied to a local, `dec [obj+4]`, Delete at zero, zeroed) is expanded before the tail jump.
// Layout: Ego_r.pdb CTCPhysicsBase (0x40): CTCBase 0xC, Position +0xC, OldPosition +0x18, OldPositionLastFrameSet +0x24,
//   Velocity +0x28, Radius +0x34, PhysicsDef CDefPointer<const CPhysicsDef> +0x38, Moving/OldMoving bits +0x3C;
//   CTCPhysicsStandard (0x88): PPhysicsMeshInfo +0x40, OffsetVector3D +0x44, RHSet +0x50, OldRHSet +0x68, RHSetLastFrameSet
//   +0x80, flag bits +0x84. Local CTCBase / CTCPhysicsBase / CTCPhysicsStandard models: engine/CTCBase.h and
//   engine/CTCPhysicsStandard.h flatten the vptr into a data member (header debt).
void __cdecl operator delete(void* block);              // 0x00BFE9BC
#include "rebuild_abi.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
#include "engine/CBaseClassNonCopyable.h"

class CThing;
class CPhysicsDef;

#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
class C2DBoxI; class C2DVector; class C3DVector; class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CPhysicsCollideResponse; class CPhysicsDebugInfo; class CRightHandedSet; class CTCBase; class CTCParamsBase; class CTCPhysicsBase; class CThing; class CThingPhysicalDebugInfo; class CThingPhysicsMeshInfo; enum ETCInterfaceType;
namespace NTCMessages { class CMessageBase; }

class CRightHandedSet {
public:
    C3DVector Up;                                        // +0x00
    C3DVector Forward;                                   // +0x0C
};

class CThingPhysicsMeshInfo {                            // Ego_r 0x1C, trivially destructible
public:
    unsigned short BankIndex;                            // +0x00
    float RenderSizeX;                                   // +0x04
    C3DVector ToCentre;                                  // +0x08
    float BoundingRadius;                                // +0x14
    float BoundingCircleRadius;                          // +0x18
};

class CTCBase : public CBaseClassNonCopyable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void OnSerialise(CPersistContext &, bool);
public:
    virtual ~CTCBase();
    virtual void OnRemove();
    virtual void ConstructFromParams(const CTCParamsBase &);
    virtual void OnCreate();
    virtual void InitialActivate();
    virtual void OnInitialActivate();
    virtual void RenderUpdate(float);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void Copy(const CTCBase &);
    virtual void OnDie();
    virtual void OnKill();
    virtual void OnLevelUnload();
    virtual void OnSetInLimbo(bool);
    virtual bool Validate(CCharString &) const;
    virtual bool IsFreeForDeletion() const;
    virtual bool IsSerialiseCreatable() const;
    virtual bool IsSerialisableForHeroState() const;
    virtual ETCInterfaceType GetInterfaceType() const = 0;
    virtual CCharString GetClassTypeName() const = 0;
    virtual bool IsComponentSerialisable() const;
    virtual bool IsDriver() const;
    virtual bool IsCopyable() const;
    virtual void GlobalUpdate(bool);
    virtual void HandleMessage(const NTCMessages::CMessageBase &);

public:
    CThing* ParentThing;                                 // +0x04
    bool ToBeRemoved;                                    // +0x08
    bool IsInGlobalUpdateTCs;                            // +0x09
};

class CTCPhysicsBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
protected:
    virtual C2DVector GetOffsetVector() const;
    virtual C3DVector GetOffsetVector3D() const;
public:
    virtual void SetPosition(const C3DVector &);
    virtual void ResetPosition(const C3DVector &);
    virtual void ResetRHSet(const CRightHandedSet &);
    virtual void SetPositionToNavigateTo(const C3DVector &);
    virtual void SetForcedToMovePos(const C3DVector &, bool);
    virtual void ResetMovementState();
    virtual void EnablePhysics(bool);
    virtual bool IsPhysicsEnabled() const;
    virtual void EnableGravity(bool);
    virtual bool IsGravityEnabled() const;
    virtual void EnableNavigator(bool);
    virtual bool IsNavigationEnabled() const;
    virtual bool HasNavigationLayers() const;
    virtual void SetInteractionFlags(long);
    virtual void ReturnToDefaultInteractionFlags();
    virtual void OnDroppedFromUpdateList();
    virtual void OnAddedToUpdateList();
    virtual bool IsAlwaysFacingMovementDirection() const;
    virtual bool IsAffectedByGravity() const;
    virtual bool IsAffectedByAir() const;
    virtual bool IsAffectedByWind() const;
    virtual bool IsAngledWithGround() const;
    virtual bool IsImmoveable() const;
    virtual bool IsOnAnySurface() const;
    virtual bool IsOnAnyStationarySurface() const;
    virtual bool IsOnMeshSurface() const;
    virtual bool IsOnGroundSurface() const;
    virtual bool CanCollideWithThings() const;
    virtual bool CanCollideWithThingsOneWay() const;
    virtual bool CanCollideWithLandscape() const;
    virtual bool CanInteractWithThings() const;
    virtual bool IsExcludingCreatures() const;
    virtual bool IsPhysicsMeshImpassable() const;
    virtual float GetFacingAngleXY() const;
    virtual float GetFacingAngleYZ() const;
    virtual float GetFacingAngleXZ() const;
    virtual void SetFacingAngleXY(float);
    virtual void SetFacingAngleYZ(float);
    virtual void SetFacingAngleXZ(float);
    virtual C3DVector GetFacingVector() const;
    virtual C3DVector GetFacingVector(float) const;
    virtual const CRightHandedSet &GetRHSet() const;
    virtual CRightHandedSet GetRHSet(float) const;
    virtual const CRightHandedSet &GetLastRHSet() const;
    virtual void SetFacingAnglesFromRHSet(const CRightHandedSet &);
    virtual void SetRHSet(const CRightHandedSet &);
    virtual C3DVector GetImpulse() const;
    virtual void SetRHSetAsFlushOnNormal(const C3DVector &);
    virtual void SetRHSetAsFlushOnGround();
    virtual float GetRenderZOffset(float) const;
    virtual void ResetInterpolation();
    virtual void ApplyControlledImpulse(const C3DVector &);
    virtual void ApplyControlledAcceleration(const C3DVector &, float);
    virtual bool IsPushableByHero() const;
    virtual void SetAsPushableByHero(bool);
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void SetPhysicsMeshBankIndex(long);
    virtual void SetScaleFromOwner();
    virtual void ConstructFromParams(const CTCParamsBase &);
    virtual void OnCreate();
    virtual void InitialActivate();
    virtual void Move();
    virtual bool DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo &) const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
    virtual bool IsSerialisableForHeroState() const;
    virtual bool IsCopyable() const;
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const;
    virtual bool HasCollidedWithThingFromTo(const CTCPhysicsBase &, const C3DVector &, const C3DVector &, CPhysicsCollideResponse &) const;
    virtual bool HasCollidedWithThingAt(const CTCPhysicsBase &, const C3DVector &, CPhysicsCollideResponse &) const;
    virtual bool HasCollidedWithLandscapeAt(const C3DVector &, CPhysicsCollideResponse &) const;
    virtual const CThingPhysicsMeshInfo *GetPhysicsMeshInfo() const;
protected:
    virtual void UpdateInterpolation();
    virtual void UpdateOldRHSet();
    virtual void UpdateOldPos();

public:
    C3DVector Position;                                  // +0x0C
    C3DVector OldPosition;                               // +0x18
    long OldPositionLastFrameSet;                        // +0x24
    C3DVector Velocity;                                  // +0x28
    float Radius;                                        // +0x34
    CDefPointer<const CPhysicsDef> PhysicsDef;           // +0x38
    bool Moving : 1;                                     // +0x3C
    bool OldMoving : 1;
};

class CTCPhysicsStandard : public CTCPhysicsBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void UpdateOnSurface(std::vector<CThing *,std::allocator<CThing *> > &, C3DVector &);
    virtual C2DVector GetOffsetVector() const;
    virtual C3DVector GetOffsetVector3D() const;
    virtual C2DBoxI GetPossibleCollidedWithArea() const;
public:
    virtual ~CTCPhysicsStandard();
    virtual void SetPhysicsMeshBankIndex(long);
    virtual void SetScaleFromOwner();
    virtual void ConstructFromParams(const CTCParamsBase &);
    virtual void OnCreate();
    virtual void Move();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void EnablePhysics(bool);
    virtual bool IsPhysicsEnabled() const;
    virtual void EnableGravity(bool);
    virtual bool IsGravityEnabled() const;
    virtual void SetInteractionFlags(long);
    virtual void ReturnToDefaultInteractionFlags();
    virtual bool HasNavigationLayers() const;
    virtual float GetFacingAngleXY() const;
    virtual float GetFacingAngleYZ() const;
    virtual float GetFacingAngleXZ() const;
    virtual void SetFacingAngleXY(float);
    virtual void SetFacingAngleYZ(float);
    virtual void SetFacingAngleXZ(float);
    virtual C3DVector GetFacingVector(float) const;
    virtual C3DVector GetFacingVector() const;
    virtual void SetFacingAnglesFromRHSet(const CRightHandedSet &);
    virtual void SetRHSet(const CRightHandedSet &);
    virtual CRightHandedSet GetRHSet(float) const;
    virtual const CRightHandedSet &GetRHSet() const;
    virtual const CRightHandedSet &GetLastRHSet() const;
    virtual void ResetRHSet(const CRightHandedSet &);
    virtual void ResetInterpolation();
    virtual void SetRHSetAsFlushOnNormal(const C3DVector &);
    virtual void SetRHSetAsFlushOnGround();
    virtual bool IsAlwaysFacingMovementDirection() const;
    virtual bool IsAffectedByGravity() const;
    virtual bool IsAffectedByAir() const;
    virtual bool IsAffectedByWind() const;
    virtual bool IsAngledWithGround() const;
    virtual bool IsImmoveable() const;
    virtual bool IsOnAnySurface() const;
    virtual bool IsOnAnyStationarySurface() const;
    virtual bool IsOnMeshSurface() const;
    virtual bool IsOnGroundSurface() const;
    virtual bool CanCollideWithThings() const;
    virtual bool CanCollideWithThingsOneWay() const;
    virtual bool CanCollideWithLandscape() const;
    virtual bool CanInteractWithThings() const;
    virtual bool IsExcludingCreatures() const;
    virtual bool IsPhysicsMeshImpassable() const;
    virtual bool IsPushableByHero() const;
    virtual void SetAsPushableByHero(bool);
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const;
    virtual const CThingPhysicsMeshInfo *GetPhysicsMeshInfo() const;
protected:
    virtual void UpdateInterpolation();
    virtual void UpdateOldRHSet();
       // vtable 0x01265F84, 0x88 bytes
public:
    CThingPhysicsMeshInfo* PPhysicsMeshInfo;             // +0x40
    C3DVector OffsetVector3D;                            // +0x44
    CRightHandedSet RHSet;                               // +0x50
    CRightHandedSet OldRHSet;                            // +0x68
    long RHSetLastFrameSet;                              // +0x80
    bool AlwaysFacingMovementDirection : 1;                     // +0x84
    bool AngledWithGround : 1;
    bool FeelsGravity : 1;
    bool FeelsAirResistance : 1;
    bool OnGround : 1;
    bool OnMesh : 1;
    bool InteractsWithThings : 1;
    bool CollidesWithThings : 1;
    bool CollidesWithThingsOneWay : 1;                     // +0x85
    bool CollidesWithLandscape : 1;
    bool PhysicsEnabled : 1;
    bool Immoveable : 1;
    bool NavigationLayers : 1;
    bool PushableByHero : 1;
    bool ExcludingCreatures : 1;
    bool Impassable : 1;
};

CTCPhysicsStandard::~CTCPhysicsStandard()
{
    if (PPhysicsMeshInfo)
        delete PPhysicsMeshInfo;
}