// Leaf: ?SetPositionToNavigateTo@CTCPhysicsBase@@UAEXABVC3DVector@@@Z
// Empty member hook. __fastcall this=ecx.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C2DVector; class C3DVector; class CPersistContext; class CPhysicsCollideResponse; class CPhysicsDebugInfo; class CRightHandedSet; class CTCParamsBase; class CTCPhysicsBase; class CThingPhysicalDebugInfo; class CThingPhysicsMeshInfo; enum ETCInterfaceType;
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
 public:  };
void CTCPhysicsBase::SetPositionToNavigateTo(const C3DVector & pos)
{}
