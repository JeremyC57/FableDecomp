// Leaf: ??0CTCPhysicsBase@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCPhysicsBase@@QAE@AAVCThing@@@Z).
// CTCPhysicsBase::CTCPhysicsBase(CThing&) -- base ctor, then zero position/old position/velocity, Radius = -1, null def pointer, clear the two moving bits
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
#include "engine/C3DVector.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"                          // CDefPointer<T> (forced-inline release)
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
class CPhysicsDef;
class C2DVector; class CPersistContext; class CPhysicsCollideResponse; class CPhysicsDebugInfo; class CRightHandedSet; class CTCParamsBase; class CThingPhysicalDebugInfo;
class CThingPhysicsMeshInfo;
// The virtual functions in the order of engine/CTCPhysicsBase.h (both PDBs). The class stays local: the header declares the destructor, which both PDBs flag
// as compiler-generated, and a switch for this one row would touch the 1,168 rows that read the header.
class CTCPhysicsBase : public CTCBase {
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
    virtual void SetForcedToMovePos(const C3DVector &,bool);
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
    virtual const CRightHandedSet & GetRHSet() const;
    virtual CRightHandedSet GetRHSet(float) const;
    virtual const CRightHandedSet & GetLastRHSet() const;
    virtual void SetFacingAnglesFromRHSet(const CRightHandedSet &);
    virtual void SetRHSet(const CRightHandedSet &);
    virtual C3DVector GetImpulse() const;
    virtual void SetRHSetAsFlushOnNormal(const C3DVector &);
    virtual void SetRHSetAsFlushOnGround();
    virtual float GetRenderZOffset(float) const;
    virtual void ResetInterpolation();
    virtual void ApplyControlledImpulse(const C3DVector &);
    virtual void ApplyControlledAcceleration(const C3DVector &,float);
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
    virtual void OnSerialise(CPersistContext &,bool);
    virtual bool IsComponentSerialisable() const;
    virtual bool IsSerialisableForHeroState() const;
    virtual bool IsCopyable() const;
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const;
    virtual bool HasCollidedWithThingFromTo(const CTCPhysicsBase &,const C3DVector &,const C3DVector &,CPhysicsCollideResponse &) const;
    virtual bool HasCollidedWithThingAt(const CTCPhysicsBase &,const C3DVector &,CPhysicsCollideResponse &) const;
    virtual bool HasCollidedWithLandscapeAt(const C3DVector &,CPhysicsCollideResponse &) const;
    virtual const CThingPhysicsMeshInfo * GetPhysicsMeshInfo() const;
protected:
    virtual void UpdateInterpolation();
    virtual void UpdateOldRHSet();
    virtual void UpdateOldPos();
public:
    C3DVector                       Position;                  // +0x0c
    C3DVector                       OldPosition;               // +0x18
    long                            OldPositionLastFrameSet;   // +0x24
    C3DVector                       Velocity;                  // +0x28
    float                           Radius;                    // +0x34
    CDefPointer<const CPhysicsDef>  PhysicsDef;                // +0x38
    bool                            Moving : 1;                // +0x3c bit 0
    bool                            OldMoving : 1;             // +0x3c bit 1
    CTCPhysicsBase(CThing& thing);
};

CTCPhysicsBase::CTCPhysicsBase(CThing& thing)
    : CTCBase(thing),
      Position(0.0f, 0.0f, 0.0f),
      OldPosition(0.0f, 0.0f, 0.0f),
      OldPositionLastFrameSet(0),
      Velocity(0.0f, 0.0f, 0.0f),
      Radius(-1.0f)
{
    Moving = false;
    OldMoving = false;
}
