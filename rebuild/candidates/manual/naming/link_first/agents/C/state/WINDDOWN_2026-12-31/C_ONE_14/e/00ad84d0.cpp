// QuadricOptimiserInternals::COptimisedPrimitive::~COptimisedPrimitive() -- destroy the primitive's containers in reverse member order
// Leaf: ??1COptimisedPrimitive@QuadricOptimiserInternals@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD84D0, 243 bytes (+ int3 padding), plain `ret`.
// Identity: NOT CWound::Kill (propagated label). Its only caller is the scalar deleting destructor 0x00AD8770 (no
//   vtable store: COptimisedPrimitive is not polymorphic), and the members it destroys line up with Ego_r.pdb
//   QuadricOptimiserInternals::COptimisedPrimitive once the PDB's 16-byte CArrays are retail's 12-byte STLport vectors:
//   MaterialIndex +0x00, UniqueVertices +0x04 (CUniqueVertex 0x1C, dtor 0x00AD4A70 -- landed as "CTwoLongSets"),
//   Vertices +0x10 (COptimisedVertex 0xB8, dtor 0x00AD7400, landed), Faces +0x1C, Edges +0x28,
//   VertexPairContractions +0x34 (multimap<float, CCountedPointer<CVertexPairContraction>>, 12 bytes),
//   SegmentCount +0x40, SegmentSizes +0x44, SubChunksToKeep +0x50 (CArray<CCountedPointer< ::CChunkedFileChunk>>),
//   Parameters +0x5C (trivially destroyed).
// Callees: std::__destroy_aux(first, last, tag&) 0x00AA9140 (`__fastcall`, counted-pointer release; the empty tag is the
//   `push ecx` frame slot, `lea eax,[esp+7]`), the multimap's recursive node erase 0x00AD3FB0 (thiscall on the tree),
//   ~COptimisedVertex 0x00AD7400, ~CUniqueVertex 0x00AD4A70, CRT free 0x00BFEA14 (every vector/header release).
// Shape: vectors of trivially destroyed elements only free their storage; vectors of class elements run an inline
//   `_Destroy(first, last)` loop (by-value range, `last` loaded first) before the free; the tree destructor is the
//   STLport clear() (erase(root), leftmost = header, root = 0, rightmost = header, count = 0) then free(header).
// Layout: engine/COptimisedPrimitive.h and engine/QuadricOptimiserTypes.h; the destructor body is empty, all code is the members'.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY           // 0x00AD3FB0
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_CTOR
#define FABLE_RETAIL_QUADRIC_MESH_CTOR_PASS30
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CChunkedFileChunk.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"

namespace QuadricOptimiserInternals {
COptimisedPrimitive::~COptimisedPrimitive()
{
}
}
