// NUISystem::CMesh::~CMesh() -- 3D mesh component dtor: clear the engine primitive handle, then the handle's own destructor and ~CChangingStateComponent
// Leaf: ??1CMesh@NUISystem@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550230, 163 bytes, tail jump to the base destructor.
// Identity: the vtable stores 0x01249F9C / 0x01249F74 / 0x01249F6C carry RTTI `.?AVCMesh@NUISystem@@` (CUIInterface @0, CObserver @4,
//   CActionParam @0x18); rtti_bases: CMesh : CChangingStateComponent : CComponent; Ego_r.pdb has `??1CMesh@NUISystem@@UAE@XZ`.
// Callees: ~CBaseClass 0x0099A2E0 (the handle's base, out of line), NUISystem::CChangingStateComponent::~CChangingStateComponent
//   0x0052CCF0 (tail jump); virtual calls: the primitive's NotifyReleased (slot 3) and CIVCountedPointeeBase::Delete (slot 1).
// Layout: Ego_r.pdb CMesh (0x1D4): MeshIndex +0x18C, MeshType +0x190, Handle +0x194, Height +0x19C, Width +0x1A0, Orientation
//   +0x1A4, RotationAxis +0x1BC, RotationSpeed +0x1C8, AnimationIndex +0x1CC, NoRenderNextFrame +0x1D0; retail is 0x30 lower
//   (Handle +0x164). No engine header exists for NUISystem::CMesh (header debt), so the polymorphic class is modelled here.
// Shape: the landed NUISystem::CSprite::~CSprite 0x0041AB40 model: the user body is `Handle.Clear();` (null-safe
//   GetReferenceCount() == 1 test, NotifyReleased(*this), `Data.Reset(0)`), then the inline ~CEnginePrimitiveHandle (handle vtable
//   0x0122F598, Clear() again, the CIVCountedPointer destructor, ~CBaseClass) and the out-of-line base destructor.
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "fable_compiler.h"
void __cdecl operator delete(void* block);                  // 0x00BFE9BC

#include "engine/CCountedPointer.h"

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/NUISystem_CChangingStateComponent.h"
class CEnginePrimitiveHandle; class CIEngine; class CRightHandedSet; enum EEngineGraphicType;
namespace NUISystem { class CComponent; }
class CEnginePrimitiveHandle;
class CIVCountedPointeeBase { public:
    virtual ~CIVCountedPointeeBase();
    virtual void Delete() const;                            // slot 1 (+0x04)
    mutable unsigned long IVRefCount;                       // +0x04
};
class CEnginePersistentPrimitiveBase : public CIVCountedPointeeBase {
    friend class CEnginePrimitiveHandle;
protected:
    virtual void CUnprovenSlot2_012a3d60() = 0;             // slot 2: _purecall in the vtable 0x012A3D60 (no PDB name found)
    virtual void NotifyReleased(const CEnginePrimitiveHandle& handle);   // slot 3 (+0x0C)
    virtual bool WasRendered() const;                       // slot 4
};
template <class T> class CIVCountedPointer { public:
    CIVCountedPointeeBase* Object;
    T* operator->() const { return static_cast<T*>(Object); }
    unsigned long GetRefCount() const { return Object ? Object->IVRefCount : 0; }
    FABLE_FORCEINLINE void Release()
    {
        CIVCountedPointeeBase* object = Object;
        if (object) {
            if (--object->IVRefCount == 0)
                object->Delete();
            Object = 0;
        }
    }
    FABLE_FORCEINLINE void Reset(T* object)
    {
        Release();
        Object = object;
        if (object)
            ++object->IVRefCount;
    }
    FABLE_FORCEINLINE ~CIVCountedPointer() { Release(); }
};
class CEnginePrimitiveHandle : public CBaseClass { public:  // vtable 0x0122F598, 8 bytes
    CIVCountedPointer<CEnginePersistentPrimitiveBase> Data; // +0x04
    unsigned long GetReferenceCount() const { return Data.GetRefCount(); }
    FABLE_FORCEINLINE void Clear()
    {
        if (GetReferenceCount() == 1)
            Data->NotifyReleased(*this);
        Data.Reset(0);
    }
    FABLE_FORCEINLINE virtual ~CEnginePrimitiveHandle() { Clear(); }
};


#include "engine/C3DVector.h"
class CRightHandedSet { public:
    C3DVector Up;                                           // +0x00
    C3DVector Forward;                                      // +0x0C
};
enum EEngineGraphicType { };                                // values not needed here

namespace NUISystem {
class CMesh : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CMesh();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual unsigned long GetMeshIndex();
    virtual void SetMeshIndex(unsigned long);
    virtual void SetHeight(unsigned long);
    virtual void SetWidth(unsigned long);
    virtual void SetAnimationIndex(unsigned long);
    virtual void SetMeshType(EEngineGraphicType);
    virtual void Initialise();
    virtual void Update(float);
    virtual void SetOrientation(CRightHandedSet &);
 public:
    unsigned long          MeshIndex;                       // +0x15C
    EEngineGraphicType     MeshType;                        // +0x160
    CEnginePrimitiveHandle Handle;                          // +0x164
    unsigned long          Height;                          // +0x16C
    unsigned long          Width;                           // +0x170
    CRightHandedSet        Orientation;                     // +0x174
    C3DVector              RotationAxis;                    // +0x18C
    float                  RotationSpeed;                   // +0x198
    unsigned long          AnimationIndex;                  // +0x19C
    unsigned char          NoRenderNextFrame;               // +0x1A0
};

CMesh::~CMesh()
{
    Handle.Clear();
}
} // namespace NUISystem