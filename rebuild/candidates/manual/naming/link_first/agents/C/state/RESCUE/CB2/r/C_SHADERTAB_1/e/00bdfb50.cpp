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
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_TABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/CLocalDetailPrimitiveMesh.h"

CLocalDetailPrimitiveMesh::CLocalDetailPrimitiveMesh(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map)
    : CLocalDetailPrimitiveBase(type, map)
{
}
