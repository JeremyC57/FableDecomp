// CLocalDetailPrimitiveRepeatedMesh::CLocalDetailPrimitiveRepeatedMesh(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map) -- the local-detail primitive base, this class's vtable, an empty primitive handle, then every count and array pointer cleared
// Leaf: ??0CLocalDetailPrimitiveRepeatedMesh@@QAE@PBVCLocalDetailObjectCollectionType@@PAVCLocalDetailCacheMap@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BFAA80, 93 bytes, thiscall, `ret 8`, returns this.
// Identity (proven): stores vtable 0x012A82AC (RTTI .?AVCLocalDetailPrimitiveRepeatedMesh@@ : CLocalDetailPrimitiveBase :
//   CMovableResource); Ego_r.pdb ??0CLocalDetailPrimitiveRepeatedMesh@@QAE@PBVCLocalDetailObjectCollectionType@@PAVCLocalDetailCacheMap@@@Z.
// Callees: CBaseClass::CBaseClass 0x0099A2D0 (the PrimitiveHandle's base); vtable 0x0122F598 CEnginePrimitiveHandle.
// Layout (Ego_r.pdb): CLocalDetailPrimitiveBase 0x38, MaxObjectScale +0x38, ObjectCount +0x3C, SubSectionsCount +0x40,
//   SubSections +0x44, ObjectMatricies +0x48, ObjectOffsets +0x4C, WindDelayArray +0x50, LandscapeNormalArray +0x54,
//   PrimitiveHandle +0x58 (0x60 bytes).
// Shape: as CLocalDetailPrimitiveMesh 0x00BDFB50, then the eight members cleared in the body (after the handle member is
//   constructed), in retail's store order.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER                // FreeVirtual 0x00BD9B90
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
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

class CSubsectionElement;
class C4DVector;

class CLocalDetailPrimitiveRepeatedMesh : public CLocalDetailPrimitiveBase {
public:
    CLocalDetailPrimitiveRepeatedMesh(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map);
    virtual ~CLocalDetailPrimitiveRepeatedMesh();
    virtual void RelocateData(long, void*, void*, long);     // slot 1  0x00BF9CC0
    virtual void AddObjectsToPrimitiveRenderer();            // slot 5  0x00BFABA0
    virtual void OnPostRelocation();                         // slot 7  0x00BF9B40
    virtual bool Load(CDataInputStream&);                    // slot 8  0x00BFA2A0
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;     // slot 9  0x00BFBB90
    static void __fastcall operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }   // expanded in the deleting destructor 0x00BFBC50
    float MaxObjectScale;                            // +0x38
    long ObjectCount;                                // +0x3C
    long SubSectionsCount;                           // +0x40
    CSubsectionElement* SubSections;                 // +0x44
    C4DVector* ObjectMatricies;                      // +0x48
    C4DVector* ObjectOffsets;                        // +0x4C
    unsigned char* WindDelayArray;                   // +0x50
    float* LandscapeNormalArray;                     // +0x54
    CEnginePrimitiveHandle PrimitiveHandle;          // +0x58
};

CLocalDetailPrimitiveRepeatedMesh::CLocalDetailPrimitiveRepeatedMesh(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map)
    : CLocalDetailPrimitiveBase(type, map)
{
    WindDelayArray = 0;
    LandscapeNormalArray = 0;
    MaxObjectScale = 0.0f;
    ObjectCount = 0;
    SubSections = 0;
    SubSectionsCount = 0;
    ObjectMatricies = 0;
    ObjectOffsets = 0;
}