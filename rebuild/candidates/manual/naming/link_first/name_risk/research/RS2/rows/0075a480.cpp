// CTCPhysicsRigidBody::~CTCPhysicsRigidBody() -- free the physics mesh info, then the member vectors (the rigid body's two configuration vertex lists and its bounding vertices, Collidors, CollidingVertexIndex, CollisionNormal), the CTCPhysicsBase PhysicsDef release, and ~CTCBase
// Leaf: ??1CTCPhysicsRigidBody
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075A480, 162 bytes. Sole caller: the ??_G 0x0075C020 (slot 0 of
//   the CTCPhysicsRigidBody vtable 0x0126996C).
// Identity: the first store is vtable 0x0126996C (RTTI .?AVCTCPhysicsRigidBody@@ : CTCPhysicsBase : CTCBase :
//   CBaseClassNonCopyable : CBaseClass); its slot 0 ??_G is the only caller. A user-declared virtual dtor (the vtable store
//   stays); CTCPhysicsBase's is implicit (no CTCPhysicsBase vtable store: VC7.1 drops it in a compiler-generated dtor), so
//   its PhysicsDef release (+0x38) is expanded here before the tail jump to ~CTCBase 0x00686830 (??1CTCBase@@UAE@XZ).
// Callees: operator delete 0x00BFE9BC; free 0x00BFEA14 (STLport allocator<T>::deallocate, six vectors); ~CTCBase 0x00686830;
//   the PhysicsDef pointee's virtual Delete (slot 1, `call [eax+4]`).
// Layout (Ego_r.pdb, retail STLport 12-byte vectors; engine/CTCPhysicsRigidBody.h agrees): CollisionNormal +0x40,
//   CollidingVertexIndex +0x4C, Collidors +0x58, PPhysicsMeshInfo +0x64, RHSet +0x68, OldRHSet +0x80, OffsetVector +0x98,
//   Body (CRigidBody, 0x1B8) +0xA0 = BodyBoundingVertices +0x44, CurrentConfig +0x50, LastConfig +0x104 (CRigidBodyConfig
//   0xB4, BoundingVertices +0xA8) -> free order +0x24C, +0x198, +0xE4. CTCPhysicsBase (0x40): PhysicsDef +0x38.
// Shape: the body is `if (PPhysicsMeshInfo) delete PPhysicsMeshInfo;` (a bare `delete` drops retail's null test: 158 v 162);
//   then the member vectors in reverse order (trivial element dtors, _Vector_base frees _M_start when non-null).
// Header debt: engine/CTCBase.h, engine/CTCPhysicsBase.h and engine/CTCPhysicsRigidBody.h are flattened PODs (vptr word,
//   opaque vectors), so the polymorphic chain is modelled locally with the PDB member names; C3DVector / C2DVector /
//   CMatrix3x4 / CRightHandedSet / CRigidBody / CRigidBodyConfig have no headers (Ego_r layouts).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
#include "engine/CBaseClassNonCopyable.h"
class C2DBoxI; class C2DVector; class C3DVector; class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CPhysicsCollideResponse; class CPhysicsDebugInfo; class CRightHandedSet; class CTCBase; class CTCParamsBase; class CTCPhysicsBase; class CThingPhysicalDebugInfo; class CThingPhysicsMeshInfo; enum ETCInterfaceType;
namespace NTCMessages { class CMessageBase; }
extern "C" void __cdecl free(void* block);                                       // 0x00BFEA14
namespace std {
template <class _Tp> class allocator {
public:
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Alloc> class _STLP_alloc_proxy : public _Alloc {
public:
    _Value _M_data;
};
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator> inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    for (; __first != __last; ++__first) _Destroy(&*__first);
}
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Alloc> _M_end_of_storage;
    ~_Vector_base()
    {
        if (_M_start != 0) _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    ~vector() { _Destroy(this->_M_start, this->_M_finish); }
};
} // namespace std

class CThing;
class CPhysicsDef;
class CThingPhysicsMeshInfo;
#include "engine/C3DVector.h"
class C2DVector { public: float X, Y; };
class CMatrix3x4 { public: float Elements[12]; };                     // 0x30 bytes (Ego_r.pdb; members not touched)
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
class CRigidBodyConfig {
public:
    C3DVector CMPosition; CMatrix3x4 Orientation; C3DVector CMVelocity; C3DVector AngularMomentum; C3DVector CMForce;
    C3DVector Torque; CMatrix3x4 InverseWorldInertiaTensor; C3DVector AngularVelocity;
    std::vector<C3DVector> BoundingVertices;                             // +0xa8
};
class CRigidBody {
public:
    float OneOverMass; float CoefficientOfRestitution; CMatrix3x4 InverseBodyInertiaTensor; C3DVector CMPosition;
    std::vector<C3DVector> BodyBoundingVertices;                         // +0x44
    CRigidBodyConfig CurrentConfig;                                      // +0x50
    CRigidBodyConfig LastConfig;                                         // +0x104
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
    CTCBase(CThing& owner);
    CThing* ParentThing;                                                 // +0x04
    bool    ToBeRemoved;                                                 // +0x08
    bool    IsInGlobalUpdateTCs;                                         // +0x09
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
    CTCPhysicsBase(CThing& owner);
    C3DVector Position;                                                  // +0x0c
    C3DVector OldPosition;                                               // +0x18
    long      OldPositionLastFrameSet;                                   // +0x24
    C3DVector Velocity;                                                  // +0x28
    float     Radius;                                                    // +0x34
    CDefPointer<const CPhysicsDef> PhysicsDef;                           // +0x38
    bool      Moving : 1;                                                // +0x3c
    bool      OldMoving : 1;
};
class CTCPhysicsRigidBody : public CTCPhysicsBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCPhysicsRigidBody();
    virtual void ConstructFromParams(const CTCParamsBase &);
    virtual void OnCreate();
    virtual void Move();
    virtual void UpdateInterpolation();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual float GetFacingAngleXY() const;
    virtual float GetFacingAngleYZ() const;
    virtual float GetFacingAngleXZ() const;
    virtual void SetFacingAngleXY(float);
    virtual void SetFacingAngleYZ(float);
    virtual void SetFacingAngleXZ(float);
    virtual C3DVector GetFacingVector() const;
    virtual void SetFacingAnglesFromRHSet(const CRightHandedSet &);
    virtual void SetRHSet(const CRightHandedSet &);
    virtual CRightHandedSet GetRHSet(float) const;
    virtual const CRightHandedSet &GetRHSet() const;
    virtual const CRightHandedSet &GetLastRHSet() const;
    virtual bool CanCollideWithThings() const;
    virtual bool CanCollideWithThingsOneWay() const;
    virtual bool CanCollideWithLandscape() const;
    virtual bool CanInteractWithThings() const;
    virtual const CThingPhysicsMeshInfo *GetPhysicsMeshInfo() const;
    virtual bool IsAffectedByGravity() const;
    virtual C2DVector GetOffsetVector() const;
protected:
    virtual C2DBoxI GetPossibleCollidedWithArea() const;
    virtual void SetPhysicsMeshBankIndex(long);

public:
    CTCPhysicsRigidBody(CThing& owner);
    std::vector<C3DVector> CollisionNormal;                              // +0x40
    std::vector<long>      CollidingVertexIndex;                         // +0x4c
    std::vector<CThing*>   Collidors;                                    // +0x58
    CThingPhysicsMeshInfo* PPhysicsMeshInfo;                             // +0x64
    CRightHandedSet        RHSet;                                        // +0x68
    CRightHandedSet        OldRHSet;                                     // +0x80
    C2DVector              OffsetVector;                                 // +0x98
    CRigidBody             Body;                                         // +0xa0
};
CTCPhysicsRigidBody::~CTCPhysicsRigidBody()
{
    if (PPhysicsMeshInfo)
        delete PPhysicsMeshInfo;
}