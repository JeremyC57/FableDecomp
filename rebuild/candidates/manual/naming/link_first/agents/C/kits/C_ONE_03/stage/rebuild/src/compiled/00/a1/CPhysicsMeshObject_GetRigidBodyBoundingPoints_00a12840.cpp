// CPhysicsMeshObject::GetRigidBodyBoundingPoints(std::vector<C3DVector>& points) const -- ask the physics mesh (held through a counted-pointer copy) for its rigid-body bounding points, then scale every point by the object's Scale (+0x38)
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A12840, length 74 bytes.
// Identity: Ego_r.pdb `?GetRigidBodyBoundingPoints@CPhysicsMeshObject@@QBEXAAV?$vector@VC3DVector@@...@Z`.
// Callees: CPhysicsMesh::GetRigidBodyBoundingPoints(std::vector<C3DVector>&) const @ 0x00A6CB20, the
// mesh's virtual release (slot 1), the SGI `for_each<C3DVector*, scale functor>` @ 0x00A13440
// (`__fastcall`: hidden functor result in ecx, `first` in edx, `last` and the by-value functor on
// the stack; it multiplies each component by the functor's float; manifest label
// `_For_each<C3DVector*,CAddElements<C3DVector>>`).
// Shape: a LOCAL copy of the Mesh counted pointer (add-ref `inc [esi+4]`, release with no clearing
// store, the pointee kept in esi across the call); the scale functor is a 4-byte record whose float
// is copied as a dword (`mov ecx,[ebx+38h]`), built in the dead `points` argument slot that also
// receives the discarded functor result (`mov [esp+14h],ecx` ... `lea ecx,[esp+18h]`).
// Naming (NF138, 2026-11-20; q4802 family): the local C3DVectorVector stand-in replaced by the STLport vector<C3DVector> of the shared
//   stlport/fable_containers.h; own leaf ?GetRigidBodyBoundingPoints@CPhysicsMeshObject@@QBEXAAUC3DVectorVector@@@Z -> the Ego_r.pdb /
//   FableWin.pdb spelling (already bound by 0x0075B000), and 0x00A6CB20 binds the PDB ?GetRigidBodyBoundingPoints@CPhysicsMesh@@QBEXAAV?$vector@...
//   (its self leaf in the same hand-back). The local CPhysicsMesh declaration respelled in place.
// Leaf: ?GetRigidBodyBoundingPoints@CPhysicsMeshObject@@QBEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"

class CPhysicsMesh { public:
    virtual void v00();
    virtual void DeleteThis();                     // slot 1
    long m_refCount;                               // +0x04
    void GetRigidBodyBoundingPoints(std::vector<C3DVector>& points) const;   // 0x00A6CB20
};

template <class T> class CIVCountedPointer { public:
    T* m_pObject;
    CIVCountedPointer(const CIVCountedPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            ++m_pObject->m_refCount;
    }
    ~CIVCountedPointer()
    {
        T* object = m_pObject;
        if (object) {
            if (--object->m_refCount == 0)
                object->DeleteThis();
            m_pObject = 0;
        }
    }
    T* operator->() const { return m_pObject; }
};

struct CRescaleBy {
    float m_scale;
    CRescaleBy(float scale) : m_scale(scale) { }
};
class C3DVector; namespace std { template <class _A0, class _A1> _A1 __fastcall for_each(_A0, _A0, _A1); }   // 0x00A13440

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

class CPhysicsMeshObject : public CBaseClass { public:           // vtable 0x0125D084
    CIVCountedPointer<CPhysicsMesh> Mesh;          // +0x04
    float PositionMatrix[12];                      // +0x08 CMatrix3x4
    float Scale;                                   // +0x38
    float OO_Scale;                                // +0x3c
    void GetRigidBodyBoundingPoints(std::vector<C3DVector>& points) const;
};

void CPhysicsMeshObject::GetRigidBodyBoundingPoints(std::vector<C3DVector>& points) const
{
    {
        CIVCountedPointer<CPhysicsMesh> mesh(Mesh);
        mesh->GetRigidBodyBoundingPoints(points);
    }
    std::for_each<class C3DVector *, struct CRescaleBy >(points.begin(), points.end(), CRescaleBy(Scale));
}