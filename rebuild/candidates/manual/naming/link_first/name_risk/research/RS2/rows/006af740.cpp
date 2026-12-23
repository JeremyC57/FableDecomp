// CTCPhysicsBase::UpdateOldPosition() -- once per world frame, copy Position into OldPosition, remember the frame and copy Moving into OldMoving
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AF740, length 64 bytes (vtable 0x0125D2C4 = CTCPhysicsBase slot 96, also
// slot 96 of CTCPhysicsStandard 0x01265F84; rtti-vtables.tsv). The chunk label "CTCPhysicsStandard::UpdateOldRHSet" is
// propagated (that is slot 95, 0x00723930); this is its CTCPhysicsBase sibling for the position.
// Leaf: ?UpdateOldPos@CTCPhysicsBase@@MAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Callees: CTCBase::GetWorld() @ 0x00686A70, CWorld::GetFrameNumber() @ 0x0049D870 (static: called with no this). Both names
// are descriptive: 0x00686A70 returns [0x013B8A1C]+0x24 without reading ecx, 0x0049D870 returns the global 0x013B89BC (the
// manifest labels CViewBase::GetDisplayEngine / GFGetPreMainMemoryUsed are propagated).
// Shape: as UpdateOldRHSet: static frame getter through the GetWorld() object expression, `cmp [esi+24h],eax ; je`, the
// 12-byte copy through `lea` bases (POD C3DVector), then the one-bit copy OldMoving = Moving (`mov dl,al ; shl dl,1 ; xor ;
// and dl,2 ; xor`).
// Layout: Ego_r.pdb CTCPhysicsBase (0x40: Position +0x0c, OldPosition +0x18, OldPositionLastFrameSet +0x24, Velocity +0x28,
// Radius +0x34, PhysicsDef +0x38, Moving / OldMoving bits 0 / 1 of +0x3c) and CTCPhysicsStandard (0x88: PPhysicsMeshInfo
// +0x40, OffsetVector3D +0x44, RHSet +0x50, OldRHSet +0x68, RHSetLastFrameSet +0x80, sixteen `bool : 1` flags in +0x84/+0x85).
// engine/CTCPhysicsBase.h / CTCPhysicsStandard.h are flattened PODs without virtuals (RHSet as opaque bytes), so the
// polymorphic hierarchy is modelled locally with the same offsets (as the landed constructor 0x00723FD0 does).
#include "engine/C3DVector.h"
class C2DVector; class C3DVector; class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CPhysicsCollideResponse; class CPhysicsDebugInfo; class CRightHandedSet; class CTCBase; class CTCParamsBase; class CTCPhysicsBase; class CThingPhysicalDebugInfo; class CThingPhysicsMeshInfo; enum ETCInterfaceType;
namespace NTCMessages { class CMessageBase; }
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
class CWorld { public:
    static long __fastcall GetFrame();              // 0x0049D870 (`mov eax,[0x013B89BC] ; ret`, no this)
};

class CTCBase
{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCBase();
protected:
    virtual void OnSerialise(CPersistContext &, bool);
public:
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
protected:
    CWorld& GetWorld() const;   // 0x00686A70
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
    
 public:                        // 0x40 bytes
    void*     m_tcBase[2];                     // +0x04 CTCBase body
    C3DVector Position;                        // +0x0c
    C3DVector OldPosition;                     // +0x18
    long      OldPositionLastFrameSet;         // +0x24
    C3DVector Velocity;                        // +0x28
    float     Radius;                          // +0x34
    void*     PhysicsDef;                      // +0x38 CDefPointer<CPhysicsDef const>::Object
    bool Moving : 1;                           // +0x3c bit 0
    bool OldMoving : 1;                        // +0x3c bit 1
};

struct CTCPhysicsStandard : CTCPhysicsBase {   // 0x88 bytes
    void*           PPhysicsMeshInfo;          // +0x40
    C3DVector       OffsetVector3D;            // +0x44
    CRightHandedSet RHSet;                     // +0x50
    CRightHandedSet OldRHSet;                  // +0x68
    long            RHSetLastFrameSet;         // +0x80
    bool AlwaysFacingMovementDirection : 1;    // +0x84 bit 0
    bool AngledWithGround : 1;
    bool FeelsGravity : 1;                     // bit 2
    bool FeelsAirResistance : 1;
    bool OnGround : 1;
    bool OnMesh : 1;
    bool InteractsWithThings : 1;
    bool CollidesWithThings : 1;
    unsigned char m_flags85;                   // +0x85 CollidesWithThingsOneWay .. Impassable
};
void CTCPhysicsBase::UpdateOldPos()
{
    long frame = GetWorld().GetFrame();
    if (OldPositionLastFrameSet != frame) {
        OldPosition = Position;
        OldPositionLastFrameSet = frame;
        OldMoving = Moving;
    }
}
