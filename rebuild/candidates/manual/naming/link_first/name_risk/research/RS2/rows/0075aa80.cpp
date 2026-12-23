// CTCPhysicsRigidBody::CTCPhysicsRigidBody(CThing* parent) -- CTCPhysicsBase(parent), own vtable, the three collision vectors and the rigid body's three vertex vectors empty, no physics mesh info yet
// Leaf: ??0CTCPhysicsRigidBody@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCPhysicsBase(CThing&) (0x006B0730, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075AA80, 111 bytes. Vtable 0x0126996C (CTCPhysicsRigidBody: slot 3 ConstructFromParams
//   0x00759900, slot 4 OnCreate 0x0075B2D0, slot 97 GetPossibleCollidedWithArea 0x00759870).
// Callees: CTCPhysicsBase::CTCPhysicsBase(CThing&) @ 0x006B0730.
// Layout: PDB CTCPhysicsRigidBody (engine/CTCPhysicsRigidBody.h) with retail 12-byte STLport vectors: CollisionNormal +0x40,
//   CollidingVertexIndex +0x4c, Collidors +0x58, PPhysicsMeshInfo +0x64, RHSet +0x68, OldRHSet +0x80, OffsetVector +0x98,
//   Body +0xa0 (CRigidBody: BodyBoundingVertices +0x44, CurrentConfig +0x50 and LastConfig +0x104, each CRigidBodyConfig 0xb4
//   with BoundingVertices at +0xa8 -> +0xe4, +0x198, +0x24c). Matrices / vectors of floats are left uninitialised.
// Shape: member vectors zeroed by their inline ctors in declaration order with one shared zero register; PPhysicsMeshInfo is a
//   body assignment (stored last).
#define FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/CTCPhysicsBase.h"
class C2DBoxI; class C2DVector; class C3DVector; class CCharString; class CPersistContext; class CRightHandedSet; class CTCParamsBase; class CThingPhysicsMeshInfo;
class CThing;
template <class T> struct CRetailVector {       // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
class C2DVector { public: float X, Y; };
struct CRigidBodyConfig {                       // retail 0xb4
    unsigned char _pad00[0xa8];                 // CMPosition, Orientation, CMVelocity, AngularMomentum, CMForce, Torque,
                                                // InverseWorldInertiaTensor, AngularVelocity
    CRetailVector<C3DVector> BoundingVertices;  // +0xa8
};
struct CRigidBody {
    unsigned char _pad00[0x44];                 // OneOverMass, CoefficientOfRestitution, InverseBodyInertiaTensor, CMPosition
    CRetailVector<C3DVector> BodyBoundingVertices;   // +0x44
    CRigidBodyConfig CurrentConfig;             // +0x50
    CRigidBodyConfig LastConfig;                // +0x104
};
class CThingPhysicsMeshInfo;
struct CTCPhysicsRigidBody : CTCPhysicsBase {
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
    CRetailVector<C3DVector> CollisionNormal;   // +0x40
    CRetailVector<long>      CollidingVertexIndex;   // +0x4c
    CRetailVector<CThing*>   Collidors;         // +0x58
    CThingPhysicsMeshInfo*   PPhysicsMeshInfo;  // +0x64
    CRightHandedSet RHSet;                      // +0x68
    CRightHandedSet OldRHSet;                   // +0x80
    C2DVector       OffsetVector;               // +0x98
    CRigidBody      Body;                       // +0xa0
    CTCPhysicsRigidBody(CThing& parent);
};

CTCPhysicsRigidBody::CTCPhysicsRigidBody(CThing& parent) : CTCPhysicsBase(parent)
{
    PPhysicsMeshInfo = 0;
}