// CTCPhysicsStandard::SetInteractionFlags(long flags) -- copy the physics-interaction flag word into the sixteen bool:1 flags; dropping Immoveable re-enables physics
// Leaf: ?SetInteractionFlags@CTCPhysicsStandard@@UAEXJ@Z
// Name: Ego_r.pdb and FableWin.pdb. The row had an unsigned long argument.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007234C0, 176 bytes (`ret 4`). CTCPhysicsStandard vtable 0x01265F84 slot 43 (catalog
//   "vfunc_43"; GOTCHAS chunk 168 names slot 43 SetInteractionFlags).
// Callee: EnablePhysics(bool), slot 36 (here 0x00723630), called through the class table.
// Layout: Ego_r.pdb CTCPhysicsStandard flag bytes +0x84 (AlwaysFacingMovementDirection .. CollidesWithThings, bits 0-7) and +0x85
//   (CollidesWithThingsOneWay .. Impassable). engine/CTCPhysicsStandard.h does not declare this function, so the class stands here.
// Shape: one assignment per flag from `(flags >> bit) & 1`; VC7.1 merges every store into one byte into a single shifted/or-ed
//   build plus `and cl,3Ch` keep mask (FeelsGravity/FeelsAirResistance/OnGround/OnMesh, PhysicsEnabled/NavigationLayers kept).
//   The old Immoveable is read from the merged byte before its own `xor/and 8/xor` store, then `old && !new` calls slot 36.
//   Flag word bits used: 1 landscape, 2 things, 3 things one-way, 4 interacts, 5 immoveable, 6 facing, 8 angled, 10 excluding
//   creatures, 11 impassable.
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
class CThingPhysicsMeshInfo;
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
protected:
    CThingPhysicsMeshInfo* PPhysicsMeshInfo;    // +0x40
    C3DVector       OffsetVector3D;             // +0x44
    CRightHandedSet RHSet;                      // +0x50
    CRightHandedSet OldRHSet;                   // +0x68
    long            RHSetLastFrameSet;          // +0x80
    bool AlwaysFacingMovementDirection : 1;     // +0x84 bit 0
    bool AngledWithGround : 1;                  //       bit 1
    bool FeelsGravity : 1;                      //       bit 2
    bool FeelsAirResistance : 1;                //       bit 3
    bool OnGround : 1;                          //       bit 4
    bool OnMesh : 1;                            //       bit 5
    bool InteractsWithThings : 1;               //       bit 6
    bool CollidesWithThings : 1;                //       bit 7
    bool CollidesWithThingsOneWay : 1;          // +0x85 bit 0
    bool CollidesWithLandscape : 1;             //       bit 1
    bool PhysicsEnabled : 1;                    //       bit 2
    bool Immoveable : 1;                        //       bit 3
    bool NavigationLayers : 1;                  //       bit 4
    bool PushableByHero : 1;                    //       bit 5
    bool ExcludingCreatures : 1;                //       bit 6
    bool Impassable : 1;                        //       bit 7
};
void CTCPhysicsStandard::SetInteractionFlags(long flags)
{
    AlwaysFacingMovementDirection = (flags & 0x40) != 0;
    AngledWithGround = (flags & 0x100) != 0;
    InteractsWithThings = (flags & 0x10) != 0;
    CollidesWithThings = (flags & 0x4) != 0;
    CollidesWithThingsOneWay = (flags & 0x8) != 0;
    CollidesWithLandscape = (flags & 0x2) != 0;
    ExcludingCreatures = (flags & 0x400) != 0;
    Impassable = (flags & 0x800) != 0;
    bool wasImmoveable = Immoveable;
    Immoveable = (flags & 0x20) != 0;
    if (wasImmoveable && !Immoveable)
        EnablePhysics(true);
}
