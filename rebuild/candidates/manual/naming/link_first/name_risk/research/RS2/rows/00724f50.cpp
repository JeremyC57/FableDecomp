// CTCPhysicsControlled::CTCPhysicsControlled(CThing& thing) -- CTCPhysicsStandard base, both forced-move bits cleared, RenderZOffset and LastRenderZOffset zeroed
// Retail: Fable.exe (TLC, VC7.1) @ 0x00724F50, 45 bytes. Stores vtable 0x0126616C = CTCPhysicsControlled (rtti-vtables.tsv).
// Callees: CTCPhysicsStandard::CTCPhysicsStandard @ 0x00723FD0 (manifest "CTCActivationTrigger::CTCActivationTrigger", propagated).
// Layout (PDB CTCPhysicsControlled, 0xac; no engine header): ImpulseVelocity +0x88, ForcedMoveToPos +0x94,
//   {ForcedMoveToPosSet:1, ForcedMoveToPosUsePhysics:1} +0xa0, RenderZOffset +0xa4, LastRenderZOffset +0xa8.
// Shape: everything is stored before the vtable as body assignments in source order: the bit pair cleared in one `and 0FCh`,
//   then the two floats from the xor zero register (as initialisers the floats are stored first).
// Leaf: ??0CTCPhysicsControlled
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCPhysicsControlled@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCPhysicsControlled@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
class CThing;

#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "stlport/fable_containers.h"
class C2DBoxI; class C2DVector; class C3DVector; class CCharString; class CPersistContext; class CPhysicsDebugInfo; class CRightHandedSet; class CTCParamsBase; class CThing; class CThingPhysicsMeshInfo;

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

struct CTCPhysicsControlled : CTCPhysicsStandard {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
private:
    virtual void UpdateOnSurface(std::vector<CThing *,std::allocator<CThing *> > &, C3DVector &);
public:
    virtual void ApplyControlledImpulse(const C3DVector &);
    virtual void ApplyControlledAcceleration(const C3DVector &, float);
    virtual void Move();
    virtual void OnCreate();
    virtual C2DBoxI GetPossibleCollidedWithArea() const;
    virtual void SetForcedToMovePos(const C3DVector &, bool);
    virtual void ResetMovementState();
    virtual C3DVector GetImpulse() const;
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const;
    virtual float GetRenderZOffset(float) const;

    C3DVector ImpulseVelocity;              // +0x88
    C3DVector ForcedMoveToPos;              // +0x94
    bool      ForcedMoveToPosSet : 1;       // +0xa0 bit 0
    bool      ForcedMoveToPosUsePhysics : 1;// +0xa0 bit 1
    float     RenderZOffset;                // +0xa4
    float     LastRenderZOffset;            // +0xa8
    CTCPhysicsControlled(CThing& thing);
};

CTCPhysicsControlled::CTCPhysicsControlled(CThing& thing)
    : CTCPhysicsStandard(thing)
{
    ForcedMoveToPosSet = false;
    ForcedMoveToPosUsePhysics = false;
    RenderZOffset = 0.0f;
    LastRenderZOffset = 0.0f;
}