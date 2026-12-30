// std::vector::~vector() -- (vector<QuadricOptimiserInternals::COptimisedSubMesh >) STLport destructor: destroy every element (out of line), then free the block
// Leaf: ??1?$vector@VCOptimisedSubMesh@QuadricOptimiserInternals@@V?$allocator@VCOptimisedSubMesh@QuadricOptimiserInternals@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD83A0, 37 bytes (+ int3 padding to 48), thiscall, plain `ret`.
// Identity (proven): vector<QuadricOptimiserInternals::COptimisedSubMesh >::~vector; evidence: its only caller is the scalar deleting destructor 0x00AD88C0 of QuadricOptimiserInternals::COptimisedMesh (vtable 0x0129F048, RTTI .?AVCOptimisedMesh@QuadricOptimiserInternals@@) on this+4 -- Ego_r.pdb's COptimisedMesh::SubMeshes, CArray<QuadricOptimiserInternals::COptimisedSubMesh>; its __destroy_aux is the landed __destroy_aux<COptimisedSubMesh*> 0x00AD7DC0. A CArray<T> destructor would have the same body (Review at landing, as H071's 0x00787340)
// Label: the manifest's "OnReadFinished" is propagated (family H077: six destroy-and-free bodies with an out-of-line __destroy_aux --
//   STLport ~vector (with the inline ~_Vector_base) and the protected _M_clear() that _M_insert_overflow calls have the same
//   code; retail has no identical-code folding, so each address is one (function, element) pair).
// Callees: __destroy_aux<QuadricOptimiserInternals::COptimisedSubMesh*> 0x00AD7DC0 (`__fastcall`, `ret 4`: first ecx, last edx, the __false_type tag by address),
//   free 0x00BFEA14 (allocator::deallocate behind its null test).
// Body: STLport 4.6 -- `_Destroy(_M_start, _M_finish)` then the block freed when non-null. __destroy_aux is only declared here (its row is
//   0x00AD7DC0), so the call stays, as in Fable.exe. The empty tag lives in the `push ecx` slot.
#include "rebuild_abi.h"
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/COptimisedSubMesh.h"

template std::vector<QuadricOptimiserInternals::COptimisedSubMesh>::~vector();
