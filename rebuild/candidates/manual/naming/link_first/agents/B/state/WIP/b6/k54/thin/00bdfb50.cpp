// CLocalDetailPrimitiveMesh::CLocalDetailPrimitiveMesh(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map) -- the local-detail primitive base (no next, empty bounding sphere, type and map), this class's vtable and an empty engine primitive handle
// Leaf: ??0CLocalDetailPrimitiveMesh@@QAE@PBVCLocalDetailObjectCollectionType@@PAVCLocalDetailCacheMap@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDFB50, 69 bytes, thiscall, `ret 8`, returns this.
// Identity (proven): stores vtable 0x012A7E04 (RTTI .?AVCLocalDetailPrimitiveMesh@@ : CLocalDetailPrimitiveBase :
//   CMovableResource); Ego_r.pdb ??0CLocalDetailPrimitiveMesh@@QAE@PBVCLocalDetailObjectCollectionType@@PAVCLocalDetailCacheMap@@@Z.
//   The catalog label "CLocalDetailPrimitiveRepeatedMesh" is propagated from the byte-similar 0x00BFAA80 (which stores
//   the RepeatedMesh vtable 0x012A82AC).
// Callees: CBaseClass::CBaseClass 0x0099A2D0 (the PrimitiveHandle's base); vtable 0x0122F598 CEnginePrimitiveHandle.
// Layout (Ego_r.pdb): CLocalDetailPrimitiveBase {Next +4, BoundingBox +8, BoundingSphere +0x20, Type +0x30, Map +0x34},
//   Matrix CMatrix3x4 +0x38, Scale +0x68, PrimitiveHandle CEnginePrimitiveHandle +0x6C (0x74 bytes).
// Shape: CMovableResource's and the base's inline constructors (their vptr stores dead), C3DBoundingSphere's default
//   constructor zeroing centre and radius; the handle's inline constructor (CBaseClass out of line, vtable, Data = 0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CEnginePrimitiveHandle.h"

#include "engine/C3DVector.h"
class C3DBoundingBox {
public:
    C3DVector Min, Max;
};
class C3DBoundingSphere {
public:
    C3DBoundingSphere() : Center(0.0f, 0.0f, 0.0f), Radius(0.0f) { }
    C3DVector Center;
    float Radius;
};
class CMatrix3x4 {
public:
    float E11, E12, E13, E21, E22, E23, E31, E32, E33, E41, E42, E43;
};

#include "engine/CMovableResource.h"   // the empty ~CMovableResource is inline: ??_GCLocalDetailPrimitiveBase here equals 0x00BDF720
class CLocalDetailObjectCollectionType;
class CLocalDetailCacheMap;

class CEngineCamera;
class CDataInputStream;
enum LOCAL_DETAIL_PRIMITIVE_TYPE { };

class CLocalDetailPrimitiveBase : public CMovableResource {
public:
    virtual void RelocateData(long, void*, void*, long);     // slot 1  0x00BDF700
    virtual bool CanRelocateData(long) const;                // slot 2  0x00BF9A80
    virtual void RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float);   // slot 4  0x00BDF6D0
    virtual void AddObjectsToPrimitiveRenderer() = 0;        // slot 5
    virtual bool NeedsRenderUpdate();                        // slot 6  0x00BDF6E0
    virtual void OnPostRelocation();                         // slot 7  0x00BDF6F0
    virtual bool Load(CDataInputStream&) = 0;                // slot 8
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const = 0; // slot 9
    CLocalDetailPrimitiveBase(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map)
        : Next(0), Type(type), Map(map) { }
    CLocalDetailPrimitiveBase* Next;                 // +0x04
    C3DBoundingBox BoundingBox;                      // +0x08
    C3DBoundingSphere BoundingSphere;                // +0x20
    const CLocalDetailObjectCollectionType* Type;    // +0x30
    CLocalDetailCacheMap* Map;                       // +0x34
};

class CLocalDetailPrimitiveMesh : public CLocalDetailPrimitiveBase {
public:
    CLocalDetailPrimitiveMesh(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map);
    virtual ~CLocalDetailPrimitiveMesh();
    virtual void AddObjectsToPrimitiveRenderer();            // slot 5  0x00BFA920
    virtual bool Load(CDataInputStream&);                    // slot 8  0x00BFA0F0
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;     // slot 9  0x00BDFBA0
    static void __fastcall operator delete(void* block, CMovableResource* owner);   // 0x00BF9920
    static void __fastcall operator delete(void* block) { operator delete(block, 0); }   // expanded in the deleting destructor 0x00BDFD60; FableWin.pdb has both forms
    CMatrix3x4 Matrix;                               // +0x38
    float Scale;                                     // +0x68
    CEnginePrimitiveHandle PrimitiveHandle;          // +0x6C
};

CLocalDetailPrimitiveMesh::CLocalDetailPrimitiveMesh(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map)
    : CLocalDetailPrimitiveBase(type, map)
{
}