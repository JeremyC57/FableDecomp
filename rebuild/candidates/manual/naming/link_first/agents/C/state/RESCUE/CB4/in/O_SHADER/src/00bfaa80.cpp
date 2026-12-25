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
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_TABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_PASS22_REPEATED_MESH_CLIP_SIMD
#define FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_DELETE
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#include "engine/CLocalDetailPrimitiveRepeatedMesh.h"
#include "engine/CEngineLandscapeRenderer.h"

class CEngineLandscapeMemoryManager {
public:
    void FreeVirtual(void* block);                       // 0x00BD9B90
};
inline void __fastcall CLocalDetailPrimitiveRepeatedMesh::operator delete(void* block, CMovableResource* owner) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }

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
