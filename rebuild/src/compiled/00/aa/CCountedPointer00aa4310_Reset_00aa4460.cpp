// CCountedPointer::Reset(T* data) -- (CCountedPointer<QuadricOptimiserInternals::COptimisedMesh>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCOptimisedMesh@QuadricOptimiserInternals@@@@QAEXPAVCOptimisedMesh@QuadricOptimiserInternals@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA4460, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00AA4310.
// Names (NF371, 2026-11-24; was the stand-in CCountedPointer_00aa4310::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_00aa4310@@QAEXPAX@Z, and the deleter bound as ?Destroy_00aa4310@@YIXPAX@Z): FableWin.pdb
//   ?Reset@?$CCountedPointer@VCOptimisedMesh@QuadricOptimiserInternals@@@@QAEXPAVCOptimisedMesh@QuadricOptimiserInternals@@@Z; the body stores
//   CCountedPointer<QuadricOptimiserInternals::COptimisedMesh>::DeleteData 0x00AA4310
//   (?DeleteData@?$CCountedPointer@VCOptimisedMesh@QuadricOptimiserInternals@@@@SIXPAX@Z, landed nf366) as the count block's DeleteFunc, and the
//   Reset is called by C3DQuadricBasedMeshOptimiser::BeginOptimisation 0x00AA4210 with a fresh COptimisedMesh (RTTI 0x0129F05C); FableWin.pdb also
// Form (B3, link-first group 2): an explicit instantiation of engine/CCountedPointer.h's in-class member under the caller's opt-ins and
//   includes (pick-any, like retail's template COMDAT), so the caller BeginOptimisation 0x00AA4210 -- which now holds the
//   CCountedPointer<COptimisedMesh> it fills, as FableWin's converting ctor says -- binds this row instead of its own copy (comdat_cmp
//   IDENTICAL: Reset, ReleaseData, CCPPointerInfo ctor). FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (NF222) leaves the stored deleter
//   an external reference to its strong owner row 0x00AA4310. Was a strong explicit specialization (COMDAT selection 1).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_QUADRIC_BEGIN_OPTIMISATION
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEBONECHUNK_GETBONE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_CTOR
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#define FABLE_RETAIL_QUADRIC_MESH_CTOR_PASS30
#include "engine/CArray.h"
#include "engine/C3DMeshFileRootChunk.h"
#include "engine/C3DMeshFile.h"
#include "engine/C3DMeshFileSubMeshChunk.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileBoneChunk.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
#include "engine/COptimisedMesh.h"
#include "engine/C3DQuadricBasedMeshOptimiser.h"
template void CCountedPointer<QuadricOptimiserInternals::COptimisedMesh>::Reset(QuadricOptimiserInternals::COptimisedMesh*);
