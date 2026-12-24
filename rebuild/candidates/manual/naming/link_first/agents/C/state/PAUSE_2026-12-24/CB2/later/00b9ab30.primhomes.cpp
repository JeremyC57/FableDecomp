// CEnginePrimitiveManagerRepeatedStaticMeshes::AddRepeatedStaticMesh(const CAddMeshDesc&) -- allocate a repeated static mesh primitive, adopt it into a temporary handle, fill it from the description, mark it non-persistent unless the description asks for persistence, add it to the scene and return a counted copy of the handle
// Leaf: ?AddRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B9AB30, length 256 bytes (`ret 8`: hidden result + the description).
// Callees: operator new @ 0x00BFEA1A, CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(0x2a, 8) @ 0x00B8FF00, the
// primitive-handle base CBaseClass ctor/dtor @ 0x0099A2D0 / 0x0099A2E0, UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle&,
// const CAddMeshDesc&) @ 0x00B991D0, CEngineScene::AddPrimitive(CEngineInternalPrimitiveBase&, unsigned long) @ 0x00B94D30.
// Vtables: 0x012A3F4C CEngineInternalPrimitiveRepeatedStaticMesh, 0x0122F598 the primitive handle.
// Handle: the shared engine/CEnginePrimitiveHandle.h.
// Layout: the primitive's classes stay local as at HEAD (0xb0 bytes; BoundingSphere +0x70): their constructors are expanded here and the shared headers only declare
// them, and with the shared base this unit would emit a full class table whose overrides are not declared. The occlusion words are cleared before the vtable store,
// the bounding sphere after it. NonPersistent is bit 1 of the +0x34 bitfield byte. The scene is reached as manager +4 -> [0] -> +4 (descriptive names).
// Shape: identical to the sibling apart from the bitfield update (`NonPersistent = !desc.Persistent`, the description kept
// in ebp) and the scene registration through the context chain.
#include "fable_compiler.h"
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_REPEATEDMESH_DECLS
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"
#include <stddef.h>
void* __cdecl operator new(size_t);   // 0x00BFEA1A

#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_SETDATA_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED              // SetData
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH                  // SetNonPersistent
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEngineInternalPrimitiveBase.h"

struct CEnginePrimitiveHandleNative;
struct CEngineInternalPrimitiveNative {
    virtual ~CEngineInternalPrimitiveNative();
    virtual void Destroy();
    virtual void ReservedSlot2();
    virtual void OnLastHandleReleased(CEnginePrimitiveHandleNative*);
    long IVRefCount; long Type; unsigned long EnginePrimitiveFlags; float AlphaMipBias; float FadeBeginDistance, MaxDrawDistance;
    unsigned long OcclusionLayerBitMask; void* GridCell; signed char GridLevel; unsigned char GridX, GridY, Alpha, AlphaRef, PreloadStat;
    unsigned short Reserved2a; unsigned long InterpolationSet, RenderLayerMask;
    unsigned char Enable : 1; unsigned char NonPersistent : 1; unsigned char OverrideFadeDistance : 1; unsigned char PostRenderEnable : 1;
    unsigned char _bits35; unsigned short LastFrameRendered;
    void* NextPrimitive; void* RefPrimitive; void* NextLayerMask; void* RefLayerMask;
    CEngineInternalPrimitiveNative(long, unsigned long);   // 0x00B8FF00
    long RemoveReference() { return --IVRefCount; }
};
struct __declspec(novtable) CEngineInternalPrimitiveOcclusionNative : CEngineInternalPrimitiveNative {
    void* OcclusionInfo[2];
    CEngineInternalPrimitiveOcclusionNative(long type, unsigned long flags) : CEngineInternalPrimitiveNative(type, flags)
    { OcclusionInfo[0] = 0; OcclusionInfo[1] = 0; }
};
class C3DBoundingSphere { public: float X, Y, Z, Radius; C3DBoundingSphere() : X(0), Y(0), Z(0), Radius(0) {} };
class C3DBoundingBox { public: float MinX, MinY, MinZ, MaxX, MaxY, MaxZ; };
struct CEngineInternalRepeatedStaticMeshNative : CEngineInternalPrimitiveOcclusionNative {   // vtable 0x012A3F4C, 0xb0 bytes
    void* MeshInfo; long ObjectCount; C3DBoundingBox BoundingBox; C3DBoundingSphere BoundingSphere;
    float MaxScale, AlphaTransformMult, AlphaTransformOffset; void* VectorNormals; void* ObjectMatricies; void* ObjectOffsets;
    void* SubSections; void* WindDelayArray; float WindScaleFactor; unsigned char RenderInfo[0xc];
    virtual ~CEngineInternalRepeatedStaticMeshNative();
    CEngineInternalRepeatedStaticMeshNative() : CEngineInternalPrimitiveOcclusionNative(0x2a, 8), BoundingSphere() {}
};

namespace NEnginePrimitiveManagerRepeatedStaticMeshes {
struct CAddMeshDesc {
    unsigned char _pad[0x58];
    bool          Persistent;                       // +0x58
};
}
using NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc;

#define FABLE_RETAIL_CENGINESCENE_ADDPRIMITIVE                           // 0x00B94D30
#include "engine/CEngineScene.h"
struct SSceneHolder {
    void*         _pad00;
    CEngineScene* Scene;                            // +0x04
};
struct SEngineContext {
    SSceneHolder* SceneHolder;                      // +0x00
};

CEnginePrimitiveHandle CEnginePrimitiveManagerRepeatedStaticMeshes::AddRepeatedStaticMesh(const CAddMeshDesc& desc)
{
    CEngineInternalRepeatedStaticMeshNative* primitive = new CEngineInternalRepeatedStaticMeshNative;
    CEnginePrimitiveHandle handle;
    CEngineInternalPrimitiveBase* base = reinterpret_cast<CEngineInternalPrimitiveBase*>(primitive);
    handle.SetData(base);
    UpdateRepeatedStaticMesh(handle, desc);
    primitive->NonPersistent = !desc.Persistent;
    (*reinterpret_cast<SEngineContext**>(_pad_0x04))->SceneHolder->Scene->AddPrimitive(*base, 1);
    return handle;
}
