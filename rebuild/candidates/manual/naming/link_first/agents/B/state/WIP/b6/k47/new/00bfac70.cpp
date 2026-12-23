// CLocalDetailPrimitiveMeshZSpriteBatch::CLocalDetailPrimitiveMeshZSpriteBatch(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map) -- the local-detail primitive base, this class's vtable, an empty z-sprite primitive handle, then the object and z-sprite arrays and the mesh-handle flag cleared
// Leaf: ??0CLocalDetailPrimitiveMeshZSpriteBatch@@QAE@PBVCLocalDetailObjectCollectionType@@PAVCLocalDetailCacheMap@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BFAC70, 78 bytes, thiscall, `ret 8`, returns this.
// Identity (proven): stores vtable 0x012A82D8 (RTTI .?AVCLocalDetailPrimitiveMeshZSpriteBatch@@, slot 0 = ??_G 0x00BFBD80);
//   Ego_r.pdb ??0CLocalDetailPrimitiveMeshZSpriteBatch@@QAE@PBVCLocalDetailObjectCollectionType@@PAVCLocalDetailCacheMap@@@Z
//   (the only constructor in the PDB name set; same argument list as the landed sibling ctors 0x00BDFB50 / 0x00BFAA80).
// Callees: CBaseClass::CBaseClass 0x0099A2D0 (the ZSpriteHandle's base); vtable 0x0122F598 CEnginePrimitiveHandle.
// Layout (Ego_r.pdb, 0x50): CLocalDetailPrimitiveBase 0x38, Objects +0x38, ZSpriteEntries +0x3C, ObjectCount +0x40,
//   HasMeshPrimitiveHandles +0x44, ZSpriteHandle CEnginePrimitiveHandle +0x48.
// Shape: the landed 0x00BFAA80 model; ObjectCount is left uninitialised (retail never stores +0x40).
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer 0x01436EA8
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CIVCountedPointeeBase;
template <class T> class CIVCountedPointer {
public:
    CIVCountedPointer() : Object(0) { }
    CIVCountedPointeeBase* Object;
};
class CEnginePersistentPrimitiveBase;
class CEnginePrimitiveHandle : public CBaseClass {
public:
    CEnginePrimitiveHandle() { }
    virtual ~CEnginePrimitiveHandle();
    CIVCountedPointer<CEnginePersistentPrimitiveBase> Data;   // +0x04
};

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

#define FABLE_RETAIL_CMOVABLERESOURCE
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

class CLocalDetailPrimitiveMeshZSpriteBatch : public CLocalDetailPrimitiveBase {
public:
    class CObject;
    class CObjectEntry;
    CLocalDetailPrimitiveMeshZSpriteBatch(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map);
    virtual ~CLocalDetailPrimitiveMeshZSpriteBatch();
    virtual void RelocateData(long, void*, void*, long);     // slot 1  0x00BFA8A0
    virtual void RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float);   // slot 4  0x00BFAD90
    virtual void AddObjectsToPrimitiveRenderer();            // slot 5  0x00BFACC0
    virtual bool NeedsRenderUpdate();                        // slot 6  0x00BFBBA0
    virtual void OnPostRelocation();                         // slot 7  0x00BF9B90
    virtual bool Load(CDataInputStream&);                    // slot 8  0x00BFB210
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;     // slot 9  0x00BFBBB0
    static void operator delete(void* p);            // the block comes from the landscape memory manager
    CObject* Objects;                                // +0x38
    CObjectEntry* ZSpriteEntries;                    // +0x3C
    long ObjectCount;                                // +0x40
    bool HasMeshPrimitiveHandles;                    // +0x44
    CEnginePrimitiveHandle ZSpriteHandle;            // +0x48
};

inline void CLocalDetailPrimitiveMeshZSpriteBatch::operator delete(void* p) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(p); }   // expanded in the deleting destructor 0x00BFBD80

CLocalDetailPrimitiveMeshZSpriteBatch::CLocalDetailPrimitiveMeshZSpriteBatch(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map)
    : CLocalDetailPrimitiveBase(type, map)
{
    Objects = 0;
    ZSpriteEntries = 0;
    HasMeshPrimitiveHandles = false;
}