// CArray<C3DVector>::DeallocateUnusedMemory() -- shrink the array to fit: when it has spare capacity, copy the elements into an exactly reserved temporary, release the old storage and adopt the temporary's
// Leaf: ?DeallocateUnusedMemory@?$CArray@VC3DVector@@@@QAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Grade: RELOCATION_MATCH (agent902) -- the agent422 recipe (0x00A74EA0): STLport vector base + `CArray<T> temp;
//   temp.reserve(size()); temp.insert(temp.begin(), begin(), end()); DeallocateMemory(); swap(temp);` with same-TU
//   bodies out of line for reserve, the forward _M_range_insert (tag never touched) and the out-of-line DeallocateMemory: VC7.1 then
//   treats the temporary as uncaptured and folds swap + ~_Vector_base into "load the old start, take the temporary's three
//   words, free the old start" (retail's order; the Exchange hand-over loaded the temporary's start first).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A725D0, length 153 bytes (+ int3 padding); called from CPhysicsMesh::GetMeshDataFromFileData (0x00A6CFEB); DeallocateMemory 0x00A71F40 is the
// landed CArray<C3DVector> body (`imul 2AAAAAABh ; sar 1` = 12-byte stride).
// Identity: CArray<C3DVector> (FableWin.pdb names CArray<C3DVector>::DeallocateUnusedMemory): the caller passes
//   CPhysicsMesh::TotalPoints (`add ecx,3Ch`; retail layout: 16-byte header, two 0x10 CVectorMaps, TotalFaceIndices 0xC).
// Callees: vector<C3DVector>::reserve 0x00920FF0 (on the temporary), vector<C3DVector>::_M_range_insert<C3DVector*>(pos, first, last, forward_iterator_tag)
// 0x00A70CB0, CArray::DeallocateMemory 0x00A71F40, free 0x00BFEA14.
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
// Inline-budget: FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_OUTOFLINE_BODY -- the body of _M_allocate_and_copy must be in sight and called; without it
//   the temporary counts as captured and OWN differs.
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_OUTOFLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/C3DVector.h"
template <class T> void CArray<T>::DeallocateUnusedMemory()
{
    if (this->capacity() > this->size()) {
        CArray<T> temp;
        temp.reserve(this->size());
        temp.insert(temp.begin(), this->begin(), this->end());
        DeallocateMemory();                                  // 0x00A71F40
        this->swap(temp);
    }
}
template void CArray<C3DVector>::DeallocateUnusedMemory();
