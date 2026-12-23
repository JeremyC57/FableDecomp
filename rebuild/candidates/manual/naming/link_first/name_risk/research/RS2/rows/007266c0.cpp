// CTCPhysicsNavigator::CTCPhysicsNavigator(CThing* thing) -- CTCPhysicsStandard base, not navigating, AdditionalImpulse zeroed, both forced-move bits cleared
// Retail: Fable.exe (TLC, VC7.1) @ 0x007266C0, 58 bytes. Stores vtable 0x01266314 = CTCPhysicsNavigator (rtti-vtables.tsv), so the
//   catalogue's "CTCPhysicsBase::CTCPhysicsBase" label is wrong.
// Callees: CTCPhysicsStandard::CTCPhysicsStandard @ 0x00723FD0 (manifest "CTCActivationTrigger::CTCActivationTrigger", propagated;
//   CTCPhysicsControlled's constructor calls it too).
// Layout (PDB CTCPhysicsNavigator, 0xb0, packed 1 -- engine/CTCPhysicsNavigator.h carries the same offsets as a flat struct, so the
//   polymorphic class is modelled locally for its constructor): Navigating +0x88, PositionToNavigateTo +0x89, AdditionalImpulse +0x95,
//   ForcedMoveToPos +0xa1, {ForcedMoveToPosSet:1, ForcedMoveToPosUsePhysics:1} +0xad.
// Shape: Navigating (a plain initialiser) is stored before the vtable; AdditionalImpulse is a C3DVector member built by its inline
//   value constructor (after the vtable, from the shared zero register); the two bits are body assignments (one `and 0FCh`).
// Leaf: ??0CTCPhysicsNavigator
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
class CThing;

#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "stlport/fable_containers.h"
class C2DBoxI; class C2DVector; class C3DVector; class CCharString; class CPersistContext; class CPhysicsDebugInfo; class CRightHandedSet; class CTCParamsBase; class CThing; class CThingPhysicsMeshInfo;

#pragma pack(push, 1)
struct CTCPhysicsStandard : public CTCPhysicsBase {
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
public:
    unsigned char _base[0x48];              // +0x04 CTCPhysicsBase + CTCPhysicsStandard members
    CTCPhysicsStandard(CThing& thing);      // 0x00723FD0
};

struct CTCPhysicsNavigator : CTCPhysicsStandard {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void Move();
    virtual void OnCreate();
    virtual void SetPositionToNavigateTo(const C3DVector &);
    virtual bool IsNavigationEnabled() const;
    virtual void EnableNavigator(bool);
    virtual void SetForcedToMovePos(const C3DVector &, bool);
    virtual void ResetPosition(const C3DVector &);
    virtual void SetPosition(const C3DVector &);
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const;
    virtual void ApplyControlledImpulse(const C3DVector &);

    bool      Navigating;                   // +0x88
    C3DVector PositionToNavigateTo;         // +0x89
    C3DVector AdditionalImpulse;            // +0x95
    C3DVector ForcedMoveToPos;              // +0xa1
    bool      ForcedMoveToPosSet : 1;       // +0xad bit 0
    bool      ForcedMoveToPosUsePhysics : 1;// +0xad bit 1
    CTCPhysicsNavigator(CThing* thing);
};
#pragma pack(pop)

CTCPhysicsNavigator::CTCPhysicsNavigator(CThing* thing)
    : CTCPhysicsStandard(*thing), Navigating(false), AdditionalImpulse(0.0f, 0.0f, 0.0f)
{
    ForcedMoveToPosSet = false;
    ForcedMoveToPosUsePhysics = false;
}