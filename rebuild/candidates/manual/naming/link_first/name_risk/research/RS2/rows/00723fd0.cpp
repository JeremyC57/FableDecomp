// CTCPhysicsStandard::CTCPhysicsStandard(CThing& owner) -- CTCPhysicsBase(owner), no physics mesh info, RHSetLastFrameSet 0, all physics flags clear except FeelsGravity and PhysicsEnabled, then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00723FD0, length 50 bytes.
// Leaf: ??0CTCPhysicsStandard
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Callees: CTCPhysicsBase::CTCPhysicsBase(CThing&) @ 0x006B0730. Vtable 0x01265F84 = CTCPhysicsStandard (rtti-vtables.tsv); the
// chunk label "CTCActivationTrigger::CTCActivationTrigger" is propagated and rejected. Ego_r.pdb CTCPhysicsStandard (0x88
// bytes): PPhysicsMeshInfo +0x40, OffsetVector3D +0x44, RHSet +0x50, OldRHSet +0x68, RHSetLastFrameSet +0x80, then sixteen
// `bool : 1` flags in the bytes +0x84 / +0x85 (FeelsGravity and PhysicsEnabled are bit 2 of each).
// Shape: every bitfield of both bytes is initialised, so VC7.1 folds each byte's eight bit stores into one constant store
// (`mov al,4` shared by the two bytes); all initialisers sit before the vtable store (plain members, no member-object
// constructors). engine/CTCPhysicsStandard.h / CTCPhysicsBase.h are flattened PDB PODs (no virtuals, opaque bitfield bytes),
// so the polymorphic classes are modelled locally with the same offsets.
#define FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
class CThing;
class CThingPhysicsMeshInfo;
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "stlport/fable_containers.h"
class C2DBoxI; class C2DVector; class C3DVector; class CCharString; class CPersistContext; class CPhysicsDebugInfo; class CRightHandedSet; class CTCParamsBase; class CThing; class CThingPhysicsMeshInfo;
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };


struct CTCPhysicsStandard : CTCPhysicsBase {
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
public:   // vtable 0x01265F84
    CThingPhysicsMeshInfo* PPhysicsMeshInfo;   // +0x40
    C3DVector       OffsetVector3D;            // +0x44
    CRightHandedSet RHSet;                     // +0x50
    CRightHandedSet OldRHSet;                  // +0x68
    long            RHSetLastFrameSet;         // +0x80
    bool AlwaysFacingMovementDirection : 1;    // +0x84 bit 0
    bool AngledWithGround : 1;
    bool FeelsGravity : 1;
    bool FeelsAirResistance : 1;
    bool OnGround : 1;
    bool OnMesh : 1;
    bool InteractsWithThings : 1;
    bool CollidesWithThings : 1;
    bool CollidesWithThingsOneWay : 1;         // +0x85 bit 0
    bool CollidesWithLandscape : 1;
    bool PhysicsEnabled : 1;
    bool Immoveable : 1;
    bool NavigationLayers : 1;
    bool PushableByHero : 1;
    bool ExcludingCreatures : 1;
    bool Impassable : 1;
    CTCPhysicsStandard(CThing& owner);
};

CTCPhysicsStandard::CTCPhysicsStandard(CThing& owner)
    : CTCPhysicsBase(owner), PPhysicsMeshInfo(0), RHSetLastFrameSet(0),
      AlwaysFacingMovementDirection(false), AngledWithGround(false), FeelsGravity(true), FeelsAirResistance(false),
      OnGround(false), OnMesh(false), InteractsWithThings(false), CollidesWithThings(false),
      CollidesWithThingsOneWay(false), CollidesWithLandscape(false), PhysicsEnabled(true), Immoveable(false),
      NavigationLayers(false), PushableByHero(false), ExcludingCreatures(false), Impassable(false)
{
}